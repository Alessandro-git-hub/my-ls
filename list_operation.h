#ifndef LIST_OPERATION_H
#define LIST_OPERATION_H

#include "file_utils.h"

void printFileList(FileNode *head);
FileNode *sortFilesByName(FileNode *head);
FileNode *sortFilesByTime(FileNode *head);
void freeFileList(FileNode *head);

#endif
