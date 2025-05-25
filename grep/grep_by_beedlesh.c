#include "grep_by_beedlesh.h"

int main(int argc, char **argv)
{
    //int start_file_index = 1;
    GrepOptions opt;
    // массив длинных опций для функции getopt_long

    GetOptions(argc, argv, &opt, 256);
    PrintOptions(&opt);

    return 0;
}

char** CreateArrayOfStrings(const int row_numb, const int col_numb)
{
    char** array_of_pointers_to_strings = (char**)calloc(row_numb, sizeof(char*));
    for (int i = 0; i < row_numb; i++)
        array_of_pointers_to_strings[i] =  (char*)calloc(col_numb, sizeof(char));
    return array_of_pointers_to_strings;
}

void ClearMemoryForArrayOfStrings(char** array_of_pointers_to_strings, const int row_numb)
{
    for (int i = 0; i < row_numb; i++)
        free(array_of_pointers_to_strings[i]);
    free(array_of_pointers_to_strings);
}

void ExtendNumberOfStrings(char** array_of_pointers_to_strings, const int old_row_numb, const int new_row_numb, const int col_numb)
{
    array_of_pointers_to_strings = realloc(array_of_pointers_to_strings, new_row_numb * sizeof(char*));
    for (int i = old_row_numb; i < new_row_numb; i++)
        array_of_pointers_to_strings[i] =  (char*)calloc(col_numb, sizeof(char));
}

void ExtendMemoryToString(char** array_of_pointers_to_strings, const int row, const int new_len)
{
    array_of_pointers_to_strings[row] = realloc(array_of_pointers_to_strings[row], new_len * sizeof(char));
}

// обнуляет все флаги опций
void ClearOptions(GrepOptions* option)
{
    option->e = false;
    option->templates_counter = 0;
    option->templates = NULL;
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
int GetOptions(int argc, char **argv, GrepOptions* options, size_t max_string_length)
{
    ClearOptions(options);

    int current_opt = -1;      // опция
    int opt_ind = -1;          // индекс опции в массиве длинных аргументов
    max_string_length = 256;
    int max_templates_number = 10;
    
    current_opt = getopt_long(argc, argv, letter_options, long_options, &opt_ind);
    // перебираем все найденные флаги
    while (current_opt != -1)
    {
        switch (current_opt)
        {
        case 'e':
                options->e = true;
                if (options->templates_counter == 0)
                    options->templates = CreateArrayOfStrings(max_templates_number, max_string_length);
                else if ((options->templates_counter + 1) == max_templates_number)
                {
                    ExtendNumberOfStrings(options->templates, max_templates_number, 2*max_templates_number, max_string_length);
                    max_templates_number *= 2;
                }
                if (strlen(optarg) >= max_string_length)
                    ExtendMemoryToString(options->templates, options->templates_counter, strlen(optarg)+1);
                strcpy(options->templates[options->templates_counter], optarg);
                options->templates_counter++;
                break;
        case 'i':
                options->i = true;    // REG_ICASE
                break;
        case 'v':
                options->v = true;
                break;
        case 'c':
                options->c = true;
                break;
        case 'l':
                options->l = true;
                break;
        case 'n':
                options->n = true;
                break;
        case 'h':
                options->h = true;
                break;
        case 's':
                options->s = true;
                break;
        case 'f':
                options->f = true;
                break;
        case 'o':
                options->o = true;
                break;
        default:
                fprintf(stderr, "Unrecognised option under option flag!\n");
                break;
        }
        // вот тут я не уверена, насколько это нужно:
        //opt_ind = -1; // снова делаем ошибку
        current_opt = getopt_long(argc, argv, letter_options, long_options, &opt_ind);
    }
    if (options->templates_counter == 0)
    {
        options->templates = CreateArrayOfStrings(max_templates_number, max_string_length);
        if (strlen(argv[optind]) >= max_string_length)
            ExtendMemoryToString(options->templates, 0, strlen(argv[optind])+1);
        strcpy(options->templates[0], argv[optind]);
        options->templates_counter = 1;
        optind++;
    }
    return opt_ind;
}

// вспомогательная функция, выводит на экран переданную структуру опций
void PrintOptions(GrepOptions* option)
{
    printf("\n\nOptions:\n");
    printf("e: %c\n", (option->s)?'y':'n');
    printf("templates: ");
    for (int i = 0; i < option->templates_counter; i++)
        fprintf(stdout, "%s%c", option->templates[i], (i < (option->templates_counter - 1))?' ':'\n');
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

void GrepWork(int argc, char **argv, GrepOptions* options)
{
    regex_t reg_exp;     // переменная для хранения скомпилированного регулярного выражения
    for (int ind = 0; ind < options->templates_counter; ind++)
    {
        bool fail_regex_com = regcomp(&reg_exp, options->templates[ind], options->i);
        if (fail_regex_com) fprintf(stderr, "Error of regular expression compilation!\n");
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
                fclose(file_for_check);
            }
    }
    ClearMemoryForArrayOfStrings(options->templates, options->templates_counter);
    regfree(&reg_exp);
}

PrintFileWithOptions(filename, options, &reg, argc)
{
    
}
