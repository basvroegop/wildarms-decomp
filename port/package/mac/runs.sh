# runs.sh -- for check.sh and make-mac.sh: two runs that are the same each time, by a scripted player; "runs PROGRAM..." leaves pictures and sound in this folder
runs() {
    mkdir -p build/port/shots/newgame
    # the logos, the film and the title
    "$@" --headless --fast --card1=none --card2=none --wav=title.wav --frames=3600 --shot=600:title-1.png,2000:title-2.png,3500:title-3.png > title.log 2>&1 || return 1
    # a new game: its first rooms, maps, texts and sounds
    "$@" --headless --fast --skip-intro --card1=none --card2=none --wav=game.wav --resolution=2 --play=port/tests/newgame.play,who=0,seed=1,frames=600 > game.log 2>&1 || return 1
}
