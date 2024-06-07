##
## EPITECH PROJECT, 2024
## B-SYN-200-LYN-2-1-sbmlparser-lorenzo.la-rocca
## File description:
## Makefile
##

SRC	=	src/main.c	\
		src/readfile.c	\
		src/utils.c	\
		src/parser/parser.c	\
		src/parser/tags.c	\
		src/parser/tags_word_array.c	\
		src/parser/sort_tags.c	\
		src/parser/get_args.c	\
		requirement.c	\

OBJ	=	$(SRC:.c=.o)

BIN	=	SBMLparser

all:	$(BIN)

clean:
	rm -rf $(OBJ)

fclean:	clean
	rm -rf $(BIN)

re:	fclean	$(BIN)

$(BIN):	$(OBJ)
	gcc -o $(BIN) $(OBJ) -g3
