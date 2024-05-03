#include "directory_node_ops.h"
#include "text_manipulation.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

void display_entries(node *elements_of_directory) {
    node *current = elements_of_directory;

    while (current != NULL) {
        printf("%s\n", current->entry_name);
        current = current->next;
    }
}

int compare_by_time(node *first, node *second) {
    if (first->sec_time != second->sec_time) {
        return first->sec_time - second->sec_time;
    } else {
        return (first->nsec_time - second->nsec_time);
    }
}

int compare_lexicographically(char *first, char *second) {
    for (int i = 0; first[i] || second[i]; i++) {
        if (first[i] != second[i]) {
            return (first[i] - second[i]);
        }
    }

    return 0;
}

int compare_entries(node *current, node *next, sort_criteria criteria, int direction_multiplier) {
    int comparison_result = 0;

    if (criteria == FILENAME_SORT) {
        comparison_result =
            compare_lexicographically(current->entry_name, next->entry_name);
    } else if (criteria == TIME_SORT) {
        comparison_result = compare_by_time(current, next);

        if (comparison_result == 0) {
            comparison_result =
                compare_lexicographically(current->entry_name, next->entry_name) *
                direction_multiplier;
        }
    }

    return comparison_result;
}

node *organize_entries(node *elements_of_directory, sort_criteria criteria) {
    node *dummy_node = malloc(sizeof(node));

    dummy_node->next = elements_of_directory;

    node *previous = dummy_node;
    node *current = previous->next;

    int direction_multiplier = (criteria == TIME_SORT) ? -1 : 1;

    while (current != NULL && current->next != NULL) {
        node *next = current->next;

        int comparison_result = compare_entries(current, next, criteria,
                                                direction_multiplier);

        if (comparison_result * direction_multiplier > 0) {
            previous->next = next;
            current->next = next->next;
            next->next = current;

            previous = dummy_node;
            current = dummy_node->next;
        } else {
            previous = current;
            current = current->next;
        }
    }

    node *sortedList = dummy_node->next;

    free(dummy_node);

    return sortedList;
}

node *initialize_node(char *directory_name, char *file_name) {
    node *files_in_directory = malloc(sizeof(node));

    if (files_in_directory) {
        files_in_directory->entry_name = malloc(calculate_length(file_name) + 1); 
        duplicate_text(files_in_directory->entry_name, file_name);

        struct stat file_stat;
        lstat(directory_name, &file_stat);

        files_in_directory->sec_time = file_stat.st_mtim.tv_sec;
        files_in_directory->nsec_time = file_stat.st_mtim.tv_nsec;
        files_in_directory->next = NULL;
    }

    return files_in_directory;
}

node *explore_directory(char *path, int show_hidden_files) {
    DIR *folder = opendir(path);

    if (folder == NULL) {
        printf("Error: Failed to find file or directory with name \"%s\".\n", path);
        return NULL;
    }

    struct dirent *entry;
    node *files_in_directory = NULL, *current;

    while ((entry = readdir(folder))) {
        if (show_hidden_files || entry->d_name[0] != '.') {
            char *file_path = form_path(path, entry->d_name);

            if (file_path == NULL) {
                break;
            }

            current = initialize_node(file_path, entry->d_name);

            if (current != NULL) {
                current->next = files_in_directory;
                files_in_directory = current;
            } else {
                printf("Error: Failed to add element %s to list.\n", file_path);
            }

            free(file_path);
        }
    }

    closedir(folder);
    return files_in_directory;
}

void display_sorted_directory(char *dir_name, int hidden, sort_criteria criteria) {
    node *files_in_directory = explore_directory(dir_name, hidden);

    node *sorted_list = organize_entries(files_in_directory, criteria);

    display_entries(sorted_list);
    release_node_list(sorted_list);
}

void release_node_list(node *head) {
    node *current = head;

    while (current != NULL) {
        node *temp = current;
        current = current->next;

        free(temp->entry_name);
        free(temp);
    }
}
