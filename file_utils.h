#ifndef FILE_UTILS_H
#define FILE_UTILS_H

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

#endif