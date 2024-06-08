/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** sort_refs
*/

#include "../../../include/sbml.h"

static void split_list_refs(s_ref_t *source,
    s_ref_t **front, s_ref_t **back)
{
    s_ref_t *fast;
    s_ref_t *slow;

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

static s_ref_t *refs_sorted_merge(s_ref_t *a,
    s_ref_t *b)
{
    s_ref_t *result = NULL;

    if (a == NULL)
        return b;
    if (b == NULL)
        return a;
    if (strcmp(a->specie_name, b->specie_name) <= 0) {
        result = a;
        result->next = refs_sorted_merge(a->next, b);
    } else {
        result = b;
        result->next = refs_sorted_merge(a, b->next);
    }
    return result;
}

void merge_sort_refs(s_ref_t **head_ref)
{
    s_ref_t *head = *head_ref;
    s_ref_t *a;
    s_ref_t *b;

    if (head == NULL || head->next == NULL)
        return;
    split_list_refs(head, &a, &b);
    merge_sort_refs(&a);
    merge_sort_refs(&b);
    *head_ref = refs_sorted_merge(a, b);
}

s_ref_t *reverse_ref(s_ref_t *head)
{
    s_ref_t *prev = NULL;
    s_ref_t *current = head;
    s_ref_t *next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    head = prev;
    return head;
}
