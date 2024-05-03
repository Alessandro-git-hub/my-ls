#ifndef DIRECTORY_NODE_OPS_H
#define DIRECTORY_NODE_OPS_H

#include <sys/types.h>

typedef struct node {
    char *entry_name;        // Name of the file or directory
    long sec_time;           // Time in seconds from `stat` struct
    long nsec_time;          // Additional nanoseconds from `stat` struct
    struct node *next;       // Pointer to the next node in the list
} node;

typedef enum {
    FILENAME_SORT,
    TIME_SORT
} sort_criteria;

node *initialize_node(char *dir_name, char *name);
node *explore_directory(char *path, int include_hidden);
void release_node_list(node *head);
void display_entries(node *directory_entries);
node *organize_entries(node *directory_entries, sort_criteria criteria);
int compare_entries(node *current, node *next, sort_criteria criteria, int sort_direction);
void display_sorted_directory(char *dir_name, int hidden, sort_criteria criteria);

#endif // DIRECTORY_NODE_OPS_H
