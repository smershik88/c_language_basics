#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Равносторонние треугольники
Cia очень любит равносторонние треугольники. Он все время выкладывает их из камней. Ling дал Cia
камни и попросил его составить такой треугольник если это возможно. Помогите Cia сложить треугольник
используя все камни или напечатайте слов NO, если это невозможно. Пример треугольников, которые
составляет Cia:

 *
* *

  *
 * *
* * *

   *
  * *
 * * *
* * * *
Во входном файле input.txt записано некоторое количество символов * (камней). Необходимо построить
равносторонний треугольник используя все символы * и символ пробел, записать ответ в выходной файл
output.txt. Между соседними символами * строго один пробел. Если треугольник невозможно составить,
используя все камни, то необходимо записать единственное слово NO в файл output.txt. Input format
Текстовый файл состоит из различных символов и символов *.
Output format
Равносторонний треугольник составленный из символов *, символов пробела и символов переноса строк
или слово NO. Examples Input in input.txt
***
Output in output.txt
 *
* *
Input in input.txt
** hello world ***    *
Output in output.txt
  *
 * *
* * *
Input in input.txt
****
Output in output.txt
NO
*/

#define OPN_ERR_MSG "File opening failed"
#define CLS_ERR_MSG "File closing failed"
#define R_ERR_MSG   "File reading failed"
#define W_ERR_MSG   "File writing failed"
// #define INV_DATA_ERR_MSG "Invalid data"
// #define MEM_ALLOC_ERR_MSG "Memory allocating failed"
#define PROC_ERR_MSG "Processing error"

bool   open_file(FILE **fp, const char *mode, const char *fname);
bool   close_file(FILE **fp);
bool   read_entire_file(FILE *fp, char **string_buffer);
bool   write_string_to_file(FILE *fp, const char *string);
size_t count_chars(const char *string, char ch);
bool   get_triangle_or_no(const char *string, char **output_string_buffer,
                          size_t *output_string_buffer_size);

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

    char  *input_string_buffer       = NULL;
    char  *output_string_buffer      = NULL;
    size_t output_string_buffer_size = 0;

    if (!open_file(&input_fp, input_mode, input_fname))
    {
        perror(OPN_ERR_MSG);
        goto cleanup;
    }

    if (!read_entire_file(input_fp, &input_string_buffer))
    {
        (void)fputs(R_ERR_MSG "\n", stderr);
        goto cleanup;
    }

    if (!get_triangle_or_no(input_string_buffer, &output_string_buffer, &output_string_buffer_size))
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
    free(input_string_buffer);
    free(output_string_buffer);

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

bool read_entire_file(FILE *fp, char **string_buffer)
{
    enum
    {
        START_BUFFER_CAPACITY = 128U
    };

    if (fp == NULL || string_buffer == NULL)
    {
        return false;
    }

    *string_buffer = NULL;

    size_t buffer_capacity = START_BUFFER_CAPACITY;
    size_t string_length   = 0;

    char *buffer = malloc(buffer_capacity);

    if (buffer == NULL)
    {
        return false;
    }

    int current_char;

    while ((current_char = fgetc(fp)) != EOF)
    {
        // Проверка, достаточно ли места для очередного символа и '\0'
        if (string_length >= buffer_capacity - 1U)
        {
            // Проверка возможности увеличения буфера в два раза
            if (buffer_capacity > SIZE_MAX / 2U)
            {
                free(buffer);
                return false;
            }

            size_t new_capacity = buffer_capacity * 2U;

            char *new_buffer = realloc(buffer, new_capacity);

            if (new_buffer == NULL)
            {
                free(buffer);
                return false;
            }

            buffer          = new_buffer;
            buffer_capacity = new_capacity;
        }

        buffer[string_length++] = (char)current_char;
    }

    // Обработка ошибки чтения
    if (ferror(fp))
    {
        free(buffer);
        return false;
    }

    // Завершение полученной строки
    buffer[string_length] = '\0';

    *string_buffer = buffer;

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

size_t count_chars(const char *string, char ch)
{
    if (string == NULL)
    {
        return 0;
    }

    size_t count = 0;

    for (const char *p = string; *p != '\0'; ++p)
    {
        if (*p == ch)
        {
            ++count;
        }
    }
    return count;
}

bool get_triangle_or_no(const char *string, char **output_string_buffer,
                        size_t *output_string_buffer_size)
{
    if (string == NULL || output_string_buffer == NULL || output_string_buffer_size == NULL)
    {
        return false;
    }

    *output_string_buffer      = NULL;
    *output_string_buffer_size = 0;

    // Подсчёт количества звёздочек
    size_t stars_count = count_chars(string, '*');

    // Определение возможности построения треугольника
    size_t height      = 0;
    size_t row         = 1;
    size_t total_stars = 0;

    bool triangle_possible = stars_count >= 3U;

    while (triangle_possible && total_stars < stars_count)
    {
        size_t remaining_stars = stars_count - total_stars;

        if (row > remaining_stars)
        {
            triangle_possible = false;
            break;
        }

        total_stars += row;
        ++height;
        ++row;
    }

    // Если треугольник построить невозможно - "NO"
    if (!triangle_possible || total_stars != stars_count)
    {
        char *result = malloc(sizeof "NO");

        if (result == NULL)
        {
            return false;
        }

        memcpy(result, "NO", sizeof "NO");

        *output_string_buffer      = result;
        *output_string_buffer_size = sizeof "NO";

        return true;
    }

    // Расчёт размера выходной строки
    if (height > SIZE_MAX / height)
    {
        return false;
    }

    size_t height_squared = height * height;

    if (height_squared - 1U > SIZE_MAX - stars_count)
    {
        return false;
    }

    size_t output_string_length = stars_count + height_squared - 1U;

    // Проверка возможности выделения памяти вместе с '\0'
    if (output_string_length == SIZE_MAX)
    {
        return false;
    }

    size_t buffer_size = output_string_length + 1U;

    char *result = malloc(buffer_size);

    if (result == NULL)
    {
        return false;
    }

    // Формирование треугольника
    size_t position = 0;

    for (size_t current_row = 1; current_row <= height; ++current_row)
    {
        // Начальные пробелы
        for (size_t i = 0; i < height - current_row; ++i)
        {
            result[position++] = ' ';
        }

        // Звёздочки с одним пробелом между ними
        for (size_t i = 0; i < current_row; ++i)
        {
            result[position++] = '*';

            if (i + 1U < current_row)
            {
                result[position++] = ' ';
            }
        }

        // Перевод строки между рядами
        if (current_row < height)
        {
            result[position++] = '\n';
        }
    }

    // Проверка равенства фактической и рассчитанной длин
    if (position != output_string_length)
    {
        free(result);
        return false;
    }

    result[position] = '\0';

    *output_string_buffer      = result;
    *output_string_buffer_size = buffer_size;

    return true;
}
