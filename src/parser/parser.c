/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** parser
*/

#include "../../include/sbml.h"
#include <stdio.h>
#include <string.h>

static void parser_free(sbml_t *parser)
{
    free_word_array(parser->file_lines);
    free_tags(parser->tags);
}

int do_parser(int ac, char **av)
{
    sbml_t parser;

    parser.tags = NULL;
    parser.has_flag_e = 0;
    parser.has_flag_i = 0;
    parser.json = 0;
    if (get_args(&parser, ac, av)){
        printf("nope\n");
        return 84;
    }
    print_args(&parser);
    parser.file_lines = get_all_lines(av[1]);
    if (!parser.has_flag_i) {
        get_tags(&parser);
        merge_sort_tags(&parser.tags);
        print_tags(&parser);
    }
    parser_free(&parser);
    return 0;
}
