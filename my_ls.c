#include "directory_input_handling.h"
#include "directory_node_ops.h"
#include <stdio.h>

int main(int argc, char *argv[]) {
    directory_input input_data = init_directory_input();

    int flag_result = process_all_flags(&input_data, argc, argv);
    int args_result = handle_non_flag_args(&input_data, argc, argv);

    if (args_result != 0) {
        printf("Error: Failed to add element to list.\n");
        return 1;
    }

    if (flag_result != 0) {
        printf("Alert: Unrecognized flag provided. Valid flags include: '-a', '-t', '-at', and '-ta'.\n\n");
        return 1;
    }

    sort_criteria criteria = (input_data.time_sort_flag) ? TIME_SORT : FILENAME_SORT;

    input_data.dir_list_head = organize_entries(input_data.dir_list_head, criteria);
    input_data.file_list_head = organize_entries(input_data.file_list_head, criteria);

    if (input_data.file_list_head != NULL) {
        display_entries(input_data.file_list_head);
        printf("\n");
    }

    release_node_list(input_data.file_list_head);

    if (input_data.dir_list_head == NULL && input_data.file_list_head == NULL) {
        display_sorted_directory(".", input_data.hidden_flag, criteria);
    } else {
        node *current = input_data.dir_list_head;

        while (current != NULL) {
            if (input_data.dir_list_head != current) {
                printf("\n");
            }

            if (input_data.count_dirs > 1 || input_data.count_files > 0) {
                printf("%s:\n", current->entry_name);
            }

            display_sorted_directory(current->entry_name, input_data.hidden_flag, criteria);

            current = current->next;
        }
    }

    release_node_list(input_data.dir_list_head);

    return 0;
}
