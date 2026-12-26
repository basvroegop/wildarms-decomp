// Saves.java -- the player's saves out of the app and into it: single memory cards, or everything in a ZIP. Nothing of Android's in here (port/tests/android_app.py)
//
// They are the same files as on a PC and a Steam Deck, so a ZIP of the folder of saves there can be taken in as it is: only the names count, not the folders in it.
// - Out: the cards with their old ones, the settings, the save states. Not what goes with this device: the log, the state of who has gone away (port/sys/leave.c), and never
//   achievements.txt, which has the player's key.
// - In: first all of it is unpacked beside the others and looked at. Then the player is asked. Then what is replaced goes into a ZIP of its own, and only then each file takes its name.
package app.holmcross;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.List;
import java.util.TreeMap;
import java.util.zip.ZipEntry;
import java.util.zip.ZipException;
import java.util.zip.ZipInputStream;
import java.util.zip.ZipOutputStream;

final class Saves {
    static final int            CARD = 131072;                  // bytes
    private static final int    MOST_SETTINGS = 65536, MOST_STATE = 0x4000000;
    private static final String CARDS = "card[12]\\.mcd", OLD_CARDS = "card[12]\\.mcd\\.old[0-9]*", MAPS = "card[12]\\.mcd\\.maps", STATES = "(state-(0[1-9]|[123][0-9]|40)|quick)\\.wastate", SETTINGS = "settings\\.txt";

    static final class Wrong extends Exception {                // what is wrong, for the player
        Wrong( String text ) {
            super( text );
        }
    }

    /* ===== Out ===== */

    // Their names in the ZIP, and so below the folder of the data.
    static List<String> all( File data ) {
        ArrayList<String>   names = new ArrayList<>();

        for ( String name : list( data ) ) {
            if ( name.matches( CARDS + "|" + OLD_CARDS + "|" + MAPS + "|" + SETTINGS ) ) {
                names.add( name );
            }
        }
        for ( String name : list( new File( data, "states" ) ) ) {
            if ( name.matches( STATES ) ) {
                names.add( "states/" + name );
            }
        }
        return names;
    }

    private static String[] list( File folder ) {
        String[] names = folder.list();

        if ( names == null ) {
            return new String[0];
        }
        java.util.Arrays.sort( names );
        return names;
    }

    static void pack( File data, List<String> names, OutputStream to ) throws IOException {
        try ( ZipOutputStream zip = new ZipOutputStream( to ) ) {
            for ( String name : names ) {
                File        file = new File( data, name );
                ZipEntry    entry = new ZipEntry( "wildarms/" + name );

                entry.setTime( file.lastModified() );
                zip.putNextEntry( entry );
                try ( FileInputStream from = new FileInputStream( file ) ) {
                    copy( from, zip, MOST_STATE );
                }
                zip.closeEntry();
            }
        }
    }

    // How many bytes; more than most: one too many.
    static long copy( InputStream from, OutputStream to, long most ) throws IOException {
        byte[]  piece = new byte[65536];
        long    done = 0;
        int     n;

        while ( done <= most && ( n = from.read( piece, 0, (int)Math.min( piece.length, most - done + 1 ) ) ) > 0 ) {
            to.write( piece, 0, n );
            done += n;
        }
        return done;
    }

    /* ===== In ===== */

    // What has been chosen, in files of its own in the folder "stage". The names are as in "all", or CARD_ONLY: then the player has to say which card it becomes.
    static final String CARD_ONLY = "card";

    static List<String> stage( InputStream from, File stage ) throws IOException, Wrong {
        byte[]                  head = new byte[4];
        int                     have = 0, n;
        InputStream             all;
        TreeMap<String, File>   found = new TreeMap<>();

        clear( stage );
        if ( !stage.mkdirs() ) {
            throw new IOException( "no room beside the saves" );
        }
        while ( have < 4 && ( n = from.read( head, have, 4 - have ) ) > 0 ) {
            have += n;
        }
        all = new java.io.SequenceInputStream( new java.io.ByteArrayInputStream( head, 0, have ), from );
        if ( head[0] == 'P' && head[1] == 'K' ) {
            unpack( all, stage, found );
        } else {
            take( CARD_ONLY, all, stage, found );
        }
        return new ArrayList<>( found.keySet() );
    }

    private static void unpack( InputStream from, File stage, TreeMap<String, File> found ) throws IOException, Wrong {
        ZipInputStream  zip = new ZipInputStream( from );
        ZipEntry        entry;

        try {
            while ( ( entry = zip.getNextEntry() ) != null ) {
                String name = entry.getName();

                name = name.substring( Math.max( name.lastIndexOf( '/' ), name.lastIndexOf( '\\' ) ) + 1 );
                if ( name.matches( CARDS + "|" + OLD_CARDS + "|" + MAPS + "|" + SETTINGS ) ) {
                    take( name, zip, stage, found );
                } else if ( name.matches( STATES ) ) {
                    take( "states/" + name, zip, stage, found );
                }
            }
        } catch ( ZipException | java.io.EOFException e ) {
            throw new Wrong( "This ZIP file is damaged, or not whole." );
        } catch ( IllegalArgumentException e ) {                // a name in no language that it knows
            throw new Wrong( "This ZIP file cannot be read." );
        }
        if ( found.isEmpty() ) {
            throw new Wrong( "There are no saves in this ZIP file. Wanted are card1.mcd, card2.mcd, settings.txt, or save states (.wastate)." );
        }
    }

