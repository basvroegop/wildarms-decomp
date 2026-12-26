// Folders.java -- where everything of the player's lies: port/sys/package.c knows the same places
package app.holmcross;

import android.content.Context;
import java.io.File;

final class Folders {
    // disc/ for the disc image, wildarms/ for the saves, the settings and the log. A computer reaches it over a cable, other apps do not.
    static File of( Context app ) {
        File shared = app.getExternalFilesDir( null );

        return shared != null ? shared : app.getFilesDir();
    }

    static File disc( Context app ) {
        return new File( of( app ), "disc" );
    }

    static File data( Context app ) {
        return new File( own( app ), "wildarms" );
    }

    // Tests on a player's own device have to leave the player's saves alone: port/android/thor.sh makes the file test-now, and for half an hour after that everything is in test/ instead.
    static File own( Context app ) {
        long since = System.currentTimeMillis() - new File( of( app ), "test-now" ).lastModified();

        return since >= 0 && since < 1800000 ? new File( of( app ), "test" ) : of( app );
    }

    // How the game ended, from android.c: a text for the player, or nothing when the player has ended it. No file: it is running, or Android has ended it.
    static File ended( Context app ) {
        return new File( app.getFilesDir(), "ended.txt" );
    }
}
