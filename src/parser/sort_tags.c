/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** sort_tags
*/

#include "../../include/sbml.h"

static void split_list_tag(tag_t *source, tag_t **front, tag_t **back)
{
    tag_t *fast;
    tag_t *slow;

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

static void split_list_attributes(tag_attribute_t *source,
    tag_attribute_t **front, tag_attribute_t **back)
{
    tag_attribute_t *fast;
    tag_attribute_t *slow;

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

static tag_t *tag_sorted_merge(tag_t *a, tag_t *b)
{
    tag_t *result = NULL;

    if (a == NULL)
        return b;
    if (b == NULL)
        return a;
    if (strcmp(a->type, b->type) <= 0) {
        result = a;
        result->next = tag_sorted_merge(a->next, b);
    } else {
        result = b;
        result->next = tag_sorted_merge(a, b->next);
    }
    return result;
}

static tag_attribute_t *attributes_sorted_merge(tag_attribute_t *a,
    tag_attribute_t *b)
{
    tag_attribute_t *result = NULL;

    if (a == NULL)
        return b;
    if (b == NULL)
        return a;
    if (strcmp(a->type, b->type) <= 0) {
        result = a;
        result->next = attributes_sorted_merge(a->next, b);
    } else {
        result = b;
        result->next = attributes_sorted_merge(a, b->next);
    }
    return result;
}

void merge_sort_tags(tag_t **head_ref)
{
    tag_t *head = *head_ref;
    tag_t *a;
    tag_t *b;

    if (head == NULL || head->next == NULL)
        return;
    split_list_tag(head, &a, &b);
    merge_sort_tags(&a);
    merge_sort_tags(&b);
    *head_ref = tag_sorted_merge(a, b);
}

void merge_sort_attributes(tag_attribute_t **head_ref)
{
    tag_attribute_t *head = *head_ref;
    tag_attribute_t *a;
    tag_attribute_t *b;

    if (head == NULL || head->next == NULL)
        return;
    split_list_attributes(head, &a, &b);
    merge_sort_attributes(&a);
    merge_sort_attributes(&b);
    *head_ref = attributes_sorted_merge(a, b);
}
