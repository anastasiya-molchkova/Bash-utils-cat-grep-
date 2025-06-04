#include "grep_by_beedlesh.h"

int main(int argc, char **argv)
{
    GrepOptions opt;                   // массив длинных опций для функции getopt_long
    PatternsArray* patterns = PatternsArrayInit();

    GetOptions(argc, argv, &opt, patterns);
    OptionsPrioritization(&opt);
    //PrintOptions(&opt);

    ClearMemoryForPatternsArray(patterns);

    return 0;
}

/*____________________________________________________________________________________________*/
// РЕАЛИЗАЦИЯ ЛОГИКИ ДИНАМИЧЕСКОГО МАССИВА ШАБЛОНОВ

PatternsArray* PatternsArrayInit()
{
    PatternsArray* sample = (PatternsArray*)calloc(1, sizeof(PatternsArray));
    sample->actual_size = 0;
    sample->templates = NULL;
    return sample;
}
 
void PrintPatterns(PatternsArray* data)
{
    printf("Patterns structure:\n");
    printf("actual size: %d\n", data->actual_size);
    if (!data->templates)
        printf("templates list is empty, NULL pointer\n");
    else for (int i = 0; i < data->actual_size; i++)
        printf("\"%s\" ", data->templates[i]);
    printf("\n");
}
 
void AddPatternToArray(PatternsArray* data, char* pattern)
{
    size_t len = strlen(pattern) + 1;
 
    data->templates = realloc(data->templates, (data->actual_size + 1)*sizeof(char*));
    data->templates[data->actual_size] = (char*)calloc(len, sizeof(char));
    strcpy(data->templates[data->actual_size], pattern);
    data->templates[data->actual_size][len - 1] = '\0';
    ++(data->actual_size);
}
 
void ClearMemoryForPatternsArray(PatternsArray* data)
{
    for (int i = 0; i < data->actual_size; i++)
        free(data->templates[i]);
    free(data->templates);
    data->actual_size = 0;
    free(data);
    printf("\nCleared\n");
}

void GetPatternsFromFile(PatternsArray* data, const char* filename)
{
    FILE *file_with_patterns = fopen(filename, "r");
    if (file_with_patterns == NULL) fprintf(stderr, "Error of file %s reading!\n", filename);
    else
    {
        const int max_string_size = 256;
        char pattern_string[max_string_size];
        while (fgets(pattern_string, max_string_size, file_with_patterns) != NULL)
        {
            int end_ind = strcspn(pattern_string, "\n\0");
            if (end_ind == max_string_size)
            // не нашли завершающих строку символов                      
                fprintf(stderr, "Too long pattern in the file %s, max template size is %d\n", filename, max_string_size);
            else
            {
                if (pattern_string[0] != '\n')
                    pattern_string[end_ind] = '\0';
                if (strlen(pattern_string) > 0)
                    AddPatternToArray(data, pattern_string);
            }
        }
        fclose(file_with_patterns);
    }
}

/*____________________________________________________________________________________________*/
// РАЗБИРАЕМСЯ С ФЛАГАМИ grep:

// обнуляет все флаги опций
void ClearOptions(GrepOptions* option)
{
    option->regular_expression = false;
    option->ignore_case = false;
    option->invert_match = false;
    option->count = false;
    option->list_files = false;
    option->print_line_number = false;
    option->suppress_filename_headers = false;
    option->suppress_error_messages = false;
    option->file_with_patterns = false;
    option->only_matching = false;
}

