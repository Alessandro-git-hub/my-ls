#ifndef DIRECTORY_INPUT_HANDLING_H
#define DIRECTORY_INPUT_HANDLING_H

#include <sys/types.h>
#include "directory_node_ops.h"  // Ensures node structure is accessible

typedef struct directory_input {
    int hidden_flag;                 // Flag for showing all files including hidden
    int time_sort_flag;              // Flag for sorting by modification time
    node *dir_list_head;             // Linked list of directories
    int count_dirs;                  // Count of directories
    node *file_list_head;            // Linked list of files
    int count_files;                 // Count of files
} directory_input;

// Function declarations
directory_input init_directory_input(void);
int process_flag(char *arg, directory_input *input);
int process_all_flags(directory_input *input, int arg_count, char **arg_values);
int add_entry_to_list(node **list_head, char *entry_name, int *item_count);
int handle_non_flag_args(directory_input *input, int arg_count, char **arg_values);
int check_if_directory(char *path);

#endif // DIRECTORY_INPUT_HANDLING_H
