/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** parser
*/

#include "../../include/sbml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void parser_free(sbml_t *parser)
{
    free_word_array(parser->file_lines);
    free_tags(parser->tags);
}

static void parser_init(sbml_t *parser)
{
    parser->tags = NULL;
    parser->has_flag_e = 0;
    parser->has_flag_i = 0;
    parser->json = 0;
    parser->react = NULL;
    parser->comp = NULL;
    parser->species = NULL;
}

static void do_tags(sbml_t *parser)
{
    get_tags(parser);
    merge_sort_tags(&parser->tags);
    print_tags(parser);
}

int do_parser(int ac, char **av)
{
    sbml_t parser;
    char **between;

    parser_init(&parser);
    if (get_args(&parser, ac, av)){
        printf("nope\n");
        return 84;
    }
    parser.file_lines = get_all_lines(av[1]);
    if (!parser.has_flag_i)
        do_tags(&parser);
    else
        get_info(&parser);
    parser_free(&parser);
    return 0;
}
