#include "AndroidNative.h"

#include <SDL2/SDL_system.h>

#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <android/log.h>
#include <jni.h>
#include <unistd.h>

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <system_error>
#include <vector>

namespace RevisionEngine::platform::android
{

namespace
{

constexpr const char* kLogTag = "Revision11";

// The asset tree that ships inside the APK (app/src/main/assets/resource).
constexpr const char* kBundledAssetRoot = "resource";

// Destination of the unpacked bundled tree. It lives beside (never inside) the
// user's AppData resource folder so an extracted APK tree can never make a
// missing game-assets folder look present.
constexpr const char* kBundledStorageDir = "bundled";

std::mutex dialogMutex;
std::condition_variable dialogCondition;
bool dialogDismissed = false;

std::mutex pickerMutex;
std::condition_variable pickerCondition;
bool pickerDone = false;
std::string pickerPath;

void logLine(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    __android_log_vprint(ANDROID_LOG_INFO, kLogTag, format, args);
    va_end(args);
}

JNIEnv* jniEnv()
{
    return static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
}

jobject activityObject()
{
    return static_cast<jobject>(SDL_AndroidGetActivity());
}

std::string javaString(JNIEnv* env, jobject object, const char* method, const char* signature)
{
    if (object == nullptr)
    {
        return {};
    }

    jclass cls = env->GetObjectClass(object);
    if (cls == nullptr)
    {
        env->ExceptionClear();
        return {};
    }

    jmethodID id = env->GetMethodID(cls, method, signature);
    if (id == nullptr)
    {
        env->ExceptionClear();
        env->DeleteLocalRef(cls);
        return {};
    }

    jobject result = env->CallObjectMethod(object, id);
    env->DeleteLocalRef(cls);
    if (result == nullptr)
    {
        env->ExceptionClear();
        return {};
    }

    jclass stringClass = env->GetObjectClass(result);
    jmethodID cstr = env->GetMethodID(stringClass, "toString", "()Ljava/lang/String;");
    jstring text = cstr != nullptr ? static_cast<jstring>(env->CallObjectMethod(result, cstr)) : nullptr;
    env->DeleteLocalRef(stringClass);
    env->DeleteLocalRef(result);
    if (text == nullptr)
    {
        env->ExceptionClear();
        return {};
    }

    const char* utf8 = env->GetStringUTFChars(text, nullptr);
    std::string value = utf8 != nullptr ? utf8 : "";
    if (utf8 != nullptr)
    {
        env->ReleaseStringUTFChars(text, utf8);
    }
    env->DeleteLocalRef(text);
    return value;
}

jmethodID assetListMethod(JNIEnv* env, jobject assets)
{
    jclass cls = env->GetObjectClass(assets);
    if (cls == nullptr)
    {
        env->ExceptionClear();
        return nullptr;
    }
    // AssetManager.list(String) returns every entry of the directory, files and
    // subdirectories alike. The NDK AAssetDir iterator used previously only
    // returned files, which is why nested assets were never unpacked.
    jmethodID method = env->GetMethodID(cls, "list", "(Ljava/lang/String;)[Ljava/lang/String;");
    env->DeleteLocalRef(cls);
    if (method == nullptr)
    {
        env->ExceptionClear();
    }
    return method;
}

bool listAssetEntries(JNIEnv* env, jobject assets, jmethodID listMethod, const std::string& path, std::vector<std::string>& names)
{
    names.clear();
    if (listMethod == nullptr)
    {
        return false;
    }

    jstring javaPath = env->NewStringUTF(path.c_str());
    if (javaPath == nullptr)
    {
        env->ExceptionClear();
        return false;
    }

    jobjectArray entries = static_cast<jobjectArray>(env->CallObjectMethod(assets, listMethod, javaPath));
    env->DeleteLocalRef(javaPath);
    if (entries == nullptr)
    {
        env->ExceptionClear();
        return false;
    }

    const jsize count = env->GetArrayLength(entries);
    names.reserve(static_cast<std::size_t>(count));
    for (jsize i = 0; i < count; ++i)
    {
        jstring entry = static_cast<jstring>(env->GetObjectArrayElement(entries, i));
        if (entry == nullptr)
        {
            env->ExceptionClear();
            continue;
        }
        const char* utf8 = env->GetStringUTFChars(entry, nullptr);
        if (utf8 != nullptr)
        {
            names.emplace_back(utf8);
            env->ReleaseStringUTFChars(entry, utf8);
        }
        env->DeleteLocalRef(entry);
    }
    env->DeleteLocalRef(entries);
    return true;
}

struct AssetCopyStats
{
    int copied = 0;
    int skipped = 0;
    int failed = 0;
};

void copyAssetFile(AAssetManager* manager, const std::string& assetPath, const std::filesystem::path& destination, AssetCopyStats& stats)
{
    AAsset* file = AAssetManager_open(manager, assetPath.c_str(), AASSET_MODE_STREAMING);
    if (file == nullptr)
    {
        ++stats.failed;
        logLine("cannot open asset %s", assetPath.c_str());
        return;
    }

    std::error_code ec;
    const std::int64_t assetLength = static_cast<std::int64_t>(AAsset_getLength64(file));
    bool needsCopy = !std::filesystem::exists(destination, ec);
    if (!needsCopy)
    {
        // Re-copy changed or truncated files so an app update cannot leave an
        // older asset tree behind.
        const auto existingLength = std::filesystem::file_size(destination, ec);
        needsCopy = ec || static_cast<std::int64_t>(existingLength) != assetLength;
    }

    if (!needsCopy)
    {
        AAsset_close(file);
        ++stats.skipped;
        return;
    }

    std::filesystem::create_directories(destination.parent_path(), ec);
    std::ofstream out(destination, std::ios::binary | std::ios::trunc);
    if (!out)
    {
        ++stats.failed;
        logLine("cannot write %s", destination.string().c_str());
        AAsset_close(file);
        return;
    }

    char buffer[16384];
    int read = 0;
    while ((read = AAsset_read(file, buffer, sizeof(buffer))) > 0)
    {
        out.write(buffer, read);
    }
    out.close();
    AAsset_close(file);

    if (read < 0 || !out.good() || !std::filesystem::is_regular_file(destination, ec))
    {
        ++stats.failed;
        logLine("truncated write for %s", destination.string().c_str());
        std::filesystem::remove(destination, ec);
        return;
    }
    ++stats.copied;
}

void copyAssetDirectory(JNIEnv* env, jobject assets, jmethodID listMethod, AAssetManager* manager,
    const std::string& assetPath, const std::filesystem::path& destination, AssetCopyStats& stats)
{
    std::vector<std::string> names;
    if (!listAssetEntries(env, assets, listMethod, assetPath, names))
    {
        ++stats.failed;
        logLine("cannot list assets/%s", assetPath.c_str());
        return;
    }

    if (names.empty())
    {
        // Either a file or a genuinely empty directory; nothing to unpack.
        return;
    }

    std::error_code ec;
    std::filesystem::create_directories(destination, ec);

    for (const std::string& name : names)
    {
        if (name.empty() || name == "." || name == "..")
        {
            continue;
        }

        const std::string childAsset = assetPath + "/" + name;
        const std::filesystem::path childDestination = destination / name;

        std::vector<std::string> childEntries;
        if (listAssetEntries(env, assets, listMethod, childAsset, childEntries) && !childEntries.empty())
        {
            copyAssetDirectory(env, assets, listMethod, manager, childAsset, childDestination, stats);
        }
        else
        {
            copyAssetFile(manager, childAsset, childDestination, stats);
        }
    }
}

bool hasBundledMarkers(const std::filesystem::path& root)
{
    std::error_code ec;
    return std::filesystem::is_regular_file(root / "font.json", ec) &&
        std::filesystem::is_regular_file(root / "lang" / "languages.json", ec) &&
        std::filesystem::is_regular_file(root / "title" / "splashes.json", ec);
}

// Calls a Context directory accessor (getFilesDir or getExternalFilesDir) and
// returns its absolute path, or an empty path when it is unavailable.
std::filesystem::path jniFilesDir(const char* method, const char* signature, bool takesArgument)
{
    JNIEnv* env = jniEnv();
    jobject activity = activityObject();
    if (env == nullptr || activity == nullptr)
    {
        return {};
    }

    jclass cls = env->GetObjectClass(activity);
    if (cls == nullptr)
    {
        env->ExceptionClear();
        return {};
    }

    jmethodID id = env->GetMethodID(cls, method, signature);
    env->DeleteLocalRef(cls);
    if (id == nullptr)
    {
        env->ExceptionClear();
        return {};
    }

    jobject file = nullptr;
    if (takesArgument)
    {
        jstring nullType = nullptr;
        file = env->CallObjectMethod(activity, id, nullType);
    }
    else
    {
        file = env->CallObjectMethod(activity, id);
    }
    if (file == nullptr)
    {
        env->ExceptionClear();
        return {};
    }

    const std::string path = javaString(env, file, "getAbsolutePath", "()Ljava/lang/String;");
    env->DeleteLocalRef(file);
    if (path.empty())
    {
        return {};
    }
    return std::filesystem::path(path);
}

} // namespace

std::filesystem::path internalFilesDir()
{
    const char* path = SDL_AndroidGetInternalStoragePath();
    if (path != nullptr && path[0] != '\0')
    {
        return std::filesystem::path(path);
    }

    const std::filesystem::path filesDir = jniFilesDir("getFilesDir", "()Ljava/io/File;", false);
    if (!filesDir.empty())
    {
        return filesDir;
    }

    std::error_code ec;
    return std::filesystem::temp_directory_path(ec);
}

std::filesystem::path externalFilesDir()
{
    // getExternalFilesDir(null) is the app-specific folder users can reach over
    // USB/adb: Android/data/<package>/files. It needs no storage permission.
    const char* sdlPath = SDL_AndroidGetExternalStoragePath();
    std::filesystem::path candidate;
    if (sdlPath != nullptr && sdlPath[0] != '\0')
    {
        candidate = std::filesystem::path(sdlPath);
    }
    else
    {
        candidate = jniFilesDir("getExternalFilesDir", "(Ljava/lang/String;)Ljava/io/File;", true);
    }

    if (candidate.empty())
    {
        return {};
    }

    std::error_code ec;
    if (!std::filesystem::is_directory(candidate, ec))
    {
        std::filesystem::create_directories(candidate, ec);
        if (!std::filesystem::is_directory(candidate, ec))
        {
            return {};
        }
    }

    // External storage can be mounted read-only; fall back to internal storage
    // in that case so saves and options keep working.
    if (::access(candidate.string().c_str(), W_OK) != 0)
    {
        return {};
    }
    return candidate;
}

std::filesystem::path ensureBundledResources()
{
    JNIEnv* env = jniEnv();
    jobject activity = activityObject();
    if (env == nullptr || activity == nullptr)
    {
        logLine("bundled resources: no activity/JNI environment");
        return {};
    }

    jclass activityClass = env->GetObjectClass(activity);
    if (activityClass == nullptr)
    {
        env->ExceptionClear();
        return {};
    }

    jmethodID getAssets = env->GetMethodID(activityClass, "getAssets", "()Landroid/content/res/AssetManager;");
    if (getAssets == nullptr)
    {
        env->ExceptionClear();
        env->DeleteLocalRef(activityClass);
        logLine("bundled resources: activity has no getAssets()");
        return {};
    }

    jobject assets = env->CallObjectMethod(activity, getAssets);
    env->DeleteLocalRef(activityClass);
    if (assets == nullptr)
    {
        env->ExceptionClear();
        logLine("bundled resources: getAssets() returned null");
        return {};
    }

    AAssetManager* manager = AAssetManager_fromJava(env, assets);
    jmethodID listMethod = assetListMethod(env, assets);
    if (manager == nullptr || listMethod == nullptr)
    {
        env->DeleteLocalRef(assets);
        logLine("bundled resources: asset manager unavailable");
        return {};
    }

    // The APK must carry the bundled tree; an empty folder is a packaging
    // failure, not a valid install.
    std::vector<std::string> rootEntries;
    if (!listAssetEntries(env, assets, listMethod, kBundledAssetRoot, rootEntries) || rootEntries.empty())
    {
        env->DeleteLocalRef(assets);
        logLine("bundled resources: APK is missing assets/%s", kBundledAssetRoot);
        return {};
    }

    const std::filesystem::path filesDir = internalFilesDir();
    if (filesDir.empty())
    {
        env->DeleteLocalRef(assets);
        logLine("bundled resources: no writable internal files directory");
        return {};
    }

    const std::filesystem::path destination = filesDir / kBundledStorageDir / kBundledAssetRoot;
    std::error_code ec;
    std::filesystem::create_directories(destination, ec);
    if (!std::filesystem::is_directory(destination, ec))
    {
        env->DeleteLocalRef(assets);
        logLine("bundled resources: cannot create %s", destination.string().c_str());
        return {};
    }

    AssetCopyStats stats;
    copyAssetDirectory(env, assets, listMethod, manager, kBundledAssetRoot, destination, stats);
    env->DeleteLocalRef(assets);

    logLine("bundled resources: %d copied, %d up to date, %d failed into %s",
        stats.copied, stats.skipped, stats.failed, destination.string().c_str());

    if (!hasBundledMarkers(destination))
    {
        logLine("bundled resources: extracted tree is incomplete");
        return {};
    }
    return destination;
}

void showFatalDialogBlocking(const std::string& title, const std::string& message)
{
    __android_log_print(ANDROID_LOG_ERROR, kLogTag, "%s: %s", title.c_str(), message.c_str());

    JNIEnv* env = jniEnv();
    jobject activity = activityObject();
    if (env == nullptr || activity == nullptr)
    {
        std::fprintf(stderr, "=== %s ===\n%s\n", title.c_str(), message.c_str());
        return;
    }

    jclass activityClass = env->GetObjectClass(activity);
    if (activityClass == nullptr)
    {
        env->ExceptionClear();
        std::fprintf(stderr, "=== %s ===\n%s\n", title.c_str(), message.c_str());
        return;
    }

    jmethodID showFatalError = env->GetStaticMethodID(activityClass, "showFatalError", "(Ljava/lang/String;Ljava/lang/String;)Z");
    if (showFatalError == nullptr)
    {
        env->ExceptionClear();
        env->DeleteLocalRef(activityClass);
        std::fprintf(stderr, "=== %s ===\n%s\n", title.c_str(), message.c_str());
        return;
    }

    jstring javaTitle = env->NewStringUTF(title.c_str());
    jstring javaMessage = env->NewStringUTF(message.c_str());

    {
        std::lock_guard<std::mutex> lock(dialogMutex);
        dialogDismissed = false;
    }

    const jboolean shown = env->CallStaticBooleanMethod(activityClass, showFatalError, javaTitle, javaMessage);
    env->DeleteLocalRef(javaTitle);
    env->DeleteLocalRef(javaMessage);
    env->DeleteLocalRef(activityClass);

    if (shown != JNI_TRUE)
    {
        return;
    }

    // The Java dialog releases this wait when it is dismissed (OK, or any other
    // dismissal, including the activity going away). The timeout only keeps a
    // broken dialog from wedging the process forever.
    std::unique_lock<std::mutex> lock(dialogMutex);
    dialogCondition.wait_for(lock, std::chrono::minutes(5), [] { return dialogDismissed; });
}

void terminateApplication(int code)
{
    std::fflush(nullptr);
    _exit(code);
}

void vibrate(int milliseconds)
{
    JNIEnv* env = jniEnv();
    jobject activity = activityObject();
    if (env == nullptr || activity == nullptr || milliseconds <= 0)
    {
        return;
    }

    jclass cls = env->GetObjectClass(activity);
    if (cls == nullptr)
    {
        env->ExceptionClear();
        return;
    }

    jmethodID method = env->GetMethodID(cls, "vibrate", "(I)V");
    if (method == nullptr)
    {
        env->ExceptionClear();
        env->DeleteLocalRef(cls);
        return;
    }

    env->CallVoidMethod(activity, method, static_cast<jint>(milliseconds));
    if (env->ExceptionCheck())
    {
        env->ExceptionClear();
    }
    env->DeleteLocalRef(cls);
}

void setKeyboardPan(bool pan)
{
    JNIEnv* env = jniEnv();
    jobject activity = activityObject();
    if (env == nullptr || activity == nullptr)
    {
        return;
    }

    jclass cls = env->GetObjectClass(activity);
    if (cls == nullptr)
    {
        env->ExceptionClear();
        return;
    }
    jmethodID method = env->GetMethodID(cls, "setKeyboardPan", "(Z)V");
    if (method != nullptr)
    {
        env->CallVoidMethod(activity, method, pan ? JNI_TRUE : JNI_FALSE);
    }
    if (env->ExceptionCheck())
    {
        env->ExceptionClear();
    }
    env->DeleteLocalRef(cls);
}

void hideKeyboard()
{
    JNIEnv* env = jniEnv();
    jobject activity = activityObject();
    if (env == nullptr || activity == nullptr)
    {
        return;
    }

    jclass cls = env->GetObjectClass(activity);
    if (cls == nullptr)
    {
        env->ExceptionClear();
        return;
    }
    jmethodID method = env->GetMethodID(cls, "hideKeyboard", "()V");
    if (method != nullptr)
    {
        env->CallVoidMethod(activity, method);
    }
    if (env->ExceptionCheck())
    {
        env->ExceptionClear();
    }
    env->DeleteLocalRef(cls);
}

void safeAreaInsets(int& left, int& top, int& right, int& bottom)
{
    left = top = right = bottom = 0;
    JNIEnv* env = jniEnv();
    jobject activity = activityObject();
    if (env == nullptr || activity == nullptr)
    {
        return;
    }

    jclass cls = env->GetObjectClass(activity);
    if (cls == nullptr)
    {
        env->ExceptionClear();
        return;
    }
    jmethodID method = env->GetMethodID(cls, "getSafeInsets", "()[I");
    if (method == nullptr)
    {
        env->ExceptionClear();
        env->DeleteLocalRef(cls);
        return;
    }

    jintArray insets = static_cast<jintArray>(env->CallObjectMethod(activity, method));
    env->DeleteLocalRef(cls);
    if (insets == nullptr)
    {
        env->ExceptionClear();
        return;
    }
    jsize count = env->GetArrayLength(insets);
    jint values[4] = {0, 0, 0, 0};
    if (count >= 4)
    {
        env->GetIntArrayRegion(insets, 0, 4, values);
    }
    env->DeleteLocalRef(insets);
    if (env->ExceptionCheck())
    {
        env->ExceptionClear();
        return;
    }
    left = std::max(0, static_cast<int>(values[0]));
    top = std::max(0, static_cast<int>(values[1]));
    right = std::max(0, static_cast<int>(values[2]));
    bottom = std::max(0, static_cast<int>(values[3]));
}

std::filesystem::path pickFile(const std::string& title)
{
    JNIEnv* env = jniEnv();
    jobject activity = activityObject();
    if (env == nullptr || activity == nullptr)
    {
        return {};
    }

    {
        std::lock_guard<std::mutex> lock(pickerMutex);
        pickerDone = false;
        pickerPath.clear();
    }

    jclass cls = env->GetObjectClass(activity);
    if (cls == nullptr)
    {
        env->ExceptionClear();
        return {};
    }
    jmethodID method = env->GetMethodID(cls, "pickFile", "(Ljava/lang/String;)V");
    if (method == nullptr)
    {
        env->ExceptionClear();
        env->DeleteLocalRef(cls);
        return {};
    }
    jstring jtitle = env->NewStringUTF(title.c_str());
    env->CallVoidMethod(activity, method, jtitle);
    if (jtitle != nullptr)
    {
        env->DeleteLocalRef(jtitle);
    }
    env->DeleteLocalRef(cls);
    if (env->ExceptionCheck())
    {
        env->ExceptionClear();
        return {};
    }

    std::unique_lock<std::mutex> lock(pickerMutex);
    if (!pickerCondition.wait_for(lock, std::chrono::minutes(10), [] { return pickerDone; }))
    {
        return {};
    }
    return std::filesystem::path(pickerPath);
}

void openFolder(const std::string& path)
{
    JNIEnv* env = jniEnv();
    jobject activity = activityObject();
    if (env == nullptr || activity == nullptr)
    {
        return;
    }
    jclass cls = env->GetObjectClass(activity);
    if (cls == nullptr)
    {
        env->ExceptionClear();
        return;
    }
    jmethodID method = env->GetMethodID(cls, "openFolder", "(Ljava/lang/String;)V");
    if (method != nullptr)
    {
        jstring jpath = env->NewStringUTF(path.c_str());
        env->CallVoidMethod(activity, method, jpath);
        if (jpath != nullptr)
        {
            env->DeleteLocalRef(jpath);
        }
    }
    if (env->ExceptionCheck())
    {
        env->ExceptionClear();
    }
    env->DeleteLocalRef(cls);
}

} // namespace RevisionEngine::platform::android

extern "C" JNIEXPORT void JNICALL Java_com_vimdo_revision11_Revision11Activity_nativeDismissed(JNIEnv*, jclass)
{
    std::lock_guard<std::mutex> lock(RevisionEngine::platform::android::dialogMutex);
    RevisionEngine::platform::android::dialogDismissed = true;
    RevisionEngine::platform::android::dialogCondition.notify_all();
}

extern "C" JNIEXPORT void JNICALL Java_com_vimdo_revision11_Revision11Activity_nativeFilePicked(JNIEnv* env, jclass, jstring path)
{
    std::string value;
    if (path != nullptr)
    {
        const char* utf8 = env->GetStringUTFChars(path, nullptr);
        if (utf8 != nullptr)
        {
            value = utf8;
            env->ReleaseStringUTFChars(path, utf8);
        }
    }
    {
        std::lock_guard<std::mutex> lock(RevisionEngine::platform::android::pickerMutex);
        RevisionEngine::platform::android::pickerPath = value;
        RevisionEngine::platform::android::pickerDone = true;
    }
    RevisionEngine::platform::android::pickerCondition.notify_all();
}
