#include "pq.h"

#include "node.h"

#include <stdio.h>
#include <stdlib.h>

typedef struct ListElement ListElement;

struct ListElement {
    Node *tree;
    ListElement *next;
};

struct PriorityQueue {
    ListElement *list;
};

PriorityQueue *pq_create(void) {
    PriorityQueue *pq = malloc(sizeof(PriorityQueue));

    pq->list = NULL;

    return pq;
}

void pq_free(PriorityQueue **q) {
    while (!pq_is_empty(*q)) {
        ListElement *list = (*q)->list;
        (*q)->list = list->next;

        if (list->tree != NULL) {
            node_free(&(list->tree));
            list->tree = NULL;
        }

        free(list);
    }

    free(*q);
    *q = NULL;
}

bool pq_is_empty(PriorityQueue *q) {
    return q->list == NULL;
}

bool pq_size_is_1(PriorityQueue *q) {
    if (pq_is_empty(q)) {

        return false;
    } else {
        return q->list->next == NULL;
    }
}

bool pq_less_than(Node *n1, Node *n2) {
    if (n1->weight < n2->weight) {

        return true;
    }
    if (n1->weight > n2->weight) {

        return false;
    } else {
        return n1->symbol < n2->symbol;
    }
}

void pq_print(PriorityQueue *q) {
    assert(q != NULL);
    ListElement *e = q->list;
    int position = 1;
    while (e != NULL) {
        if (position++ == 1) {
            printf("=============================================\n");
        } else {
            printf("---------------------------------------------\n");
        }
        node_print_tree(e->tree);
        e = e->next;
    }
    printf("=============================================\n");
}

void enqueue(PriorityQueue *q, Node *tree) {
    ListElement *new_list = malloc(sizeof(ListElement));
    new_list->next = NULL;
    new_list->tree = tree;

    if (pq_is_empty(q)) {
        q->list = new_list;
    } else {
        ListElement *start_list = q->list;
        if (pq_less_than(new_list->tree, start_list->tree)) {
            q->list = new_list;
            new_list->next = start_list;
        } else {
            ListElement *next_list = start_list->next;

            while (next_list != NULL && pq_less_than(next_list->tree, new_list->tree)) {
                start_list = next_list;
                next_list = next_list->next;
            }

            start_list->next = new_list;
            new_list->next = next_list;
        }
    }
}

Node *dequeue(PriorityQueue *q) {
    if (pq_is_empty(q)) {
        fprintf(stderr, "Attempting to dequeue an empty queue\n");
        exit(1);
        return NULL;
    }
    ListElement *list = q->list;
    q->list = list->next;
    Node *tree = list->tree;
    free(list);

    return tree;
}
