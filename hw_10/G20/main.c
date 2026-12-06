#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Проверка на палиндром
Считать предложение из файла input.txt и определить можно ли из английских букв предложения
записанного в файле получить одно слово - палиндром. Ответ напечатать на стандартный поток вывода.
Требуется реализовать логическую функцию и применить ее. is_palindrom(string)

Input format
Строка из маленьких английских букв и пробелов. Не более 1000 символов.
Output format
YES или NO
Examples
Input in input.txt
kak za
Output
YES
Input in input.txt
abc
Output
NO
Input in input.txt
car race
Output
YES
*/

#define MAX_INPUT_STRING_LENGTH  1000U
#define INPUT_STRING_BUFFER_SIZE (MAX_INPUT_STRING_LENGTH + 2U)

#define OPN_ERR_MSG  "File opening failed"
#define CLS_ERR_MSG  "File closing failed"
#define R_ERR_MSG    "File reading failed"
#define PROC_ERR_MSG "Processing error"

bool open_file(FILE **fp, const char *mode, const char *fname);
bool close_file(FILE **fp);
bool read_line_from_file(FILE *fp, char *string_buffer, size_t string_buffer_size,
                         size_t max_string_length);
bool is_palindrome(const char *string);

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    const char *input_fname = "input.txt";
    const char *input_mode  = "r";

    int result = EXIT_FAILURE;

    FILE *input_fp = NULL;

    char input_string_buffer[INPUT_STRING_BUFFER_SIZE] = {0};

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

    if (fputs(is_palindrome(input_string_buffer) ? "YES" : "NO", stdout) == EOF)
    {
        perror(PROC_ERR_MSG);
        goto cleanup;
    }

    result = EXIT_SUCCESS;

cleanup:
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

bool is_palindrome(const char *string)
{
    if (string == NULL)
    {
        return false;
    }

    size_t char_counts[(size_t)UCHAR_MAX + 1U] = {0};

    for (const unsigned char *ptr = (const unsigned char *)string; *ptr != '\0'; ++ptr)
    {
        if (isalpha(*ptr))
        {
            ++char_counts[*ptr];
        }
    }

    size_t non_paired_chars_count = 0;

    for (size_t i = 0; i < sizeof char_counts / sizeof *char_counts; ++i)
    {
        if (char_counts[i] % 2U != 0U)
        {
            ++non_paired_chars_count;

            if (non_paired_chars_count > 1)
            {
                return false;
            }
        }
    }

    return true;
}
