#include "grep_by_beedlesh.h"

int main(int argc, char** argv)
{
    GrepOptions opt;                               // массив длинных опций для функции getopt_long
    PatternsArray* patterns = PatternsArrayInit();

    GetOptions(argc, argv, &opt, patterns);
    OptionsPrioritization(&opt);
    GrepWork(argc, argv, &opt, patterns);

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

    data->templates = realloc(data->templates, (data->actual_size + 1) * sizeof(char*));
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
}

void GetPatternsFromFile(PatternsArray* data, const char* filename)
{
    FILE* file_with_patterns = fopen(filename, "r");
    if (file_with_patterns == NULL)
        fprintf(stderr, "grep: %s: No such file or directory\n", filename);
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
int GetOptions(int argc, char** argv, GrepOptions* options, PatternsArray* patterns_data)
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
    printf("e: %c\n", (options->regular_expression) ? 'y' : 'n');
    printf("i: %c\n", (options->ignore_case) ? 'y' : 'n');
    printf("v: %c\n", (options->invert_match) ? 'y' : 'n');
    printf("c: %c\n", (options->count) ? 'y' : 'n');
    printf("l: %c\n", (options->list_files) ? 'y' : 'n');
    printf("n: %c\n", (options->print_line_number) ? 'y' : 'n');
    printf("h: %c\n", (options->suppress_filename_headers) ? 'y' : 'n');
    printf("s: %c\n", (options->suppress_error_messages) ? 'y' : 'n');
    printf("f: %c\n", (options->file_with_patterns) ? 'y' : 'n');
    printf("o: %c\n", (options->only_matching) ? 'y' : 'n');
}

// некоторые опции выключают другие, чем меньше опций - тем легче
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
        options->count = false;                      // на Mac не так, сначала выводит кол-во файлов
    }
}

/*____________________________________________________________________________________________*/
// РЕАЛИЗАЦИЯ ОСНОВНОГО АЛГОРИТМА grep:

void GrepWork(int argc, char** argv, GrepOptions* options, PatternsArray* patterns_data)
{
    // цикл по аргументам-файлам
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
            PrintFileWithOptions(filename, options, patterns_data, (argc - optind) > 1);
        }
    }
}

void PrintFileWithOptions(const char* filename, GrepOptions* options, PatternsArray* patterns_data, bool many_files)
{
    FILE* file_to_print;
    file_to_print = fopen(filename, "r"); // файл точно откроется, это обработано в вызывающей функции

    int line_number = 0;
    int matched_lines_counter = 0;

    const int max_size = 1024;
    char line[max_size];
    bool print_header = true;

    while (fgets(line, max_size, file_to_print) != NULL)    // цикл по строкам из открытого файла
    {
        ++line_number;
        bool line_with_matches = FoundMatches(line, patterns_data, options->ignore_case);
        if (line_with_matches)
            ++matched_lines_counter;
        bool print_line = (line_with_matches && !options->invert_match) || (!line_with_matches && options->invert_match);
        if (print_line)
        {
            if (print_header) 
                PrintHeader(options, filename, line_number, many_files);
            if (options->only_matching)
            {
                //ShowOnlyMatches(line, patterns_data, options->ignore_case);
                print_line = false;
            }
            else if (options->list_files || options->count)
            {
                print_line = false;
                print_header = false;
            }
            if (print_line)
                printf("%s", line);
        }
    }

    if (options->count) // обработка флага c в зависимости от флага v
        printf("%d\n", (options->invert_match) ? (line_number - matched_lines_counter) : matched_lines_counter);
    //else if (line[strlen(line) - 1] != '\n')
    //    printf("\n");

    fclose(file_to_print);
}

// печать префикса к строке. обработка флагов l, h, n
void PrintHeader(GrepOptions* options, const char* filename, int line_number, bool many_files)
{
    if (options->list_files)
        printf("%s", filename); // флаг l отключает флаг n, поэтому на этом всё
    else
    {
        if (many_files && !options->suppress_filename_headers)
            printf("%s:", filename);
        if (options->print_line_number)
            printf("%d:", line_number);
    }
}

/*____________________________________________________________________________________________*/
// РЕАЛИЗАЦИЯ ОБРАБОТКИ РЕГУЛЯРНЫХ ВЫРАЖЕНИЙ:

