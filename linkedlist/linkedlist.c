//
// Created by peter on 9/20/26.
//

#include "linkedlist.h"

#include <stdint.h>
#include <stdlib.h>


void ll_push(node_t ** head, double value) {
    node_t* newnode ;
    newnode = (node_t*) malloc(sizeof(node_t));

    newnode->data = value;
    if (*head == NULL) {
        newnode->next = NULL;
        *head = newnode;
    }else {
        newnode->next = *head;
        *head = newnode;
    }

}
int8_t ll_pop(node_t ** head, double* value) {
    if (*head == NULL || head == NULL || value == NULL) {
        return -1;
    }
    node_t* temp = (*head)->next;
    *value = (*head)->data;
    free(*head);
    *head = temp;
    return 0;
}

void ll_add(node_t ** head, double value, uint64_t position) {
    if (head == NULL || position < 0) {
        return;
    }

    if (position == 0) {
        ll_push(head, value);
        return;
    }

    if (*head == NULL) {
        return;
    }

    node_t* temp = *head;
    for (int i = 0; i < position - 1; i++) {
        if (temp->next == NULL) {
            return;
        }
        temp = temp->next;
    }

    node_t* newnode = (node_t*) malloc(sizeof(node_t));
    if (newnode == NULL) {
        return;
    }

    newnode->data = value;
    newnode->next = temp->next;
    temp->next = newnode;
}

int8_t ll_rm(node_t ** head, uint64_t position) {
    if (head == NULL || *head == NULL || position < 0) {
        return -1;
    }

    if (position == 0) {
        double value = 0.0;
        return ll_pop(head, &value);
    }

    node_t* temp = *head;
    for (int i = 0; i < position - 1; i++) {
        if (temp->next == NULL) {
            return -1;
        }
        temp = temp->next;
    }

    if (temp->next == NULL) {
        return -1;
    }

    node_t* to_delete = temp->next;
    temp->next = to_delete->next;
    free(to_delete);
    return 0;
}



int8_t ll_clear(node_t **head) {

    if (head == NULL) {
        return -1;
    }

    node_t* current = *head;
    node_t* next_node;

    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }

    *head = NULL;
    return 0;
}

int8_t ll_to_array(node_t * head, double array[]) {
    if (head == NULL) {
        return -1;
    }else {
        node_t* temp = head;
        for (int i = 0; i < ll_getLength(head); i++) {
            array[i] = temp->data;
            temp = temp->next;
        }
    }
    return 0;
}



uint32_t ll_getLength(node_t * head) {
    uint32_t i = 1;
    node_t* temp = head;
    while (temp->next != NULL) {
        i++;
        temp = temp->next;
    }
    return i;
}

void ll_push_back(node_t **head, double value) {
    node_t *newnode = (node_t *)malloc(sizeof(node_t));
    if (newnode == NULL) {
        return;
    }
    newnode->data = value;
    newnode->next = NULL;

    if (*head == NULL) {
        *head = newnode;

    }else {
        node_t *temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newnode;
    }
}

int8_t ll_pop_back(node_t **head, double *value) {
    if (head == NULL || *head == NULL || value == NULL) {
        return -1;
    }


    if ((*head)->next == NULL) {
        *value = (*head)->data;
        free(*head);
        *head = NULL;
        return 0;
    }

    node_t *temp = *head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }

    *value = temp->next->data;
    free(temp->next);
    temp->next = NULL;
    return 0;
}

int32_t ll_find(node_t *head, double value) {
    node_t *temp = head;
    int32_t index = 0;

    while (temp != NULL) {
        if (temp->data == value) {
            return index;
        }
        temp = temp->next;
        index++;
    }

    return -1;
}
