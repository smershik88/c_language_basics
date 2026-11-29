#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Разобрать на слова
В файле input.txt дано предложение требуется разобрать его на отдельные слова. Напечатать каждое
слово на отдельной строке в файл output.txt.

Input format
Одна строка из английских букв и пробелов не более 1000 символов.
Output format
Каждое слово на отдельной строке
Examples
Input in input.txt
Mama mila ramu
Output in output.txt
Mama
mila
ramu
*/

#define MAX_INPUT_STRING_LENGTH  1000U
#define INPUT_STRING_BUFFER_SIZE (MAX_INPUT_STRING_LENGTH + 2U)
#define MAX_COUNT_WORDS          ((MAX_INPUT_STRING_LENGTH + 1U) / 2U)

#define OPN_ERR_MSG  "File opening failed"
#define CLS_ERR_MSG  "File closing failed"
#define R_ERR_MSG    "File reading failed"
#define W_ERR_MSG    "File writing failed"
#define PROC_ERR_MSG "Processing error"
// #define INV_DATA_ERR_MSG "Invalid data"
// #define MEM_ALLOC_ERR_MSG "Memory allocating failed"

bool open_file(FILE **fp, const char *mode, const char *fname);
bool close_file(FILE **fp);
bool read_line_from_file(FILE *fp, char *string_buffer, size_t string_buffer_size,
                         size_t max_string_length);
bool write_strings_array_to_file(FILE *fp, char *const *strings_array, size_t strings_array_size,
                                 const char *join_by);
bool get_words_array(char *string, const char *delimiter, char **words_view_array,
                     size_t words_array_size, size_t *words_count);

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    const char *input_fname  = "input.txt";
    const char *input_mode   = "r";
    const char *output_fname = "output.txt";
    const char *output_mode  = "w";

    int result = EXIT_FAILURE;

    FILE *input_fp  = NULL;
    FILE *output_fp = NULL;

    char   input_string_buffer[INPUT_STRING_BUFFER_SIZE] = {0};
    char  *words_view[MAX_COUNT_WORDS]                   = {NULL};
    size_t words_count                                   = 0;

    if (!open_file(&input_fp, input_mode, input_fname))
    {
        perror(OPN_ERR_MSG);
        goto cleanup;
    }

    if (!read_line_from_file(input_fp, input_string_buffer, sizeof(input_string_buffer),
                             MAX_INPUT_STRING_LENGTH))
    {
        (void)fputs(R_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    if (!get_words_array(input_string_buffer, " ", words_view,
                         sizeof words_view / sizeof *words_view, &words_count))
    {
        (void)fputs(PROC_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    if (!open_file(&output_fp, output_mode, output_fname))
    {
        perror(OPN_ERR_MSG);
        goto cleanup;
    }

    if (!write_strings_array_to_file(output_fp, words_view, words_count, "\n"))
    {
        perror(W_ERR_MSG);
        goto cleanup;
    }

    result = EXIT_SUCCESS;

cleanup:
    if (!close_file(&output_fp))
    {
        perror(CLS_ERR_MSG);
        result = EXIT_FAILURE;
    }

    if (!close_file(&input_fp))
    {
        perror(CLS_ERR_MSG);
        result = EXIT_FAILURE;
    }

    return result;
}

bool open_file(FILE **fp, const char *mode, const char *fname)
{
    if (fp == NULL || *fp != NULL || fname == NULL || mode == NULL)
    {
        return false;
    }

    *fp = fopen(fname, mode);

    return *fp != NULL;
}

bool close_file(FILE **fp)
{
    if (fp == NULL)
    {
        return false;
    }

    if (*fp == NULL)
    {
        return true;
    }

    int close_result = fclose(*fp);

    *fp = NULL;

    return close_result != EOF;
}

bool read_line_from_file(FILE *fp, char *string_buffer, size_t string_buffer_size,
                         size_t max_string_length)
{
    if (fp == NULL || string_buffer == NULL || string_buffer_size < 2 ||
        string_buffer_size > (size_t)INT_MAX || max_string_length > string_buffer_size - 2)
    {
        return false;
    }

    if (fgets(string_buffer, (int)string_buffer_size, fp) == NULL)
    {
        return false;
    }

    char *end_line = strpbrk(string_buffer, "\r\n");

    size_t input_string_length;

    if (end_line != NULL)
    {
        *end_line           = '\0';
        input_string_length = (size_t)(end_line - string_buffer);
    }
    else
    {
        input_string_length = strlen(string_buffer);
    }

    if (ferror(fp) || input_string_length > max_string_length)
    {
        return false;
    }

    return true;
}

bool write_strings_array_to_file(FILE *fp, char *const *strings_array, size_t strings_array_size,
                                 const char *join_by)
{
    if (fp == NULL || (strings_array_size > 0 && strings_array == NULL))
    {
        return false;
    }

    if (join_by == NULL)
    {
        join_by = "";
    }

    for (size_t i = 0; i < strings_array_size; ++i)
    {
        if (strings_array[i] == NULL)
        {
            return false;
        }

        if (i > 0 && fputs(join_by, fp) == EOF)
        {
            return false;
        }

        if (fputs(strings_array[i], fp) == EOF)
        {
            return false;
        }
    }

    return true;
}

bool get_words_array(char *string, const char *delimiter, char **words_view_array,
                     size_t words_array_size, size_t *words_count)
{
    if (words_count == NULL)
    {
        return false;
    }

    *words_count = 0;

    if (string == NULL || delimiter == NULL || (words_array_size > 0 && words_view_array == NULL))
    {
        return false;
    }

    char *word = strtok(string, delimiter);

    while (word != NULL)
    {
        if (*words_count >= words_array_size)
        {
            return false;
        }

        words_view_array[*words_count] = word;
        ++(*words_count);

        word = strtok(NULL, delimiter);
    }

    return true;
}
