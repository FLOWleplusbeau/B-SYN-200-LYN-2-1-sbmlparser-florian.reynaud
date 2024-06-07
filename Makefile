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
		src/tags/tags.c	\
		src/tags/tags_word_array.c	\
		src/tags/sort_tags.c	\
		src/parser/get_args.c	\
		src/parser/info.c	\
		src/parser/search.c	\
		src/parser/final_print.c	\
		src/parser/get_lines_between.c	\
		src/parser/comp/comp.c	\
		src/parser/comp/sort_comp.c	\
		src/parser/species/species.c	\
		src/parser/species/sort_species.c	\
		src/parser/reactions/reactions.c	\
		src/parser/reactions/refs.c	\
		src/parser/reactions/sort_reactions.c	\
		src/parser/reactions/sort_refs.c	\
		src/parser/ids.c	\
		src/json/json.c	\
		src/json/json_base.c	\
		src/json/json_refs.c	\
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
