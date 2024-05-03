#include "directory_input_handling.h"
#include <stdio.h>
#include <sys/stat.h>

directory_input init_directory_input() {
    return (directory_input){.hidden_flag = 0,
                             .time_sort_flag = 0,
                             .dir_list_head = NULL,
                             .count_dirs = 0,
                             .file_list_head = NULL,
                             .count_files = 0};
}

int process_flag(char *arg, directory_input *input) {
    for (int i = 1; arg[i] != '\0'; i++) {
        if (arg[i] != 'a' && arg[i] != 't') {
            return i;
        } else if (arg[i] == 'a') {
            input->hidden_flag = 1;
        } else if (arg[i] == 't') {
            input->time_sort_flag = 1;
        }
    }

    return 0;
}

int process_all_flags(directory_input *input, int arg_count, char **arg_values) {
    for (int i = 1; i < arg_count; i++) {
        if (arg_values[i][0] == '-') {
            int result = process_flag(arg_values[i], input);

            if (result != 0) {
                return result;
            }
        }
    }

    return 0;
}

int add_entry_to_list(node **list_head, char *entry_name, int *item_count) {
    node *new_node = initialize_node(entry_name, entry_name);

    if (new_node == NULL) {
        printf("Error: Failed to allocate memory.\n");
        return -1;
    }

    new_node->next = *list_head;
    *list_head = new_node;

    (*item_count)++;

    return 0;
}

int handle_non_flag_args(directory_input *input, int arg_count, char **arg_values) {
    for (int i = 1; i < arg_count; i++) {
        if (arg_values[i][0] != '-') {
            if (check_if_directory(arg_values[i]) != 0) {
                int result = add_entry_to_list(&(input->dir_list_head), arg_values[i],
                                               &(input->count_dirs));

                if (result == -1) {
                    printf("Error: Failed to add item to directories list\n");
                    return -1;
                }
            } else {
                int result = add_entry_to_list(&(input->file_list_head), arg_values[i],
                                               &(input->count_files));

                if (result == -1) {
                    printf("Error: Failed to add item to files list\n");
                    return -1;
                }
            }
        }
    }

    return 0;
}

int check_if_directory(char *path) {
    struct stat path_stat;

    if (stat(path, &path_stat) != 0) {
        return -1;
    }

    return S_ISDIR(path_stat.st_mode);
}
