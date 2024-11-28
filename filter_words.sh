#!/bin/bash

valid_words_list="valid_words.txt"

ggrep -P -o '\b(?!.*[sS])(?!.*(.).*\1)[a-zA-Z]{7}\b' "$valid_words_list" > "seven_letter_words.txt"
