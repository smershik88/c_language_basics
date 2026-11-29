#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Заканчивается на a
В файле input.txt дано предложение. Необходимо определить, сколько слов заканчиваются на букву 'а'.
Ответ записать в файл output.txt.

Input format
Строка из английских букв и пробелов не более 1000 символов.
Output format
Одно целое число
Examples
Input in input.txt
Mama mila ramu
Output in output.txt
2
*/

#define MAX_INPUT_STRING_LENGTH  1000U
#define INPUT_STRING_BUFFER_SIZE (MAX_INPUT_STRING_LENGTH + 2U)
#define MAX_COUNT_WORDS          ((MAX_INPUT_STRING_LENGTH + 1U) / 2U)
#define DIGITS_10(x)                                                                               \
    ((x) < 10ULL           ? 1                                                                     \
     : (x) < 100ULL        ? 2                                                                     \
     : (x) < 1000ULL       ? 3                                                                     \
     : (x) < 10000ULL      ? 4                                                                     \
     : (x) < 100000ULL     ? 5                                                                     \
     : (x) < 1000000ULL    ? 6                                                                     \
     : (x) < 10000000ULL   ? 7                                                                     \
     : (x) < 100000000ULL  ? 8                                                                     \
     : (x) < 1000000000ULL ? 9                                                                     \
                           : 10)
#define MAX_OUTPUT_STRING_LENGTH  (DIGITS_10(MAX_COUNT_WORDS))
#define OUTPUT_STRING_BUFFER_SIZE (MAX_OUTPUT_STRING_LENGTH + 1U)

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
bool write_string_to_file(FILE *fp, const char *string);
bool get_count_words_with_last_letter(const char *string, char letter, size_t *count);

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    const char *input_fname = "input.txt";
    const char *input_mode  = "r";
    // const char *output_fname =
    const char *output_fname = "output.txt";
    const char *output_mode  = "w";

    int result = EXIT_FAILURE;

    FILE *input_fp  = NULL;
    FILE *output_fp = NULL;

    char input_string_buffer[INPUT_STRING_BUFFER_SIZE]   = {0};
    char output_string_buffer[OUTPUT_STRING_BUFFER_SIZE] = {0};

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

    {
        size_t count       = 0;
        char   last_letter = 'a';

        if (!get_count_words_with_last_letter(input_string_buffer, last_letter, &count))
        {
            (void)fputs(PROC_ERR_MSG "\n", stderr);
            goto cleanup;
        }

        int snprintf_result =
            snprintf(output_string_buffer, sizeof output_string_buffer, "%zu", count);
        if (snprintf_result < 0 || (size_t)snprintf_result >= sizeof output_string_buffer)
        {
            (void)fputs(PROC_ERR_MSG "\n", stderr);
            goto cleanup;
        }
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

bool get_count_words_with_last_letter(const char *string, char letter, size_t *count)
{
    if (string == NULL || count == NULL)
    {
        return false;
    }

    *count = 0;

    if (!isalpha((unsigned char)letter))
    {
        return false;
    }

    const size_t string_length = strlen(string);
    size_t       i             = 0;

    while (i < string_length)
    {
        if (!isalpha((unsigned char)string[i]))
        {
            ++i;
            continue;
        }

        while (i < string_length && isalpha((unsigned char)string[i]))
        {
            ++i;
        }

        char current_word_last_letter = string[i - 1];

        if (current_word_last_letter == letter)
        {
            ++*count;
        }
    }

    return true;
}
