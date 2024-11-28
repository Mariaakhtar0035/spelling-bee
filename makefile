spellingbee: spellingbee.c interface.c letter_generation.c word_validation.c game_logic.c user_input.c spellingbee.h 
	gcc -o spellingbee spellingbee.c interface.c letter_generation.c word_validation.c game_logic.c user_input.c

test: test-app.c interface.c letter_generation.c word_validation.c game_logic.c spellingbee.h
	gcc -o test --coverage test-app.c interface.c letter_generation.c word_validation.c game_logic.c 

clean: 
		rm -f *o *.gcda *.gcno *.gcov test



