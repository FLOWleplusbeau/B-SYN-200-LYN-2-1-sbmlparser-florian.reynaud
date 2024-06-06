/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** parser
*/

#include "../../include/sbml.h"

static void free_tag_attribute(tag_attribute_t *att)
{
    tag_attribute_t *current = att;
    tag_attribute_t *next = NULL;

    while (current) {
        next = current->next;
        free(current);
        current = next;
    }
}

static void free_tags(tag_t *tags)
{
    tag_t *current = tags;
    tag_t *next = NULL;

    while (current) {
        next = current->next;
        free_tag_attribute(current->attributes);
        free(current);
        current = next;
    }
}

static void parser_free(sbml_t *parser)
{
    free_word_array(parser->file_lines);
    free_tags(parser->tags);
}

int do_parser(int ac, char **av)
{
    sbml_t parser;

    parser.file_lines = get_all_lines(av[1]);
    parser.tags = NULL;
    get_tags(&parser);
    merge_sort_tags(&parser.tags);
    print_tags(&parser);
    parser_free(&parser);
    return 0;
}
