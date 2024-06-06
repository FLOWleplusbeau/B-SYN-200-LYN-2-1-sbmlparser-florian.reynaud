/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** sbml
*/

#ifndef SBML_H_
    #define SBML_H_

    #include <string.h>
    #include <stdio.h>
    #include <fcntl.h>
    #include <unistd.h>
    #include <stdlib.h>


    #define HELP_SIZE 1248
    #define SBML_BUFFER_SIZE 48000

typedef struct sbml_s {
    char **file_lines;
}sbml_t;

int do_parser(int ac, char **av);

char **get_all_lines(const char *filepath);

void print_word_array(char **array);
void free_word_array(char **array);
char *get_str_between_sep(const char *str, char sep1, char sep2);
char **my_str_to_word_array_synthesis(char const *str);

#endif /* !SBML_H_ */
