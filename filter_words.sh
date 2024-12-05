#!/bin/bash

# Input file containing the dictionary of valid words
valid_words_list="valid_words.txt"

# Filter words that:
# - Are exactly 7 letters long
# - Do not contain 's' or 'S'
# - Have no repeated letters
grep -P -o '\b(?!.*[sS])(?!.*(.).*\1)[a-zA-Z]{7}\b' "$valid_words_list" > "seven_letter_words.txt"
