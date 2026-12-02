#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Hello name
В файле input.txt в одной строке фамилию, имя и отчество. Сформировать файл приветствие output.txt,
где останутся имя и фамилия

Input format
Строка состоящая из английских букв и пробелов не более 100 символов. Формат: Фамилия Имя Отчество
Output format
Строка состоящая из английских букв и пробелов
Examples
Input in input.txt
Pupkin Vasiliy Ivanovich
Output in output.txt
Hello, Vasiliy Pupkin!
*/

#define MAX_INPUT_STRING_LENGTH  100U
#define INPUT_STRING_BUFFER_SIZE (MAX_INPUT_STRING_LENGTH + 2U)

#define PREFIX_GREETING_STRING "Hello, "
#define SUFFIX_GREETING_STRING "!"
#define PREFIX_AND_SUFFIX_STRING_LENGTH                                                            \
    (sizeof PREFIX_GREETING_STRING - 1U + sizeof SUFFIX_GREETING_STRING - 1U)

#define MAX_OUTPUT_NAMES_LENGTH   (MAX_INPUT_STRING_LENGTH - 2U - 1U)
#define MAX_OUTPUT_STRING_LENGTH  (PREFIX_AND_SUFFIX_STRING_LENGTH + MAX_OUTPUT_NAMES_LENGTH + 1U)
#define OUTPUT_STRING_BUFFER_SIZE (MAX_OUTPUT_STRING_LENGTH + 1U)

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
bool create_greeting_string(char *full_name_string, const char *prefix_greeting_string,
                            const char *suffix_greeting_string, char *greeting_string,
                            size_t greeting_string_buffer_size);

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    const char *input_fname = "C:\\Data\\Projects\\C\\c_language_basics\\hw_10\\G14\\input.txt";
    // const char *input_fname = "input.txt";
    const char *input_mode   = "r";
    const char *output_fname = "C:\\Data\\Projects\\C\\c_language_basics\\hw_10\\G14\\output.txt";
    // const char *output_fname = "output.txt";
    const char *output_mode = "w";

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

    // PROCESSING
    if (!create_greeting_string(input_string_buffer, PREFIX_GREETING_STRING, SUFFIX_GREETING_STRING,
                                output_string_buffer, sizeof output_string_buffer))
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

bool create_greeting_string(char *full_name_string, const char *prefix_greeting_string,
                            const char *suffix_greeting_string, char *greeting_string,
                            size_t greeting_string_buffer_size)
{
    if (full_name_string == NULL || greeting_string == NULL || greeting_string_buffer_size == 0)
    {
        return false;
    }

    if (prefix_greeting_string == NULL)
    {
        prefix_greeting_string = "";
    }

    if (suffix_greeting_string == NULL)
    {
        suffix_greeting_string = "";
    }

    const char *delimiters = " ";

    char *surname    = strtok(full_name_string, delimiters);
    char *forename   = strtok(NULL, delimiters);
    char *patronymic = strtok(NULL, delimiters);
    char *extra_word = strtok(NULL, delimiters);

    if (surname == NULL || forename == NULL || patronymic == NULL || extra_word != NULL)
    {
        return false;
    }

    int written = snprintf(greeting_string, greeting_string_buffer_size, "%s%s %s%s",
                           prefix_greeting_string, forename, surname, suffix_greeting_string);

    if (written < 0 || (size_t)written >= greeting_string_buffer_size)
    {
        return false;
    }

    return true;
}
