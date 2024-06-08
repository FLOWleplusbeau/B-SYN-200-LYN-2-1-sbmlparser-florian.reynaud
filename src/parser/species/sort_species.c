/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** sort_species
*/

#include "../../../include/sbml.h"

static void split_list_species(specie_t *source,
    specie_t **front, specie_t **back)
{
    specie_t *fast;
    specie_t *slow;

    if (source == NULL || source->next == NULL) {
        *front = source;
        *back = NULL;
        return;
    }
    slow = source;
    fast = source->next;
    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

static specie_t *species_sorted_merge(specie_t *a,
    specie_t *b)
{
    specie_t *result = NULL;

    if (a == NULL)
        return b;
    if (b == NULL)
        return a;
    if (strcmp(a->name, b->name) <= 0) {
        result = a;
        result->next = species_sorted_merge(a->next, b);
    } else {
        result = b;
        result->next = species_sorted_merge(a, b->next);
    }
    return result;
}

void merge_sort_species(specie_t **head_ref)
{
    specie_t *head = *head_ref;
    specie_t *a;
    specie_t *b;

    if (head == NULL || head->next == NULL)
        return;
    split_list_species(head, &a, &b);
    merge_sort_species(&a);
    merge_sort_species(&b);
    *head_ref = species_sorted_merge(a, b);
}

specie_t *reverse_species(specie_t *head)
{
    specie_t *prev = NULL;
    specie_t *current = head;
    specie_t *next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    head = prev;
    return head;
}
