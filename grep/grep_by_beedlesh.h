#ifndef GREP_BY_BEEDLESH_H
#define GREP_BY_BEEDLESH_H

#include <stdbool.h>  // для true/false
#include <stdio.h>
#include <stdlib.h>  // для динамической памяти
#include <string.h>  // для строк
// #include <unistd.h>     // для функции getopt
#include <getopt.h>  // для функции getopt_long
#include <regex.h>   // для регулярных выражений

typedef struct {
  bool regular_expression;  // с аргументом-шаблоном позволяет обрабатывать
                            // несколько шаблонов одновременно
  bool ignore_case;  // не учитывает регистр при поиске
  bool invert_match;  // ищет строки, где нет заданного шаблона
  bool count;  // выводит только количество строк с совпадениями
  bool list_files;  // выводит только имена файлов с совпадениями
  bool print_line_number;  // предваряет строки с совпадениями номерами строк в
                           // файле
  bool suppress_filename_headers;  // выводит только строки без предварения их
                                   // именами файлов
  bool suppress_error_messages;  // не отображает сообщения об ошибках
                                 // (несуществующие или нечитаемые файлы
                                 // игнорируются)
  bool file_with_patterns;  // получает регулярные выражения из файла
  bool only_matching;  // выводит только совпадающие части совпавшей строки
} GrepOptions;

// строка буквенных опций для функции getopt. Двоеточие означает обязательный
// аргумент (optarg), два двоеточия - опциональный аргумент
const char letter_options[] = "convf:ile:sh";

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
        {NULL, 0, NULL,
         0}  // последняя запись массива должна содержать нулевые значения,
             // чтобы функция могла однозначно определить конец массива
};

typedef struct {
  char** templates;  // массив шаблонов (для опций е или файлов)
  int actual_size;  // счетчик шаблонов, он же длина массива шаблонов
} PatternsArray;

// РЕАЛИЗАЦИЯ ЛОГИКИ ДИНАМИЧЕСКОГО МАССИВА ШАБЛОНОВ
PatternsArray* PatternsArrayInit();
void PrintPatterns(PatternsArray* data);
void AddPatternToArray(PatternsArray* data, char* pattern);
void ClearMemoryForPatternsArray(PatternsArray* data);
void GetPatternsFromFile(PatternsArray* data, const char* filename);
/*____________________________________________________________________________________________*/

// РАЗБИРАЕМСЯ С ФЛАГАМИ grep:
void ClearOptions(GrepOptions* options);
int GetOptions(int argc, char** argv, GrepOptions* options,
               PatternsArray* data);
void PrintOptions(GrepOptions* options);
void OptionsPrioritization(GrepOptions* options);
/*____________________________________________________________________________________________*/

// РЕАЛИЗАЦИЯ ОСНОВНОГО АЛГОРИТМА grep:
void GrepWork(int argc, char** argv, GrepOptions* options, PatternsArray* data);
void PrintFileWithOptions(const char* filename, GrepOptions* options,
                          PatternsArray* patterns_data, bool many_files);
char* PrintHeader(GrepOptions* options, const char* filename, int line_number,
                  bool many_files);
/*____________________________________________________________________________________________*/

// РЕАЛИЗАЦИЯ ОБРАБОТКИ РЕГУЛЯРНЫХ ВЫРАЖЕНИЙ:
bool FoundMatches(char* string, PatternsArray* patterns_data, bool ignore_case);
void ShowOnlyMatches(char* string, PatternsArray* patterns_data,
                     bool ignore_case, const char* const header);
/*____________________________________________________________________________________________*/

#endif