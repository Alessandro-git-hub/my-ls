#include "list_operation.h"
#include <stdio.h>
#include <stdlib.h>

void printFileList(FileNode *head) {
    FileNode *current = head;
    while (current != NULL) {
        printf("%s\n", current->fileName);
        current = current->next;
    }
}

int compareTimes(FileNode *first, FileNode *second) {
    if (first->secModified != second->secModified) {
        return first->secModified - second->secModified;
    } else {
        return first->nsecModified - second->nsecModified;
    }
}

int compareLexicographically(char *first, char *second) {
    for (int i = 0; first[i] || second[i]; i++) {
        if (first[i] != second[i]) {
            return (first[i] - second[i]);
        }
    }
    return 0;
}

FileNode *sortFilesByName(FileNode *head) {
    FileNode *dummyNode = malloc(sizeof(FileNode));
    dummyNode->next = head;
    FileNode *previous = dummyNode;
    FileNode *current = previous->next;
    while (current != NULL && current->next != NULL) {
        FileNode *next = current->next;
        if (compareLexicographically(current->fileName, next->fileName) > 0) {
            previous->next = next;
            current->next = next->next;
            next->next = current;
            previous = dummyNode;
            current = dummyNode->next;
        } else {
            previous = current;
            current = current->next;
        }
    }
    FileNode *sortedList = dummyNode->next;
    free(dummyNode);
    return sortedList;
}

FileNode *sortFilesByTime(FileNode *head) {
    FileNode *dummyNode = malloc(sizeof(FileNode));
    dummyNode->next = head;
    FileNode *previous = dummyNode;
    FileNode *current = previous->next;
    while (current != NULL && current->next != NULL) {
        FileNode *next = current->next;
        if (compareTimes(current, next) < 0) {
            previous->next = next;
            current->next = next->next;
            next->next = current;
            previous = dummyNode;
            current = dummyNode->next;
        } else {
            previous = current;
            current = current->next;
        }
    }
    FileNode *sortedList = dummyNode->next;
    free(dummyNode);
    return sortedList;
}

void freeFileList(FileNode *head) {
    FileNode *current = head;
    while (current != NULL) {
        FileNode *temp = current;
        current = current->next;
        free(temp->fileName);
        free(temp);
    }
}