    private static void take( String name, InputStream from, File stage, TreeMap<String, File> found ) throws IOException, Wrong {
        boolean isMaps = name.matches( MAPS ), isCard = !name.contains( "/" ) && !isMaps && !name.matches( SETTINGS );
        long    most = isCard ? CARD : isMaps || name.contains( "/" ) ? MOST_STATE : MOST_SETTINGS, size;
        File    to = new File( stage, name.replace( '/', '-' ) );
        byte[]  head = new byte[8];

        if ( found.containsKey( name ) ) {
            throw new Wrong( "\"" + name + "\" is in this ZIP file more than once, so it is not clear which one is meant." );
        }
        try ( FileOutputStream out = new FileOutputStream( to ) ) {
            size = copy( from, out, most );
            out.getFD().sync();
        }
        try ( FileInputStream again = new FileInputStream( to ) ) {
            if ( again.read( head ) < 0 ) {
                head[0] = 0;
            }
        }
        if ( isCard && ( size != CARD || ( head[0] != 'M' || head[1] != 'C' ) && !name.matches( OLD_CARDS ) ) ) {
            throw new Wrong( ( name.equals( CARD_ONLY ) ? "This file" : "\"" + name + "\" in this ZIP file" )
                             + " is no image of a memory card. Wanted is a raw one, as most emulators have it (.mcd, .mcr, .mc): 131,072 bytes, which begin with \"MC\"." );
        }
        if ( isMaps && ( size > most || !new String( head, "ISO-8859-1" ).startsWith( "WAMAPS" ) ) ) {
            throw new Wrong( "\"" + name + "\" in this ZIP file is not what the game keeps of the maps." );
        }
        if ( name.contains( "/" ) && ( size > most || !new String( head, "ISO-8859-1" ).equals( "WASTATE\n" ) ) ) {
            throw new Wrong( "\"" + name + "\" in this ZIP file is no save state." );
        }
        if ( name.matches( SETTINGS ) && size > most ) {
            throw new Wrong( "The settings in this ZIP file are none." );
        }
        found.put( name, to );
    }

    // card: 1 or 2, for CARD_ONLY.
    static String target( String name, int card ) {
        return name.equals( CARD_ONLY ) ? "card" + card + ".mcd" : name;
    }

    // Those of ours that would be replaced and are not the same anyway.
    static List<String> replaced( File data, File stage, List<String> names, int card ) throws IOException {
        ArrayList<String> old = new ArrayList<>();

        for ( String name : names ) {
            File ours = new File( data, target( name, card ) );

            if ( ours.exists() && !isSame( ours, new File( stage, name.replace( '/', '-' ) ) ) ) {
                old.add( target( name, card ) );
            }
        }
        return old;
    }

    private static boolean isSame( File one, File other ) throws IOException {
        return one.length() == other.length() && java.util.Arrays.equals( bytes( one ), bytes( other ) );
    }

    private static byte[] bytes( File file ) throws IOException {
        ByteArrayOutputStream room = new ByteArrayOutputStream();

        try ( FileInputStream from = new FileInputStream( file ) ) {
            copy( from, room, MOST_STATE );
        }
        return room.toByteArray();
    }

    // The old ones first go into data/before-DATE.zip. Its name, or null when there was nothing to keep.
    static String apply( File data, File stage, List<String> names, int card, String date ) throws IOException {
        List<String>    old = replaced( data, stage, names, card );
        String          kept = null;

        if ( !old.isEmpty() ) {
            File zip, part = new File( data, "before.part" );
            int  i = 1;

            do {
                kept = "before-" + date + ( i == 1 ? "" : "-" + i ) + ".zip";
                zip = new File( data, kept );
                i++;
            } while ( zip.exists() );
            try ( FileOutputStream out = new FileOutputStream( part ) ) {
                pack( data, old, out );
            }
            if ( !part.renameTo( zip ) ) {
                throw new IOException( "the old saves cannot be put aside" );
            }
        }
        new File( data, "states" ).mkdirs();
        for ( String name : names ) {
            if ( !new File( stage, name.replace( '/', '-' ) ).renameTo( new File( data, target( name, card ) ) ) ) {
                throw new IOException( "\"" + target( name, card ) + "\" does not get to its place" );
            }
        }
        clear( stage );
        return kept;
    }

    static void clear( File stage ) {
        for ( String name : list( stage ) ) {
            new File( stage, name ).delete();
        }
        stage.delete();
    }
}
