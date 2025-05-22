#include "grep_by_beedlesh.h"

// обнуляет все флаги опций
void ClearOptions(GrepOptions* option)
{
    option->e = false;
    option->i = false;
    option->v = false;
    option->c = false;
    option->l = false;
    option->n = false;
    option->h = false;
    option->s = false;
    option->f = false;
    option->o = false;
}

// по аргументам командной строки заполняет структуру опций для cat и индекс начала файлов в массиве аргументов
int GetOptions(int argc, char **argv, GrepOptions* option)
{
    ClearOptions(option);
    const char letter_options[] = "con:vf:ilesh"; // строка буквенных опций для функции getopt. Двоеточие означает обязательный аргумент (optarg), два двоеточия - опциональный аргумент
    const struct option long_options[] = 
    // {const char *name, int has_arg, int *flag, int val}
    { 
            {"regular_expression", no_argument, nullptr, 'e'},
            {"ignore_case", no_argument, nullptr, 'i'},
            {"invert_match", no_argument, nullptr, 'v'},
            {"count", no_argument, nullptr, 'c'},
            {"list_files", no_argument, nullptr, 'l'},
            {"print_line_number", no_argument, nullptr, 'n'},
            {"suppress_filename_headers", no_argument, nullptr, 'h'},
            {"suppress_error_messages", no_argument, nullptr, 's'},
            {"file_with_patterns", no_argument, nullptr, 'f'},
            {"only_matching", no_argument, nullptr, 'o'}
            {nullptr, 0, nullptr, 0} // последняя запись массива должна содержать нулевые значения, чтобы функция могла однозначно определить конец массива
    };

    int current_opt = -1;     // опция
    int opt_ind = -1;         // индекс опции в массиве длинных аргументов
    
    // перебираем все найденные флаги, длинные и короткие
    while (current_opt = getopt_long(argc, argv, letter_options, long_options, &opt_ind) != -1)
    {
        switch (current_opt)
        {
        case 'e':
                option->e = true;
                break;
        case 'i':
                option->i = true;
                break;
        case 'v':
                option->v = true;
                break;
        case 'c':
                option->c = true;
                break;
        case 'l':
                option->l = true;
                break;
        case 'n':
                option->n = true;
                break;
        case 'h':
                option->h = true;
                break;
        case 's':
                option->s = true;
                break;
        case 'f':
                option->f = true;
                break;
        case 'o':
                option->o = true;
                break;
        default: break;
        }
            opt_ind = -1; // снова делаем ошибку
    }

    return option_index;
}

// вспомогательная функция, выводит на экран переданную структуру опций
void PrintOptions(GrepOptions* option)
{
    printf("\n\nOptions:\n");
    printf("e: %c\n", (option->s)?'y':'n');
    printf("i: %c\n", (option->i)?'y':'n');
    printf("v: %c\n", (option->v)?'y':'n');
    printf("c: %c\n", (option->c)?'y':'n');
    printf("l: %c\n", (option->l)?'y':'n');
    printf("n: %c\n", (option->n)?'y':'n');
    printf("h: %c\n", (option->h)?'y':'n');
    printf("s: %c\n", (option->s)?'y':'n');
    printf("f: %c\n", (option->f)?'y':'n');
    printf("o: %c\n", (option->o)?'y':'n');
}

int main(int argc, char **argv)
{
    int start_file_index = 1;
    GrepOptions opt;
    // массив длинных опций для функции getopt_long

    GetOptions(argc, argv, &opt);
    start_file_index = PrintOptions(opt);
    printf("what is under file_index: %s", argv[start_file_index]);

    return 0;
}