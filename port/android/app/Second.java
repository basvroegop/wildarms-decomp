// Second.java -- a second display below the game, as the AYN Thor has it: a window of the game there, and the program's pictures in it (port/sys/lower.c makes them)
//
// The window is a Presentation: Android's own way for an app to have something on another display without a second activity, which would bring that display's launcher along.
// It is the first display marked for that other than the one the game is on. Displays may come and go, or be switched off, while the game runs.
//
// It never takes the focus. Android sends the buttons of the controller to the window that has it, and a window without FLAG_NOT_FOCUSABLE would take it at the first touch below. It does take
// the touches themselves, all of them: else they would reach whatever lies under it, and that would get the focus. What they do is the program's affair (port/sys/lowertouch.c).
//
// It is there only while the setting is on and the game is seen. The last picture stays here, for the program makes a new one only when there is something new on it.
package app.holmcross;

import android.app.Presentation;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.graphics.Point;
import android.graphics.Rect;
import android.graphics.drawable.ColorDrawable;
import android.hardware.display.DisplayManager;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;
import android.view.Display;
import android.view.MotionEvent;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import java.nio.ByteBuffer;

final class Second implements DisplayManager.DisplayListener {
    private static final String NAME = "Holmcross";
    private static final int    MOST = 2160;        // dots, as lower.c has it. A television is shown fewer, and makes them larger itself

    private final Game              game;
    private final DisplayManager    displays;
    private final Handler           main = new Handler( Looper.getMainLooper() );

    // These only in the app's main thread:
    private Display     display;                    // null: there is none, or it is off
    private Window2     window;
    private boolean     isSeen;

    private volatile boolean    isWanted;
    private volatile int        size;               // w << 16 | h

    private Bitmap              picture;            // with this
    private volatile boolean    isWhole;            // it has a picture
    private Bitmap              piece;              // of it, the last one that was new
    private SurfaceHolder       surface;            // the same; null: there is none now

    Second( Game game ) {
        this.game = game;
        displays = (DisplayManager)game.getSystemService( Context.DISPLAY_SERVICE );
        displays.registerDisplayListener( this, main );
        look();
    }

    void end() {
        displays.unregisterDisplayListener( this );
        display = null;
        follow();
    }

    void isSeen( boolean is ) {
        isSeen = is;
        look();
    }

    /* ===== The display ===== */

    // The one the game is on: the activity knows it only when it has a window, and that is the first one until somebody moves it.
    private Display find() {
        Display own = game.getDisplay();
        int     ownId = own == null ? Display.DEFAULT_DISPLAY : own.getDisplayId();

        for ( Display one : displays.getDisplays( DisplayManager.DISPLAY_CATEGORY_PRESENTATION ) ) {
            if ( one.getDisplayId() != ownId && one.isValid() && one.getState() != Display.STATE_OFF ) {
                return one;
            }
        }
        return null;
    }

    private void look() {
        Display found = find();
        int     now = 0;

        if ( found != null ) {
            Point dots = new Point();

            found.getRealSize( dots );
            while ( dots.x > MOST || dots.y > MOST ) {
                dots.x /= 2;
                dots.y /= 2;
            }
            now = dots.x << 16 | dots.y;
        }
        if ( now != size || ( found == null ) != ( display == null ) || ( found != null && found.getDisplayId() != display.getDisplayId() ) ) {
            Log.i( NAME, "second display: " + ( found == null ? "none" : found.getDisplayId() + ", " + ( now >> 16 ) + " x " + ( now & 0xFFFF ) ) );
            close();                                // a new window for another display, or for one that has been turned
        }
        display = found;
        size = now;
        follow();
    }

    @Override
    public void onDisplayAdded( int id ) {
        look();
    }

    @Override
    public void onDisplayRemoved( int id ) {
        look();
    }

    @Override
    public void onDisplayChanged( int id ) {
        look();
    }

    /* ===== The window ===== */

    // As port.h has them.
    private static final int DOWN = 0, MOVE = 1, UP = 2, AWAY = 3;

    private final class Window2 extends Presentation implements SurfaceHolder.Callback {
        Window2( Display on ) {
            super( game, on );
        }

        @Override
        protected void onCreate( Bundle saved ) {
            Window                      window = getWindow();
            WindowManager.LayoutParams  how = window.getAttributes();
            SurfaceView                 view = new SurfaceView( getContext() );

            super.onCreate( saved );
            window.addFlags( WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE | WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS | WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON );
            window.setBackgroundDrawable( new ColorDrawable( Color.BLACK ) );
            how.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS;
            window.setAttributes( how );
            window.setDecorFitsSystemWindows( false );
            view.getHolder().setFixedSize( size >> 16, size & 0xFFFF );
            view.getHolder().setFormat( PixelFormat.RGBX_8888 );            // else it is 16 bits
            view.getHolder().addCallback( this );
            view.setOnTouchListener( Second.this::onTouch );
            setContentView( view );
            setCancelable( false );
        }

