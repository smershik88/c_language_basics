#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Пары соседних символов
В файле input.txt записаны символы. Необходимо разработать функцию, которая меняет местами пары
соседних символов не обращая внимание на символы пробел. Если количество символов нечетно (пробелы
не считаем), то последний символ не меняем. Результат записать в файл output.txt.

Input format
Строка из английских букв, пробелов и знаков препинания. Не более 1000 символов.
Output format
Строка из английских букв, пробелов и знаков препинания.
Examples
Input in input.txt
Hello world!
Output in output.txt
eHllw orodl!
Input in input.txt
abc   def
Output in output.txt
bad   cfe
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

bool open_file(FILE **fp, const char *mode, const char *fname);
bool close_file(FILE **fp);
bool read_line_from_file(FILE *fp, char *string_buffer, size_t string_buffer_size,
                         size_t max_string_length);
bool write_string_to_file(FILE *fp, const char *string);
bool swap_adjacent_non_space_chars(char *string);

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

    if (!swap_adjacent_non_space_chars(input_string_buffer))
    {
        (void)fputs(PROC_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    if (!open_file(&output_fp, output_mode, output_fname))
    {
        perror(OPN_ERR_MSG);
        goto cleanup;
    }

    if (!write_string_to_file(output_fp, input_string_buffer))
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

bool swap_adjacent_non_space_chars(char *string)
{
    if (string == NULL)
    {
        return false;
    }

    size_t string_length = strlen(string);
    size_t i             = 0;

    while (i < string_length)
    {
        // Поиск первого непробельного символа
        while (i < string_length && string[i] == ' ')
        {
            ++i;
        }

        // Непробельных символов больше нет
        if (i == string_length)
        {
            break;
        }

        size_t left_char_index = i;

        // Поиск следующего непробельного символа
        size_t right_char_index = left_char_index + 1U;

        while (right_char_index < string_length && string[right_char_index] == ' ')
        {
            ++right_char_index;
        }

        // Второго символа для пары нет — первый без изменений
        if (right_char_index == string_length)
        {
            break;
        }

        // Замена символов местами
        char tmp_char            = string[left_char_index];
        string[left_char_index]  = string[right_char_index];
        string[right_char_index] = tmp_char;

        // Продолжение поиска после второго символа пары
        i = right_char_index + 1U;
    }

    return true;
}