// по аргументам командной строки заполняет структуру опций для grep, 
// возвращает индекс начала файлов в массиве аргументов
int GetOptions(int argc, char **argv, GrepOptions* options, PatternsArray* patterns_data)
{
    ClearOptions(options);
    int opt_ind = -1;          // индекс опции в массиве длинных аргументов, нужен его адрес для функции getopt
    int current_opt = getopt_long(argc, argv, letter_options, long_options, &opt_ind);

    // перебираем все найденные флаги
    while (current_opt != -1)
    {
        switch (current_opt)
        {
        case 'e':
                options->regular_expression = true;
                AddPatternToArray(patterns_data, optarg);
                break;
        case 'i':
                options->ignore_case = true;    // REG_ICASE
                break;
        case 'v':
                options->invert_match = true;
                break;
        case 'c':
                options->count = true;
                break;
        case 'l':
                options->list_files = true;
                break;
        case 'n':
                options->print_line_number = true;
                break;
        case 'h':
                options->suppress_filename_headers = true;
                break;
        case 's':
                options->suppress_error_messages = true;
                break;
        case 'f':
                options->file_with_patterns = true;
                GetPatternsFromFile(patterns_data, optarg);
                break;
        case 'o':
                options->only_matching = true;
                break;
        default:
                fprintf(stderr, "Unrecognised option under option flag!\n");
                break;
        }
        current_opt = getopt_long(argc, argv, letter_options, long_options, &opt_ind);
    }
    if (patterns_data->actual_size == 0) // ни одного шаблона не добавили
    {
        AddPatternToArray(patterns_data, argv[optind]);
        optind++;
    }
    return optind;
}

// вспомогательная функция, выводит на экран переданную структуру опций
void PrintOptions(GrepOptions* options)
{
    printf("\n\nOptions:\n");
    printf("e: %c\n", (options->regular_expression)?'y':'n');
    printf("i: %c\n", (options->ignore_case)?'y':'n');
    printf("v: %c\n", (options->invert_match)?'y':'n');
    printf("c: %c\n", (options->count)?'y':'n');
    printf("l: %c\n", (options->list_files)?'y':'n');
    printf("n: %c\n", (options->print_line_number)?'y':'n');
    printf("h: %c\n", (options->suppress_filename_headers)?'y':'n');
    printf("s: %c\n", (options->suppress_error_messages)?'y':'n');
    printf("f: %c\n", (options->file_with_patterns)?'y':'n');
    printf("o: %c\n", (options->only_matching)?'y':'n');
}

void OptionsPrioritization(GrepOptions* options)
{
    if (options->invert_match)
        options->only_matching = false;
    if (options->count)
    {
        options->only_matching = false;
        options->print_line_number = false;
    }
    if (options->list_files)
    {
        options->only_matching = false;
        options->print_line_number = false;
        options->suppress_filename_headers = false;
    }
}

/*____________________________________________________________________________________________*/
// РЕАЛИЗАЦИЯ ОСНОВНОГО АЛГОРИТМА grep:

void GrepWork(int argc, char **argv, GrepOptions* options, PatternsArray* patterns_data)
{
    for (int i = optind; i < argc; i++)
    {
        char* filename = argv[i];
        FILE* file_for_check;
        file_for_check = fopen(filename, "r");
        if ((file_for_check == NULL) && !options->suppress_error_messages) 
                fprintf(stderr, "grep: %s: No such file or directory\n", filename);
        else
        {
            fclose(file_for_check);
            PrintFileWithOptions(filename, options, patterns_data, (options->list_files)||((argc - optind) > 1));
        }
    }
}

PrintFileWithOptions(const char* filename, GrepOptions* options, PatternsArray* patterns_data, bool print_filename)
{
    FILE* file_to_print;
    file_to_print = fopen(filename, "r");

    int line_number = 0;
    int matched_lines_counter = 0;

    const int max_size = 1024;
    char line[max_string_size];
    while (fgets(line, max_size, file_to_print) != NULL)
    {
        ++line_number;
        bool line_with_matches = false;
        regex_t reg_exp;              // переменная для хранения скомпилированного регулярного выражения
        for (int i = 0; i < patterns_data->actual_size; i++)
        {
            int reg_comp_res = regcomp(&reg_exp, patterns_data->templates[i], (options->ignore_case)?REG_ICASE:0);
            if (reg_comp_res == 0)                  // совпадение найдено
            {
                if (!line_with_matches) 
                    ++matched_lines_counter;
                line_with_matches = true;
                if (options->only_matching) MultyMatchesExecution()



            }
            else if (fail_regex_com == REG_NOMATCH) // совпадение не найдено
                ;                                   // пропускаем, едем дальше
            else                                    // ошибка
                fprintf(stderr, "Error of execution of regular expression \"%s\" compilation!\n", patterns_data->templates[i]);

    }

    regfree(&reg_exp);
    }


    fclose(file_to_print);
}

void MultyMatchesExecution()
{
    
}

/*____________________________________________________________________________________________*/