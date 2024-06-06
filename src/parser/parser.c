/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** parser
*/

#include "../../include/sbml.h"
#include <stdio.h>
#include <stdlib.h>

static void parser_free(sbml_t *parser)
{
    free_word_array(parser->file_lines);
}

static void get_tag(sbml_t *parser, const char *line)
{
    char *values = get_str_between_sep(line, '<', '>');

    if (values == NULL){
        free(values);
        return;
    }
    if (values[0] == '?' || values[0] == '\0' || values[0] == '/'){
        free(values);
        return;
    }
    printf("%s\n", values);
    free(values);
}

void get_tags(sbml_t *parser)
{
    for (int i = 0; parser->file_lines[i]; i++)
        get_tag(parser, parser->file_lines[i]);
}

int do_parser(int ac, char **av)
{
    sbml_t parser;

    parser.file_lines = get_all_lines(av[1]);
    get_tags(&parser);
    parser_free(&parser);
    return 0;
}
