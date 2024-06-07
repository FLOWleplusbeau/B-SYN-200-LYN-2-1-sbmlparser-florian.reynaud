/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** tags
*/

#include "../../include/sbml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int check_errors(char *values)
{
    if (values == NULL)
        return 1;
    if (values[0] == '?' || values[0] == '\0' || values[0] == '/')
        return 1;
    return 0;
}

static void fill_type(char *type)
{
    for (int i = 0; i < TYPE_LEN; i++)
        type[i] = '\0';
}

static void add_tag_attribute(tag_t *tag, char *str)
{
    int i = 0;
    tag_attribute_t *att = malloc(sizeof(tag_attribute_t));
    char *value;

    for (i = 0; str[i] != '0' && str[i] != '='; i++);
    value = strndup(str, i);
    fill_type(att->type);
    strncpy(att->type, value, i);
    free(value);
    att->next = tag->attributes;
    tag->attributes = att;
}

static int check_tag_exist(sbml_t *parser, tag_t *tag)
{
    tag_t *current = parser->tags;

    while (current) {
        if (strcmp(current->type, tag->type) == 0)
            return 1;
        current = current->next;
    }
    return 0;
}

static void add_tag(sbml_t *parser, char **values)
{
    tag_t *tag = malloc(sizeof(tag_t));

    tag->attributes = NULL;
    fill_type(tag->type);
    strcpy(tag->type, values[0]);
    if (check_tag_exist(parser, tag)) {
        free(tag);
        return;
    }
    for (int i = 1; values[i]; i++) {
        add_tag_attribute(tag, values[i]);
    }
    merge_sort_attributes(&tag->attributes);
    tag->next = parser->tags;
    parser->tags = tag;
}

static void get_tag(sbml_t *parser, const char *line)
{
    char *str_values = get_str_between_sep(line, '<', '>');
    char **values;

    if (check_errors(str_values)){
        free(str_values);
        return;
    }
    values = my_str_to_word_array_tags(str_values);
    if (get_word_array_len(values) <= 1){
        free_word_array(values);
        free(str_values);
        return;
    }
    add_tag(parser, values);
    free_word_array(values);
    free(str_values);
}

void get_tags(sbml_t *parser)
{
    for (int i = 0; parser->file_lines[i]; i++)
        get_tag(parser, parser->file_lines[i]);
}

void print_tags(sbml_t *parser)
{
    tag_t *tag = parser->tags;
    tag_attribute_t *att;

    while (tag) {
        printf("%s\n", tag->type);
        att = tag->attributes;
        while (att) {
            printf("->%s\n", att->type);
            att = att->next;
        }
        tag = tag->next;
    }
}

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

void free_tags(tag_t *tags)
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
