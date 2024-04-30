// #include "file_utils.h"
// #include "list_operation.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct FileNode {
    char *fileName;
    long secModified;
    long nsecModified;
    struct FileNode *next;
} FileNode;

int getStringLength(char *str);
char *copyString(char *source);
int checkIfDirectory(char *path);
FileNode *initializeFileNode(char *filename);
FileNode *traverseDirectory(char *path, int includeHidden);
void sortArray(char **array, int n);
FileNode *createFileList(char **files, int fileCount);
void printFileList(FileNode *head);
FileNode *sortFilesByName(FileNode *head);
FileNode *sortFilesByTime(FileNode *head);
void freeFileList(FileNode *head);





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
        return -1;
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

int main(int argc, char *argv[]) {
    int showAllFiles = 0;
    int sortByModificationTime = 0;
    char **directories = malloc(argc * sizeof(char *));
    char **files = malloc(argc * sizeof(char *));
    int directoryCount = 0;
    int fileCount = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-a") == 0) {
            showAllFiles = 1;
        } else if (strcmp(argv[i], "-t") == 0) {
            sortByModificationTime = 1;
        } else if (strcmp(argv[i], "-ta") == 0 || strcmp(argv[i], "-at") == 0) {
            showAllFiles = 1;
            sortByModificationTime = 1;
        } else if (checkIfDirectory(argv[i]) != 0) {
            directories[directoryCount++] = copyString(argv[i]);
        } else {
            files[fileCount++] = copyString(argv[i]);
        }
    }

    sortArray(files, fileCount);
    if (fileCount > 0) {
        for (int i = 0; i < fileCount; i++) {
            printf("%s\n", files[i]);
            free(files[i]);
        }  
    }
    free(files);

    // Handle directories
    sortArray(directories, directoryCount);
    if (directoryCount == 0 && fileCount == 0) {
        directories[directoryCount++] = copyString(".");  
    }

    for (int i = 0; i < directoryCount; i++) {
        if (directoryCount > 1 || fileCount > 0) {
            printf("%s:\n", directories[i]);
        }
        FileNode *dirList = traverseDirectory(directories[i], showAllFiles);
        FileNode *sortedList = sortByModificationTime ? sortFilesByTime(dirList) : sortFilesByName(dirList);
        printFileList(sortedList);
        if (i + 1 < directoryCount) {
        printf("\n");
      }
        freeFileList(sortedList);
        free(directories[i]); 
    }
    free(directories);
    return 0;
}