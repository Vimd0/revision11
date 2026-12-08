#pragma once

#include <filesystem>
#include <string>

// Android-specific platform services used by AppPlatform.cpp and main.cpp.
// Only compiled into the Android target.
namespace RevisionEngine::platform::android
{

// App-private files directory (the Android equivalent of AppData).
std::filesystem::path internalFilesDir();

// App-specific external directory (Android/data/<package>/files), which users
// can write to over USB or adb without root. Empty when external storage is
// unavailable or read-only.
std::filesystem::path externalFilesDir();

// Copies the resource/ tree bundled in the APK assets into internal storage and
// returns the extracted directory. Returns an empty path when the APK has no
// bundled resources, the copy fails, or the extracted tree is incomplete.
std::filesystem::path ensureBundledResources();

// Shows a blocking, non-cancelable native AlertDialog. Returns once the user
// presses OK (or after a safety timeout).
void showFatalDialogBlocking(const std::string& title, const std::string& message);

// Ends the process after a fatal startup error.
[[noreturn]] void terminateApplication(int code);

// Plays a short haptic pulse through the host activity, when the device has a
// vibrator. Duration is in milliseconds.
void vibrate(int milliseconds);

// Selects whether the host window pans with the IME (chat) or stays fixed
// while the keyboard covers the screen (every other text field).
void setKeyboardPan(bool pan);

// Hides the soft keyboard and restores the window the keyboard panned aside.
void hideKeyboard();

// Display cutout / gesture-bar insets in physical pixels.
void safeAreaInsets(int& left, int& top, int& right, int& bottom);

// Opens the Android document picker for images and blocks the calling thread
// until the user picks or cancels. Returns a cached file path or an empty path.
std::filesystem::path pickFile(const std::string& title);

// Opens the system file browser at the directory when possible.
void openFolder(const std::string& path);

} // namespace RevisionEngine::platform::android
