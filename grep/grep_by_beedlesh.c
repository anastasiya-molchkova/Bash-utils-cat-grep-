#include "grep_by_beedlesh.h"

int main(int argc, char **argv)
{
    //int start_file_index = 1;
    GrepOptions opt;
    // массив длинных опций для функции getopt_long

    GetOptions(argc, argv, &opt);
    PrintOptions(&opt);

    return 0;
}

// обнуляет все флаги опций
void ClearOptions(GrepOptions* option)
{
    option->e = false;
    option->e_arg = NULL;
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

    int current_opt = -1;     // опция
    int opt_ind = -1;         // индекс опции в массиве длинных аргументов
    
    current_opt = getopt_long(argc, argv, letter_options, long_options, &opt_ind);
    // перебираем все найденные флаги
    while (current_opt != -1)
    {
        switch (current_opt)
        {
        case 'e':
                option->e = true;
                option->e_arg = optarg;
                break;
        case 'i':
                option->i = true;    // REG_ICASE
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
        default:
                break;
        }
        opt_ind = -1; // снова делаем ошибку
        current_opt = getopt_long(argc, argv, letter_options, long_options, &opt_ind);
    }
    if (option->e_arg == NULL)
    {
        option->e_arg = argv[optind];
        optind++;
    }
    return opt_ind;
}

// вспомогательная функция, выводит на экран переданную структуру опций
void PrintOptions(GrepOptions* option)
{
    printf("\n\nOptions:\n");
    printf("e: %c\n", (option->s)?'y':'n');
    printf("template: %s\n", (option->e_arg) ? option->e_arg : "no");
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

void GrepWork(int argc, char **argv, GrepOptions* option)
{
    regex_t reg_exp;     // переменная для хранения скомпилированного регулярного выражения
    bool fail_regex_com = regcomp(&reg_exp, option->e_arg, option->i);
    if (fail_regex_com)
        fprintf(stderr, "Error of regular expression compilation!\n");
    else
        for (int i = optind; i < argc; i++)
        {
            FILE* file_for_check;
            char* filename = argv[i];
            file_for_check = fopen(filename, "r");
            if (file_for_check == NULL)
                fprintf(stderr, "Error of file %s reading!\n", filename);
            //else
                //PrintFileWithOptions(filename, options, &reg, argc);
        }
    regfree(&reg_exp);
}
