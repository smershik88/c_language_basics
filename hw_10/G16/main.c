#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Ling заменить на Cao
В файле input.txt дано предложение. Необходимо заменить все имена «Ling» на «Cao» и результат
записать в файл output.txt.

Input format
Строка из английских букв, пробелов и знаков препинания. Не более 1000 символов.
Output format
Строка из английских букв, пробелов и знаков препинания.
Examples
Input in input.txt
Ling, Ling, Ling and Ling!!!
Output in output.txt
Cao, Cao, Cao and Cao!!!
*/

#define MAX_INPUT_STRING_LENGTH  1000U
#define INPUT_STRING_BUFFER_SIZE (MAX_INPUT_STRING_LENGTH + 2U)

#define OPN_ERR_MSG "File opening failed"
#define CLS_ERR_MSG "File closing failed"
#define R_ERR_MSG   "File reading failed"
#define W_ERR_MSG   "File writing failed"
// #define INV_DATA_ERR_MSG "Invalid data"
// #define MEM_ALLOC_ERR_MSG "Memory allocating failed"
#define PROC_ERR_MSG "Processing error"

bool  open_file(FILE **fp, const char *mode, const char *fname);
bool  close_file(FILE **fp);
bool  read_line_from_file(FILE *fp, char *string_buffer, size_t string_buffer_size,
                          size_t max_string_length);
bool  write_string_to_file(FILE *fp, const char *string);
char *string_replace(const char *string, const char *old_substring, const char *new_substring);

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

    char  input_string_buffer[INPUT_STRING_BUFFER_SIZE] = {0};
    char *output_string_buffer                          = NULL;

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

    if ((output_string_buffer = string_replace(input_string_buffer, "Ling", "Cao")) == NULL)
    {
        (void)fputs(PROC_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    if (!open_file(&output_fp, output_mode, output_fname))
    {
        perror(OPN_ERR_MSG);
        goto cleanup;
    }

    if (!write_string_to_file(output_fp, output_string_buffer))
    {
        perror(W_ERR_MSG);
        goto cleanup;
    }

    result = EXIT_SUCCESS;

cleanup:
    if (output_string_buffer != NULL)
    {
        free(output_string_buffer);
    }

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
        if (ferror(fp))
        {
            return false;
        }

        if (feof(fp))
        {
            string_buffer[0] = '\0';
            return true;
        }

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

bool write_string_to_file(FILE *fp, const char *string)
{
    if (fp == NULL || string == NULL)
    {
        return false;
    }

    if (fputs(string, fp) == EOF)
    {
        return false;
    }

    return true;
}

char *string_replace(const char *string, const char *old_substring, const char *new_substring)
{
    if (string == NULL || old_substring == NULL || new_substring == NULL || *old_substring == '\0')
    {
        return NULL;
    }

    size_t old_substring_length = strlen(old_substring);
    size_t new_substring_length = strlen(new_substring);

    // Кол-во вхождений искомой подстроки
    size_t      old_substring_count = 0;
    const char *old_substring_ptr   = string;

    while ((old_substring_ptr = strstr(old_substring_ptr, old_substring)) != NULL)
    {
        ++old_substring_count;
        old_substring_ptr += old_substring_length;
    }

    // Память под итоговую строку
    size_t string_length = strlen(string);

    if (old_substring_count > string_length / old_substring_length)
    {
        return NULL;
    }

    size_t unchanged_length = string_length - old_substring_count * old_substring_length;

    if (unchanged_length == SIZE_MAX)
    {
        return NULL;
    }

    if (new_substring_length != 0 &&
        old_substring_count > (SIZE_MAX - unchanged_length - 1U) / new_substring_length)
    {
        return NULL;
    }

    size_t result_string_length = unchanged_length + old_substring_count * new_substring_length;
    char  *result_string_buffer = malloc(result_string_length + 1U);

    if (result_string_buffer == NULL)
    {
        return NULL;
    }

    // Новая строка по частям
    char       *dest_string = result_string_buffer;
    const char *src_string  = string;
    for (size_t i = 0; i < old_substring_count; ++i)
    {
        const char *found_string  = strstr(src_string, old_substring);
        size_t      prefix_length = (size_t)(found_string - src_string);

        memcpy(dest_string, src_string, prefix_length);
        dest_string += prefix_length;

        memcpy(dest_string, new_substring, new_substring_length);
        dest_string += new_substring_length;

        src_string = found_string + old_substring_length;
    }

    // Копирование остатка строки + '\0'
    strcpy(dest_string, src_string);

    return result_string_buffer;
}
