spellingbee: spellingbee.c interface.c letter_generation.c word_validation.c game_logic.c spellingbee.h 
	gcc -o spellingbee spellingbee.c interface.c letter_generation.c word_validation.c game_logic.c

test: test-app.c interface.c letter_generation.c word_validation.c game_logic.c spellingbee.h
	gcc -o test --coverage test-app.c interface.c letter_generation.c word_validation.c game_logic.c

clean: 
		rm -f *o *.gcda *.gcno *.gcov test




# test: spellingbee.c interface.c letter_generation.c word_validation.c
# 		gcc -o test --coverage spellingbee.c interface.c letter_generation.c word_validation.c

