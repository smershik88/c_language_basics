#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Изменить расширение
В файле input.txt записан полный адрес файла (возможно, без расширения). Необходимо изменить его
расширение на ".html" и записать результат в файл output.txt.

Input format
Строка состоящая из символов: a-z, A-Z, 0-9, /
Output format
Исходная строка с измененным расширением.
Examples
Input in input.txt
/DOC.TXT/qqq
Output in output.txt
/DOC.TXT/qqq.html
Input in input.txt
/DOC.TXT/qqq.com
Output in output.txt
/DOC.TXT/qqq.html
*/

#define EXTRA_STRING_BUFFER_SIZE (sizeof ".html")

#define OPN_ERR_MSG  "File opening failed"
#define CLS_ERR_MSG  "File closing failed"
#define R_ERR_MSG    "File reading failed"
#define W_ERR_MSG    "File writing failed"
#define PROC_ERR_MSG "Processing error"
// #define INV_DATA_ERR_MSG "Invalid data"
#define MEM_ALLOC_ERR_MSG "Memory allocating failed"

bool open_file(FILE **fp, const char *mode, const char *fname);
bool close_file(FILE **fp);
bool get_line_length_file(FILE *fp, size_t *line_length);
bool read_line_from_file(FILE *fp, char *string_buffer, size_t string_buffer_size,
                         size_t max_string_length);
bool write_string_to_file(FILE *fp, const char *string);
bool change_extension(char *string_buffer, size_t string_buffer_size, const char *new_extension);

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

    char  *string_buffer      = NULL;
    size_t string_buffer_size = 0;
    size_t max_string_length  = 0;
    size_t line_length        = 0;

    if (!open_file(&input_fp, input_mode, input_fname))
    {
        perror(OPN_ERR_MSG);
        goto cleanup;
    }

    if (!get_line_length_file(input_fp, &line_length))
    {
        (void)fputs(R_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    if (line_length > (size_t)INT_MAX - EXTRA_STRING_BUFFER_SIZE)
    {
        (void)fputs(MEM_ALLOC_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    string_buffer_size = line_length + EXTRA_STRING_BUFFER_SIZE;
    max_string_length  = line_length;
    string_buffer      = malloc(string_buffer_size);

    if (string_buffer == NULL)
    {
        (void)fputs(MEM_ALLOC_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    if (!read_line_from_file(input_fp, string_buffer, string_buffer_size, max_string_length))
    {
        (void)fputs(R_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    if (!change_extension(string_buffer, string_buffer_size, ".html"))
    {
        (void)fputs(PROC_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    if (!open_file(&output_fp, output_mode, output_fname))
    {
        perror(OPN_ERR_MSG);
        goto cleanup;
    }

    if (!write_string_to_file(output_fp, string_buffer))
    {
        perror(W_ERR_MSG);
        goto cleanup;
    }

    result = EXIT_SUCCESS;

cleanup:
    if (string_buffer != NULL)
    {
        free(string_buffer);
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

bool get_line_length_file(FILE *fp, size_t *line_length)
{
    if (fp == NULL || line_length == NULL)
    {
        return false;
    }

    *line_length = 0;

    fpos_t start_position;

    if (fgetpos(fp, &start_position) != 0)
    {
        return false;
    }

    size_t length = 0;
    int    current_char;

    while ((current_char = fgetc(fp)) != EOF && current_char != '\r' && current_char != '\n')
    {
        if (length == SIZE_MAX)
        {
            (void)fsetpos(fp, &start_position);
            return false;
        }

        ++length;
    }

    bool read_error = ferror(fp) != 0;

    if (fsetpos(fp, &start_position) != 0)
    {
        return false;
    }

    if (read_error)
    {
        return false;
    }

    *line_length = length;

    return true;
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

bool change_extension(char *string_buffer, size_t string_buffer_size, const char *new_extension)
{
    if (string_buffer == NULL || new_extension == NULL || string_buffer_size == 0)
    {
        return false;
    }

    // Проверяем, что внутри буфера действительно находится строка с '\0'.
    char *string_end = memchr(string_buffer, '\0', string_buffer_size);

    if (string_end == NULL)
    {
        return false;
    }

    size_t string_length        = (size_t)(string_end - string_buffer);
    size_t new_extension_length = strlen(new_extension);

    // Находим имя файла, исключая каталоги из рассмотрения.
    char *last_slash = strrchr(string_buffer, '/');
    char *base_name  = last_slash != NULL ? last_slash + 1 : string_buffer;

    if (*base_name == '\0')
    {
        // Путь заканчивается '/', имя файла отсутствует.
        return false;
    }

    // Ищем последнюю точку только в имени файла.
    char *last_dot = strrchr(base_name, '.');

    if (last_dot == base_name)
    {
        // Если точка является первой в имени файла, то считаем, что расширения нет.
        last_dot = NULL;
    }

    // Определяем позицию, с которой будем записывать новое расширение.
    size_t prefix_length = last_dot != NULL ? (size_t)(last_dot - string_buffer) : string_length;

    // Проверяем вместимость нового расширения вместе с '\0'.
    size_t available_size = string_buffer_size - prefix_length;

    if (new_extension_length >= available_size)
    {
        return false;
    }

    // Записываем новое расширение вместе с завершающим '\0'.
    memcpy(string_buffer + prefix_length, new_extension, new_extension_length + 1U);

    return true;
}
