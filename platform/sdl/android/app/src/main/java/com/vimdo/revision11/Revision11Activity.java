package com.vimdo.revision11;

import android.app.AlertDialog;
import android.content.Context;
import android.content.DialogInterface;
import android.content.Intent;
import android.graphics.Insets;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.os.VibrationEffect;
import android.os.Vibrator;
import android.provider.DocumentsContract;
import android.util.Log;
import android.view.View;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import android.view.inputmethod.InputMethodManager;
import android.widget.Toast;

import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;

import org.libsdl.app.SDLActivity;

/**
 * Hosts the SDL2 native main loop and provides the Android-native fatal error
 * dialog used by the startup resource checks.
 *
 * The native side calls {@link #showFatalError(String, String)} and blocks until
 * the dialog is dismissed. OK releases the native wait and finishes the
 * activity so the process cannot continue starting the game.
 */
public class Revision11Activity extends SDLActivity
{
    private static final String TAG = "Revision11";
    private static final int REQUEST_PICK_SKIN = 0x5D11;

    private static Revision11Activity current;

    private volatile int[] safeInsets = new int[] {0, 0, 0, 0};
    private boolean folderLaunching = false;
    /**
     * How long the system bars are allowed to stay on screen after they appear:
     * long enough for a deliberate swipe to be used, short enough that a bar the
     * system failed to clear does not remain visible.
     */
    private static final long IMMERSIVE_REAPPLY_DELAY_MS = 2000;

    private boolean immersiveReapplyScheduled = false;
    private final Runnable immersiveReapply = new Runnable()
    {
        @Override
        public void run()
        {
            immersiveReapplyScheduled = false;
            if (isScreenKeyboardShown())
            {
                // The IME owns the window while it is open; hiding the bars
                // underneath it makes some devices push them back over the
                // keyboard instead.
                return;
            }
            applyImmersiveMode();
        }
    };

    /** Implemented by the native layer; releases the blocked startup thread. */
    public static native void nativeDismissed();

