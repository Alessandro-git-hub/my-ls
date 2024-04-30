#include "file_utils.h"
#include <dirent.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int getStringLength(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        i++;
    }
    return i;
}

char *copyString(char *source) {
    int length = getStringLength(source);
    char *copy = (char *)malloc((length + 1) * sizeof(char));
    for (int i = 0; i < length; i++) {
        copy[i] = source[i];
    }
    copy[length] = '\0';
    return copy;
}

int checkIfDirectory(char *path) {
    struct stat pathStat;
    if (stat(path, &pathStat) != 0) {
        perror("Error accessing the path");
        return -1; // Or handle the error as appropriate
    }
    return S_ISDIR(pathStat.st_mode);
}

FileNode *initializeFileNode(char *filename) {
    FileNode *fileNode = malloc(sizeof(FileNode));
    if (fileNode) {
        fileNode->fileName = copyString(filename);
        struct stat fileStat;
        lstat(filename, &fileStat);
        fileNode->secModified = fileStat.st_mtim.tv_sec;
        fileNode->nsecModified = fileStat.st_mtim.tv_nsec;
        fileNode->next = NULL;
    }
    return fileNode;
}

FileNode *traverseDirectory(char *path, int includeHidden) {
    DIR *directory = opendir(path);
    if (directory == NULL) {
        printf("No such file or directory\n");
        return NULL;
    }
    struct dirent *entry;
    FileNode *head = NULL, *current;
    while ((entry = readdir(directory))) {
        if (includeHidden || entry->d_name[0] != '.') {
            current = initializeFileNode(entry->d_name);
            current->next = head;
            head = current;
        }
    }
    closedir(directory);
    return head;
}

FileNode *createFileList(char **files, int fileCount) {
    FileNode *listHead = NULL;
    for (int i = 0; i < fileCount; i++) {
        FileNode *newNode = initializeFileNode(files[i]);
        newNode->next = listHead;
        listHead = newNode;
    }
    return listHead;
}

void sortArray(char **array, int n) {
    int i, j;
    char *temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (strcmp(array[j], array[j + 1]) > 0) {
                temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}