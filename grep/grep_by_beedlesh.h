#ifndef GREP_BY_BEEDLESH_H
#define GREP_BY_BEEDLESH_H

#include <stdio.h>
//#include <string.h>
#include <stdbool.h>    
//#include <unistd.h>     // для функции getopt
#include <getopt.h>   // для функции getopt_long
#include <regex.h>   //  для регулярных выражений

typedef struct
{
    bool e;    // с аргументом--шаблоном позволяет обрабатывать несколько шаблонов одновременно
    char* e_arg;    // шаблон для опции е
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

void ClearOptions(GrepOptions* option);
int GetOptions(int argc, char **argv, GrepOptions* option);
void PrintOptions(GrepOptions* option);
void GrepWork(int argc, char **argv, GrepOptions* option);

#endif
