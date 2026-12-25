#!/bin/sh
# note.sh -- make's shell when Setup's list is written (port/wasm.mk, STEPS): it runs nothing and notes what a recipe would run, for steps.py
#
# make calls it once for each line of a recipe. STEP_WRITES and STEP_READS are what the recipe makes and what it needs, SOURCE_DATE_EPOCH what it exports.
for command; do :; done                             # the last word
printf 'writes %s\nreads %s\nepoch %s\ncommand %s\n' "$STEP_WRITES" "$STEP_READS" "$SOURCE_DATE_EPOCH" "$(printf '%s' "$command" | tr '\n\t' '  ')" >> "$STEPS"