        @Override
        protected void onStart() {
            WindowInsetsController bars = getWindow().getInsetsController();

            super.onStart();
            if ( bars != null ) {
                bars.setSystemBarsBehavior( WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE );
                bars.hide( WindowInsets.Type.systemBars() );
            }
        }

        @Override
        public void surfaceCreated( SurfaceHolder holder ) {
        }

        @Override
        public void surfaceChanged( SurfaceHolder holder, int form, int w, int h ) {
            synchronized ( Second.this ) {
                surface = holder;
                draw( null );
            }
        }

        // The program's thread draws only with the same lock, so it is done with the surface when this returns.
        @Override
        public void surfaceDestroyed( SurfaceHolder holder ) {
            synchronized ( Second.this ) {
                if ( surface == holder ) {
                    surface = null;
                }
            }
        }
    }

    // In the dots of the picture, which may be fewer than those of the display.
    private void tell( int what, View view, MotionEvent event, int which ) {
        int across = size >> 16, down = size & 0xFFFF;

        if ( view.getWidth() > 0 && view.getHeight() > 0 ) {
            Game.touchedSecond( what, event.getPointerId( which ), (int)( event.getX( which ) * across / view.getWidth() ), (int)( event.getY( which ) * down / view.getHeight() ) );
        }
    }

    private boolean onTouch( View view, MotionEvent event ) {
        int which = event.getActionIndex();

        if ( !isWhole ) {
            return true;                        // the program has not shown anything yet, so it may not know of fingers either
        }
        switch ( event.getActionMasked() ) {
        case MotionEvent.ACTION_DOWN:
        case MotionEvent.ACTION_POINTER_DOWN:
            tell( DOWN, view, event, which );
            break;
        case MotionEvent.ACTION_MOVE:
            for ( int i = 0; i < event.getPointerCount(); i++ ) {
                tell( MOVE, view, event, i );
            }
            break;
        case MotionEvent.ACTION_UP:
        case MotionEvent.ACTION_POINTER_UP:
            tell( UP, view, event, which );
            break;
        case MotionEvent.ACTION_CANCEL:
            for ( int i = 0; i < event.getPointerCount(); i++ ) {
                tell( AWAY, view, event, i );
            }
            break;
        }
        return true;
    }

    private void close() {
        if ( window != null ) {
            window.dismiss();
            window = null;
        }
    }

    // What is there is made what should be there.
    private void follow() {
        if ( display == null || !isSeen || !isWanted ) {
            close();
        } else if ( window == null || !window.isShowing() ) {
            close();
            window = new Window2( display );
            try {
                window.show();
            } catch ( WindowManager.InvalidDisplayException e ) {       // it has just gone; the listener will hear of it
                Log.w( NAME, "second display", e );
                window = null;
            }
        }
    }

    /* ===== For the program (android.c), from a thread of its own ===== */

    int size( boolean wanted ) {
        if ( wanted != isWanted ) {
            isWanted = wanted;
            main.post( this::follow );
        }
        return size;
    }

    // What is new of a picture of w x h dots: four bytes for each, red first. Theirs only until this returns. While the leader walks over the map that is a small part
    // in every frame, and Android draws no more than that. True: this is
    // the first of these pictures here, and all of it has to come.
    synchronized boolean show( ByteBuffer dots, int w, int h, int left, int top, int across, int down ) {
        if ( picture == null || picture.getWidth() != w || picture.getHeight() != h ) {
            picture = Bitmap.createBitmap( w, h, Bitmap.Config.ARGB_8888 );
            picture.setHasAlpha( false );
            isWhole = false;
        }
        if ( across == w && down == h ) {
            picture.copyPixelsFromBuffer( dots );
            isWhole = true;
            draw( null );
            return false;
        }
        if ( !isWhole ) {
            return true;
        }
        if ( piece == null || piece.getWidth() != across || piece.getHeight() != down ) {
            piece = Bitmap.createBitmap( across, down, Bitmap.Config.ARGB_8888 );
            piece.setHasAlpha( false );
        }
        piece.copyPixelsFromBuffer( dots );
        new Canvas( picture ).drawBitmap( piece, left, top, null );
        draw( new Rect( left, top, left + across, top + down ) );
        return false;
    }

    // With the lock. What: the part that is new, null for all of it. Android makes it larger when it has to, for a surface that has nothing yet.
    private void draw( Rect what ) {
        Rect    size = surface == null ? null : surface.getSurfaceFrame();
        boolean isSame = size != null && picture != null && size.width() == picture.getWidth() && size.height() == picture.getHeight();
        Canvas  to = surface == null || picture == null ? null : surface.lockCanvas( isSame ? what : null );

        if ( to != null ) {
            to.drawBitmap( picture, null, new Rect( 0, 0, to.getWidth(), to.getHeight() ), null );
            surface.unlockCanvasAndPost( to );
        }
    }
}