    /** Returns the chosen (cached) file path, or null when the picker was cancelled. */
    public static native void nativeFilePicked(String path);

    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        // SDLActivity starts the native thread from onCreate, so publish the
        // instance first to avoid a race with the resource checks.
        current = this;
        super.onCreate(savedInstanceState);
        applyImmersiveMode();
        installInsetsListener();
        installSystemUiVisibilityListener();
        // SDLActivity posts its non-fullscreen window style while it starts up
        // (see setWindowStyle(false) in its onCreate). Apply the immersive mode
        // once more after that command has been handled so its window flags cannot win the race.
        final Window startupWindow = getWindow();
        final View startupDecor = startupWindow != null ? startupWindow.getDecorView() : null;
        if (startupDecor != null)
        {
            startupDecor.postDelayed(new Runnable()
            {
                @Override
                public void run()
                {
                    applyImmersiveMode();
                }
            }, 500);
        }
    }

    /** Tracks the display cutout and gesture/navigation insets for the native UI. */
    private void installInsetsListener()
    {
        final Window window = getWindow();
        if (window == null) {
            return;
        }
        final View decor = window.getDecorView();
        if (decor == null) {
            return;
        }
        decor.setOnApplyWindowInsetsListener(new View.OnApplyWindowInsetsListener()
        {
            @Override
            public WindowInsets onApplyWindowInsets(View view, WindowInsets insets)
            {
                updateSafeInsets();
                if (systemBarsShown(insets))
                {
                    scheduleImmersiveReapply();
                }
                return view.onApplyWindowInsets(insets);
            }
        });
        decor.requestApplyInsets();
    }

    /**
     * Older devices (API 21-29) do not always keep sticky immersive mode: the
     * status and navigation bars come back when the IME closes, when a dialog is
     * dismissed or after a swipe, and then stay on screen. Put the legacy flags
     * back a moment after they become visible, so a deliberate swipe still has
     * time to be used while a stuck system bar is cleared.
     */
    @SuppressWarnings("deprecation")
    private void installSystemUiVisibilityListener()
    {
        final Window window = getWindow();
        if (window == null || Build.VERSION.SDK_INT >= 30)
        {
            return;
        }
        final View decor = window.getDecorView();
        if (decor == null)
        {
            return;
        }
        decor.setOnSystemUiVisibilityChangeListener(new View.OnSystemUiVisibilityChangeListener()
        {
            @Override
            public void onSystemUiVisibilityChange(int visibility)
            {
                final int hidden = View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION;
                if ((visibility & hidden) == hidden)
                {
                    return;
                }
                scheduleImmersiveReapply();
            }
        });
    }

    /**
     * Schedules one re-hide for the bars that have just appeared. The delay lets
     * a deliberate swipe through to the notification shade, while a bar the
     * system failed to clear is removed again a moment later.
     */
    private void scheduleImmersiveReapply()
    {
        if (immersiveReapplyScheduled || isScreenKeyboardShown())
        {
            return;
        }
        final Window window = getWindow();
        if (window == null)
        {
            return;
        }
        final View decor = window.getDecorView();
        if (decor == null)
        {
            return;
        }
        immersiveReapplyScheduled = true;
        decor.removeCallbacks(immersiveReapply);
        decor.postDelayed(immersiveReapply, IMMERSIVE_REAPPLY_DELAY_MS);
    }

    /** True when the status or navigation bar is currently taking up space. */
    private boolean systemBarsShown(WindowInsets insets)
    {
        if (Build.VERSION.SDK_INT < 30)
        {
            // Below API 30 the legacy flags report their own visibility
            // changes; the insets stay non-zero for the cutout, so they are not
            // a reliable signal there.
            return false;
        }
        return insets.isVisible(WindowInsets.Type.statusBars()) || insets.isVisible(WindowInsets.Type.navigationBars());
    }

    /**
     * Physical-pixel insets of the display cutout and gesture/navigation area.
     * Cached on the UI thread because the native render loop reads this from its
     * own thread every frame (and must never touch views off the UI thread).
     */
    public int[] getSafeInsets()
    {
        final int[] copy = safeInsets;
        return new int[] {copy[0], copy[1], copy[2], copy[3]};
    }

    private void updateSafeInsets()
    {
        final Window window = getWindow();
        if (window == null)
        {
            return;
        }
        final View decor = window.getDecorView();
        if (decor == null)
        {
            return;
        }
        final WindowInsets insets = decor.getRootWindowInsets();
        if (insets == null)
        {
            return;
        }
        int left = 0;
        int top = 0;
        int right = 0;
        int bottom = 0;
        if (Build.VERSION.SDK_INT >= 30)
        {
            final Insets bars = insets.getInsets(WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
            left = bars.left;
            top = bars.top;
            right = bars.right;
            bottom = bars.bottom;
        }
        else
        {
            left = insets.getSystemWindowInsetLeft();
            top = insets.getSystemWindowInsetTop();
            right = insets.getSystemWindowInsetRight();
            bottom = insets.getSystemWindowInsetBottom();
            if (Build.VERSION.SDK_INT >= 28 && insets.getDisplayCutout() != null)
            {
                final android.view.DisplayCutout cutout = insets.getDisplayCutout();
                left = Math.max(left, cutout.getSafeInsetLeft());
                top = Math.max(top, cutout.getSafeInsetTop());
                right = Math.max(right, cutout.getSafeInsetRight());
                bottom = Math.max(bottom, cutout.getSafeInsetBottom());
            }
        }
        if (Build.VERSION.SDK_INT >= 29)
        {
            final Insets gesture = insets.getSystemGestureInsets();
            left = Math.max(left, gesture.left);
            top = Math.max(top, gesture.top);
            right = Math.max(right, gesture.right);
            bottom = Math.max(bottom, gesture.bottom);
        }

        safeInsets = new int[] {left, top, right, bottom};
    }

    @Override
    protected void onResume()
    {
        super.onResume();
        // The folder picker has returned (or the game regained focus):
        // allow the next Open Folder tap to launch it again.
        folderLaunching = false;
        applyImmersiveMode();
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus)
    {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus)
        {
            applyImmersiveMode();
            updateSafeInsets();
        }
    }

    @Override
    public void onConfigurationChanged(android.content.res.Configuration newConfig)
    {
        super.onConfigurationChanged(newConfig);
        // Rotations and resizes can bring the bars back without a focus change.
        applyImmersiveMode();
    }

    /**
     * The game is always fullscreen on Android, so the status/notification
     * tray and navigation bar must stay hidden. Re-applying this on resume and
     * focus changes also recovers from transient system-bar swipes.
     */
    private void applyImmersiveMode()
    {
        final Window window = getWindow();
        if (window == null)
        {
            return;
        }

        window.clearFlags(WindowManager.LayoutParams.FLAG_FORCE_NOT_FULLSCREEN);

        if (Build.VERSION.SDK_INT >= 28)
        {
            window.getAttributes().layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
        }

        if (Build.VERSION.SDK_INT >= 30)
        {
            // The insets controller owns system bar visibility here.
            window.clearFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
            window.setDecorFitsSystemWindows(false);
            final WindowInsetsController controller = window.getInsetsController();
            if (controller != null)
            {
                controller.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
                controller.hide(WindowInsets.Type.systemBars());
            }
        }
        else
        {
            window.addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
            window.getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
        }

        final View decor = window.getDecorView();
        if (decor != null)
        {
            decor.post(new Runnable()
            {
                @Override
                public void run()
                {
                    updateSafeInsets();
                }
            });
        }
    }

    /** Opens the document picker for a skin image. The native caller blocks until
     * {@link #onActivityResult(int, int, Intent)} returns a cached local path. */
    public void pickFile(final String title)
    {
        runOnUiThread(new Runnable()
        {
            @Override
            public void run()
            {
                try
                {
                    final Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
                    intent.addCategory(Intent.CATEGORY_OPENABLE);
                    intent.setType("image/*");
                    intent.putExtra(Intent.EXTRA_MIME_TYPES, new String[] {"image/png", "image/jpeg"});
                    intent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
                    startActivityForResult(Intent.createChooser(intent, title), REQUEST_PICK_SKIN);
                }
                catch (Throwable t)
                {
                    Log.e(TAG, "Unable to open the skin picker", t);
                    nativeFilePicked(null);
                }
            }
        });
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data)
    {
        if (requestCode == REQUEST_PICK_SKIN)
            {
            String path = null;
            if (resultCode == RESULT_OK && data != null && data.getData() != null)
            {
                path = copyPickedImageToCache(data.getData());
            }
            nativeFilePicked(path);
            return;
        }
        super.onActivityResult(requestCode, resultCode, data);
    }

    private String copyPickedImageToCache(Uri uri)
    {
        FileOutputStream out = null;
        InputStream in = null;
        try
        {
            final File destination = new File(getCacheDir(), "uploaded_skin.png");
            in = getContentResolver().openInputStream(uri);
            if (in == null)
            {
                return null;
            }
            out = new FileOutputStream(destination);
            final byte[] buffer = new byte[16384];
            int read;
            while ((read = in.read(buffer)) > 0)
            {
                out.write(buffer, 0, read);
            }
            out.flush();
            return destination.getAbsolutePath();
        }
        catch (Throwable t)
        {
            Log.e(TAG, "Unable to copy the selected skin", t);
            return null;
        }
        finally
        {
            try
            {
                if (out != null) out.close();
            }
            catch (Throwable ignored)
            {
            }
            try
            {
                if (in != null) in.close();
            }
            catch (Throwable ignored)
            {
            }
        }
    }

    /**
     * Attmpt to Launch the system folder picker at the texture-pack directory.
     * Currently doesn't work correctly.
     */
    public void openFolder(final String path)
    {
        if (path == null)
        {
            return;
        }
        runOnUiThread(new Runnable()
        {
            @Override
            public void run()
            {
                if (folderLaunching || isFinishing() || isDestroyed())
                {
                    return;
                }
                final File directory = new File(path);
                if (!directory.exists())
                {
                    //noinspection ResultOfMethodCallIgnored
                    directory.mkdirs();
                }

                final Uri documentUri = buildFolderUri(path);

                folderLaunching = true;
                try
                {
                    final Intent tree = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
                    if (documentUri != null && Build.VERSION.SDK_INT >= 26)
                    {
                        tree.putExtra(DocumentsContract.EXTRA_INITIAL_URI, documentUri);
                    }
                    tree.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
                    startActivity(tree);
                }
                catch (Throwable t)
                {
                    folderLaunching = false;
                    Log.e(TAG, "No document browser is available", t);
                    Toast.makeText(Revision11Activity.this, path, Toast.LENGTH_LONG).show();
                }
            }
        });
    }

    /** Maps an external-storage path to a DocumentsProvider directory URI. */
    private Uri buildFolderUri(String path)
    {
        try
        {
            final String root = Environment.getExternalStorageDirectory().getAbsolutePath();
            if (path.startsWith(root + "/"))
            {
                String relative = path.substring(root.length() + 1);
                return DocumentsContract.buildDocumentUri("com.android.externalstorage.documents", "primary:" + relative);
            }
        }
        catch (Throwable t)
        {
            Log.w(TAG, "Unable to build a document URI for " + path, t);
        }
        return null;
    }

    /**
     * Chooses whether the window pans when the IME opens. Only the chat bar,
     * which sits against the bottom edge, asks for the pan; every other text
     * field keeps the window fixed so typing an option value does not shift
     * the game upwards. The native side calls this before starting text input,
     * so the mode is in place before the keyboard is shown.
     */
    public void setKeyboardPan(final boolean pan)
    {
        runOnUiThread(new Runnable()
        {
            @Override
            public void run()
            {
                if (!pan)
                {
                    return;
                }
                final Window window = getWindow();
                if (window == null)
                {
                    return;
                }
                // Must be in place before the keyboard opens.
                window.setSoftInputMode(WindowManager.LayoutParams.SOFT_INPUT_ADJUST_PAN);
            }
        });
    }

    public void hideKeyboard()
    {
        runOnUiThread(new Runnable()
        {
            @Override
            public void run()
            {
                final Window window = getWindow();
                if (window == null)
                {
                    return;
                }
                final View decor = window.getDecorView();
                if (decor == null)
                {
                    return;
                }
                final InputMethodManager imm = (InputMethodManager) getSystemService(Context.INPUT_METHOD_SERVICE);
                if (imm != null)
                {
                    imm.hideSoftInputFromWindow(decor.getWindowToken(), 0);
                }
                decor.postDelayed(new Runnable()
                {
                    @Override
                    public void run()
                    {
                        // Older devices release the pan offset only when the
                        // window is laid out after the keyboard is gone.
                        decor.requestLayout();
                        window.setSoftInputMode(WindowManager.LayoutParams.SOFT_INPUT_ADJUST_NOTHING);
                        applyImmersiveMode();
                    }
                }, 250);
            }
        });
    }

    /** Short haptic feedback used by the touch gameplay paths. */
    @SuppressWarnings("deprecation")
    public void vibrate(int milliSeconds)
    {
        final Vibrator vibrator = (Vibrator) getSystemService(VIBRATOR_SERVICE);
        if (vibrator == null || !vibrator.hasVibrator())
        {
            return;
        }
        final int duration = Math.max(1, milliSeconds);
        if (Build.VERSION.SDK_INT >= 26)
        {
            vibrator.vibrate(VibrationEffect.createOneShot(duration, VibrationEffect.DEFAULT_AMPLITUDE));
        } else
        {
            vibrator.vibrate(duration);
        }
    }

    @Override
    protected void onDestroy()
    {
        if (current == this)
        {
            current = null;
        }
        super.onDestroy();
    }

    /**
     * Shows a non-cancelable blocking warning. Returns false when no activity is
     * available to host the dialog; the caller then reports the error to logcat.
     */
    public static boolean showFatalError(final String title, final String message)
    {
        final Revision11Activity activity = current;
        if (activity == null)
        {
            Log.e(TAG, "No activity to host the fatal dialog: " + title + ": " + message);
            return false;
        }

        activity.runOnUiThread(new Runnable()
        {
            @Override
            public void run()
            {
                if (activity.isFinishing() || activity.isDestroyed())
                {
                    Log.e(TAG, "Activity is going away, cannot show fatal dialog: " + message);
                    nativeDismissed();
                    return;
                }

                try
                {
                    AlertDialog.Builder builder = new AlertDialog.Builder(activity);
                    builder.setTitle(title);
                    builder.setMessage(message);
                    builder.setCancelable(false);
                    builder.setPositiveButton(android.R.string.ok, new DialogInterface.OnClickListener()
                    {
                        @Override
                        public void onClick(DialogInterface dialog, int which)
                        {
                            nativeDismissed();
                            activity.finishAndRemoveTask();
                        }
                    });

                    AlertDialog dialog = builder.create();
                    dialog.setCanceledOnTouchOutside(false);
                    // Any dismissal (including the activity being torn down)
                    // must release the blocked native thread.
                    dialog.setOnDismissListener(new DialogInterface.OnDismissListener()
                    {
                        @Override
                        public void onDismiss(DialogInterface dismissed)
                        {
                            nativeDismissed();
                        }
                    });
                    dialog.show();
                }
                catch (Throwable t)
                {
                    Log.e(TAG, "Failed to show the fatal dialog", t);
                    nativeDismissed();
                }
            }
        });
        return true;
    }
}
