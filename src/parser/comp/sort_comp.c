/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** sort_comp
*/

#include "../../../include/sbml.h"

static void split_list_comp(comp_t *source,
    comp_t **front, comp_t **back)
{
    comp_t *fast;
    comp_t *slow;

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

static comp_t *comp_sorted_merge(comp_t *a,
    comp_t *b)
{
    comp_t *result = NULL;

    if (a == NULL)
        return b;
    if (b == NULL)
        return a;
    if (strcmp(a->id, b->id) <= 0) {
        result = a;
        result->next = comp_sorted_merge(a->next, b);
    } else {
        result = b;
        result->next = comp_sorted_merge(a, b->next);
    }
    return result;
}

void merge_sort_comp(comp_t **head_ref)
{
    comp_t *head = *head_ref;
    comp_t *a;
    comp_t *b;

    if (head == NULL || head->next == NULL)
        return;
    split_list_comp(head, &a, &b);
    merge_sort_comp(&a);
    merge_sort_comp(&b);
    *head_ref = comp_sorted_merge(a, b);
}

comp_t *reverse_comp(comp_t *head)
{
    comp_t *prev = NULL;
    comp_t *current = head;
    comp_t *next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    head = prev;
    return head;
}
