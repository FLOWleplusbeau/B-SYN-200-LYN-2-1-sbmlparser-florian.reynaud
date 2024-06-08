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
    #define TYPE_LEN 256

enum search_type {
    NONE = 0,
    COMPARTEMENT,
    SPECIES,
    REACTION
};

typedef struct tag_attribute_s {
    char type[TYPE_LEN];
    struct tag_attribute_s *next;
}tag_attribute_t;

typedef struct tag_s {
    char type[TYPE_LEN];
    tag_attribute_t *attributes;
    struct tag_s *next;
}tag_t;

typedef struct comp_s {
    char name[TYPE_LEN];
    char id[TYPE_LEN];
    struct comp_s *next;
}comp_t;

typedef struct specie_s {
    char comp_name[TYPE_LEN];
    comp_t *comp;
    char name[TYPE_LEN];
    char id[TYPE_LEN];
    struct specie_s *next;
}specie_t;

typedef struct s_ref_s {
    char specie_name[TYPE_LEN];
    specie_t *specie;
    int stochiometry;
    struct s_ref_s *next;
}s_ref_t;

typedef struct react_s {
    int reversible;
    char name[TYPE_LEN];
    char id[TYPE_LEN];
    s_ref_t *react;
    s_ref_t *prod;
    struct react_s *next;
}react_t;

typedef struct sbml_s {
    char **file_lines;
    int has_flag_i;
    int has_flag_e;
    int json;
    char id[TYPE_LEN];
    comp_t *comp;
    specie_t *species;
    react_t *react;
    tag_t *tags;
}sbml_t;

int get_args(sbml_t *parser, int ac, char **av);
void print_args(sbml_t *parser);
int do_parser(int ac, char **av);
char **get_lines_between(char **lines, char *sep1, char *sep2);

char **my_str_to_word_array_tags(char const *str);
void get_tags(sbml_t *parser);
void print_tags(sbml_t *parser);
void merge_sort_tags(tag_t **head_ref);
void merge_sort_attributes(tag_attribute_t **head_ref);
void free_tags(tag_t *tags);

char **get_all_lines(const char *filepath);

void parse_comp(sbml_t *parser);
void free_comp(comp_t *comp_head);
void print_comp(comp_t *comp_head);
comp_t *get_comp_by_id(comp_t *comp_head, char *id);
void merge_sort_comp(comp_t **head_ref);
comp_t *reverse_comp(comp_t *head);

void print_specie(specie_t *specie_head);
void free_specie(specie_t *specie_head);
void parse_specie(sbml_t *parser);
void merge_sort_species(specie_t **head_ref);
specie_t *reverse_species(specie_t *head);
specie_t *get_specie_by_id(specie_t *specie_head, char *id);

void print_ref(s_ref_t *ref_head);
void free_ref(s_ref_t *ref_head);
void parse_ref(react_t *react, char **base_lines, int i);
void merge_sort_refs(s_ref_t **head_ref);
s_ref_t *reverse_ref(s_ref_t *head);

void print_react(react_t *react_head);
void free_react(react_t *react_head);
void parse_react(sbml_t *parser);
react_t *get_react_by_id(react_t *react_head, char *id);
void merge_sort_react(react_t **head_ref);
react_t *reverse_react(react_t *head);

int get_info(sbml_t *parser);
void do_search(sbml_t *parser);

void print_species_all(sbml_t *parser);
void print_species_in_comp(sbml_t *parser, char *comp_id);
void print_react_specie(sbml_t *parser, char *specie_id);
void print_react_all(sbml_t *parser, char *react_id);

char **get_specie_id_by_comp(specie_t *specie_head, char *comp_id);
char **get_react_id_by_species_id(react_t *react_head, char **s_ids);
char **get_specie_id_by_react(specie_t *specie_head, react_t *react);
char **get_comp_id_by_species_ids(comp_t *comp_head, char **s_ids,
    sbml_t *parser);

void json_compartment_list(comp_t *comp_head, char *id, char **ids);
void json_species_list(specie_t *specie_head, char *id, char **ids);
void json_reactions_list(react_t *react_head, char *id, char **ids,
    char *comp_id);
void json_reactants_list(react_t *react);
void json_products_list(react_t *react);

void json_comp(sbml_t *parser, char *id_comp);
void json_specie(sbml_t *parser, char *id_specie);
void json_reaction(sbml_t *parser, char *reaction_id);

void print_word_array(char **array);
void free_word_array(char **array);
char *get_str_between_sep(const char *str, char sep1, char sep2);
int get_word_array_len(char **array);
char **my_str_to_word_array_synthesis(char const *str);

#endif /* !SBML_H_ */
