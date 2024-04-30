#include "file_utils.h"
#include "list_operation.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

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