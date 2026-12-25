#include <stdio.h>
#include "types.h"
#include "stack_string.h"

#define WORD_SIZE            (6)
#define INFO_BUFFER_SIZE     (32)
#define BUFFER_SIZE          (256)
#define FILE_NAME            "complete_word_list"
#define FILE_NAME_TXT        FILE_NAME".txt"
#define FILTER_FILE_NAME     FILE_NAME"_filter"
#define FILTER_FILE_NAME_TXT FILTER_FILE_NAME".txt"
#define FILTER_FILE_INFO     FILTER_FILE_NAME"_info"
#define FILTER_FILE_INFO_TXT FILTER_FILE_INFO".txt"

typedef struct {
    unsigned word_count;
} FilterInfoParams;

bool does_string_have_dupes(char word[BUFFER_SIZE]);
bool does_contain_newline(char word[BUFFER_SIZE]);
void write_info_to_filter_info_file(FilterInfoParams* filter_info);

int main() {
    FILE* file = fopen(FILE_NAME_TXT, "r");
    if (file == NULL) {
        printf("Cannot find: %s\n", FILE_NAME_TXT);
        return 1;
    }

    if (BUFFER_SIZE <= WORD_SIZE) {
        printf("BUFFER: %d < WORD: %d\n", BUFFER_SIZE, WORD_SIZE);
        return 2;
    }

    FILE* filter_file = fopen(FILTER_FILE_NAME_TXT, "w");
    FilterInfoParams filter_info = {
        .word_count = 0
    };

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (!does_contain_newline(buffer)) {
            continue;
        }

        if (does_string_have_dupes(buffer)) {
            continue;
        }

        filter_info.word_count++;
        fputs(buffer, filter_file);
    }

    write_info_to_filter_info_file(&filter_info);

    fclose(file);
    fclose(filter_file);
    return 0;
}

bool does_string_have_dupes(char word[BUFFER_SIZE]) {
    unsigned letter_index;
    unsigned check_index;
    for (letter_index = 0; letter_index <= WORD_SIZE; letter_index++) {
        for (check_index = letter_index + 1; check_index <= WORD_SIZE; check_index++) {
            if (word[letter_index] == word[check_index]) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

bool does_contain_newline(char word[BUFFER_SIZE]) {
    unsigned index;
    bool found_newline;

    found_newline = FALSE;
    for (index = 0; index < BUFFER_SIZE; index++) {
        if (word[index] == '\n' && index == WORD_SIZE) {
            found_newline = TRUE;
            break;
        }
    }

    return found_newline;
}

void write_info_to_filter_info_file(FilterInfoParams* filter_info) {
    FILE* filter_info_file = fopen(FILTER_FILE_INFO_TXT, "w");

    StackString word_count;
    init_stack_string(&word_count);
    push_stack_string(&word_count, "word_count: ");
    push_stack_uint(&word_count, filter_info->word_count);

    fputs(word_count.str, filter_info_file);

    fclose(filter_info_file);
}