// ищет в строке хоть одно совпадение по шаблонам, возвращает true, если найдено
bool FoundMatches(char* string, PatternsArray* patterns_data, bool ignore_case)
{
    bool match_found = false;
    regex_t reg_exp;              // переменная для хранения скомпилированного регулярного выражения

    // цикл по шаблонам
    for (int i = 0; (i < patterns_data->actual_size) && !match_found; i++)
    {
        int reg_comp_res = regcomp(&reg_exp, patterns_data->templates[i], ignore_case ? REG_ICASE : 0);
        
        if (reg_comp_res == 0)                  // успешно скомпилировалось в настоящее регулярное выражение
        {
            // Проверка строки на совпадение
            int fail_in_match_search = regexec(&reg_exp, string, 0, NULL, 0);
            if (!fail_in_match_search)                      // найдено совпадение
                match_found = true;
            else if (fail_in_match_search == REG_NOMATCH)   // нет совпадений с этим шаблоном
                ; // на нет и суда нет, едем дальше
            else                                            // ошибка при обработке
                fprintf(stderr, "Error of regular expression \"%s\" execution in a matches search!\n", patterns_data->templates[i]);
        }
        else                                    // ошибка компиляции
            fprintf(stderr, "Error of regular expression \"%s\" compilation!\n", patterns_data->templates[i]);
    }

    regfree(&reg_exp);
    return match_found;
}

// обработка флага -o. Если есть этот флаг, то точно нет флагов l, c, v 
// ищет в строке все совпадения по всем шаблонам, возвращает количество найденных совпадений
/*
int ShowOnlyMatches(char* string, PatternsArray* patterns_data, bool ignore_case)
{
    return 1;
    
    int matches_number = 0;
    regex_t reg_exp;              // переменная для хранения скомпилированного регулярного выражения
    regmatch_t matches;           // массив для хранения совпадений (включая всю строку и группы)
    for (int i = 0; i < patterns_data->actual_size; i++)
    {
        int reg_comp_res = regcomp(&reg_exp, patterns_data->templates[i], ignore_case ? REG_ICASE : 0);
        if (reg_comp_res == 0)                  // совпадение найдено
        {
        }
        else if (fail_regex_com == REG_NOMATCH) // совпадение не найдено
            ;                                   // пропускаем, едем дальше
        else                                    // ошибка
            fprintf(stderr, "Error of execution of regular expression \"%s\" compilation!\n", patterns_data->templates[i]);

    }

    // Компиляция регулярного выражения
    
    ret = regcomp(&regex, pattern, REG_EXTENDED);
    if (ret) {
        char errbuf[256];
        regerror(ret, &regex, errbuf, sizeof(errbuf));
        printf("Ошибка компиляции regex: %s\n", errbuf);
        return 1;
    }

    size_t match_count = 10; // начальный размер массива
    regmatch_t* pmatch = malloc(match_count * sizeof(regmatch_t));
    if (!pmatch) {
        perror("malloc");
        regfree(&regex);
        return 1;
    }

    const char* p = string;
    while (1) {
        ret = regexec(&regex, p, match_count, pmatch, 0);
        if (ret == REG_NOMATCH) {
            break; // больше совпадений нет
        }
        else if (ret != 0) {
            char errbuf[256];
            regerror(ret, &regex, errbuf, sizeof(errbuf));
            printf("Ошибка regexec: %s\n", errbuf);
            break;
        }

        // Обработка совпадения
        for (size_t i = 0; i < match_count; i++) {
            if (pmatch[i].rm_so == -1)
                continue; // группа не захвачена
            printf("Найдено совпадение: '%.*s'\n",
                (int)(pmatch[i].rm_eo - pmatch[i].rm_so),
                p + pmatch[i].rm_so);
        }

        // Продолжаем поиск после текущего совпадения
        p += pmatch[0].rm_eo;

        // Если нужно искать все вхождения — можно увеличить массив при необходимости
        // или ограничиться текущим размером.
    }

    regfree(&reg_exp);
    free(matches);
   

          for (int i = 0; i < pattern->number; i++) {
        regex_t regex;
        regmatch_t match;
        int compile_flag = flags->i ? REG_ICASE : 0;
        if (regcomp(&regex, pattern->string[i], compile_flag) == 0) {
          char *ptr = search_string;
          while (regexec(&regex, ptr, 1, &match, 0) == 0) {
            int len = match.rm_eo - match.rm_so;
            char *matched_part = malloc(len + 1);
            if (matched_part) {
              strncpy(matched_part, ptr + match.rm_so, len);
              matched_part[len] = '\0';

              char prefix[1024] = {0};
              if (!flags->h && filename->number > 1) {
                if (flags->n) {
                  snprintf(prefix, sizeof(prefix), "%s:%d",
                           filename->string[number], string_counter);
                } else {
                  snprintf(prefix, sizeof(prefix), "%s",
                           filename->string[number]);
                }
              } else if (flags->n) {
                snprintf(prefix, sizeof(prefix), "%d", string_counter);
              }

              normalize_and_print(matched_part, prefix[0] ? prefix : NULL);
            }
            free(matched_part);
            ptr += match.rm_eo;
            line_has_match = 1;
          }
          regfree(&regex);
        }
      }
    } 
}
*/