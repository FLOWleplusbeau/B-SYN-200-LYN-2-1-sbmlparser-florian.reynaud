/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** sort_reaction
*/

#include "../../../include/sbml.h"

static void split_list_react(react_t *source,
    react_t **front, react_t **back)
{
    react_t *fast;
    react_t *slow;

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

static react_t *react_sorted_merge(react_t *a,
    react_t *b)
{
    react_t *result = NULL;

    if (a == NULL)
        return b;
    if (b == NULL)
        return a;
    if (strcmp(a->id, b->id) <= 0) {
        result = a;
        result->next = react_sorted_merge(a->next, b);
    } else {
        result = b;
        result->next = react_sorted_merge(a, b->next);
    }
    return result;
}

void merge_sort_react(react_t **head_ref)
{
    react_t *head = *head_ref;
    react_t *a;
    react_t *b;

    if (head == NULL || head->next == NULL)
        return;
    split_list_react(head, &a, &b);
    merge_sort_react(&a);
    merge_sort_react(&b);
    *head_ref = react_sorted_merge(a, b);
}

react_t *reverse_react(react_t *head)
{
    react_t *prev = NULL;
    react_t *current = head;
    react_t *next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    head = prev;
    return head;
}
