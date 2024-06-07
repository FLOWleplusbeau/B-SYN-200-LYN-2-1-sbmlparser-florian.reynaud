/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** json_refs
*/

#include "../../include/sbml.h"

static void single_json_ref(s_ref_t *ref)
{
    printf("\t{\n");
    printf("\t\t\"species\": \"%s\",\n", ref->specie_name);
    printf("\t\t\"stoichiometry\": \"%i\"\n", ref->stochiometry);
    printf("\t}");
    if (ref->next)
        printf(",");
    printf("\n");
}

void json_reactants_list(react_t *react)
{
    s_ref_t *ref = react->react;

    printf("\"listOfReactants\": [\n");
    while (ref) {
        single_json_ref(ref);
        ref = ref->next;
    }
    printf("]");
}

void json_products_list(react_t *react)
{
    s_ref_t *ref = react->prod;

    printf("\"listOfProducts\": [\n");
    while (ref) {
        single_json_ref(ref);
        ref = ref->next;
    }
    printf("]");
}
