/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** get_args
*/

#include "../../include/sbml.h"

static int get_no_id(sbml_t *parser, int ac, char **av)
{
    if (strcmp(av[2], "-i") == 0) {
        parser->has_flag_i = 1;
        return 0;
    }
    return 84;
}

static int get_id(sbml_t *parser, int ac, char **av)
{
    if (strcmp(av[2], "-i") == 0) {
        parser->has_flag_i = 1;
        strncpy(parser->id, av[3], TYPE_LEN);
        return 0;
    }
    return 84;
}

static int get_id_5(sbml_t *parser, int ac, char **av)
{
    if (strcmp(av[2], "-i") == 0) {
        parser->has_flag_i = 1;
        strncpy(parser->id, av[3], TYPE_LEN);
    } else
        return 84;
    if (strcmp(av[4], "-e") == 0) {
        parser->has_flag_e = 1;
        return 0;
    }
    if (strcmp(av[4], "-json") == 0) {
        parser->json = 1;
        return 0;
    }
    return 84;
}

static int get_id_6(sbml_t *parser, int ac, char **av)
{
    if (strcmp(av[2], "-i") == 0) {
        parser->has_flag_i = 1;
        strncpy(parser->id, av[3], TYPE_LEN);
    } else
        return 84;
    if (strcmp(av[4], "-e") == 0) {
        parser->has_flag_e = 1;
    } else
        return 84;
    if (strcmp(av[5], "-json") == 0) {
        parser->json = 1;
        return 0;
    }
    return 84;
}

void print_args(sbml_t *parser)
{
    printf("flag -i: %d\n", parser->has_flag_i);
    if (parser->has_flag_i)
        printf("ID: %s\n", parser->id);
    printf("flag -e: %d\n", parser->has_flag_e);
    printf("flag json: %d\n", parser->json);
}

int get_args(sbml_t *parser, int ac, char **av)
{
    switch (ac) {
        case 2:
            return 0;
        case 3:
            return get_no_id(parser, ac, av);
        case 4:
            return get_id(parser, ac, av);
        case 5:
            return get_id_5(parser, ac, av);
        case 6:
            return get_id_6(parser, ac, av);
        default:
            return 84;
    }
}
