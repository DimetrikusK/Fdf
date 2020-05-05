all:
	gcc -Wall -Wextra -Werror code_src/*.c libft/libft.a -I headers/*.h

debug:
	gcc -g code_src/*.c libft/libft.a -I headers/*.h
