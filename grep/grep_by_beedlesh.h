#ifndef GREP_BY_BEEDLESH_H
#define GREP_BY_BEEDLESH_H

#include <stdio.h>
#include <stdlib.h>       // для динамической памяти
#include <string.h>       // для копирования строк
#include <stdbool.h>    
//#include <unistd.h>     // для функции getopt
#include <getopt.h>   // для функции getopt_long
#include <regex.h>   //  для регулярных выражений

typedef struct
{
    bool e;    // с аргументом--шаблоном позволяет обрабатывать несколько шаблонов одновременно
    char** templates;               // массив шаблонов (для опций е или файлов)
    int templates_counter;             // счетчик шаблонов, он же длина массива шаблонов
    bool i;    // не учитывает регистр при поиске
    bool v;    // ищет строки, где нет заданного шаблона
    bool c;    // выводит только количество строк с совпадениями
    bool l;    // выводит только имена файлов с совпадениями
    bool n;    // предваряет строки с совпадениями номерами строк в файле
    bool h;    // выводит только строки без предварения их именами файлов
    bool s;    // не отображает сообщения об ошибках (несуществующие или нечитаемые файлы игнорируются)
    bool f;    // получает регулярные выражения из файла
    bool o;    // выводит только совпадающие части совпавшей строки 
} GrepOptions;

const char letter_options[] = "con:vf:ilesh"; // строка буквенных опций для функции getopt. Двоеточие означает обязательный аргумент (optarg), два двоеточия - опциональный аргумент

const struct option long_options[] = 
    // {const char *name, int has_arg, int *flag, int val}
{ 
            {"regular_expression", no_argument, NULL, 'e'},
            {"ignore_case", no_argument, NULL, 'i'},
            {"invert_match", no_argument, NULL, 'v'},
            {"count", no_argument, NULL, 'c'},
            {"list_files", no_argument, NULL, 'l'},
            {"print_line_number", no_argument, NULL, 'n'},
            {"suppress_filename_headers", no_argument, NULL, 'h'},
            {"suppress_error_messages", no_argument, NULL, 's'},
            {"file_with_patterns", no_argument, NULL, 'f'},
            {"only_matching", no_argument, NULL, 'o'},
            {NULL, 0, NULL, 0} // последняя запись массива должна содержать нулевые значения, чтобы функция могла однозначно определить конец массива
};

void ClearOptions(GrepOptions* options);
int GetOptions(int argc, char **argv, GrepOptions* options, size_t max_string_length);
void PrintOptions(GrepOptions* options);
void GrepWork(int argc, char **argv, GrepOptions* options);

#endif