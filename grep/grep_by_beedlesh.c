#include "grep_by_beedlesh.h"

int main(int argc, char** argv) {
  GrepOptions opt;  // массив длинных опций для функции getopt_long
  PatternsArray* patterns = PatternsArrayInit();

  if (argc > 1) {
    GetOptions(argc, argv, &opt, patterns);
    OptionsPrioritization(&opt);
    GrepWork(argc, argv, &opt, patterns);
  }

  ClearMemoryForPatternsArray(patterns);

  return 0;
}

/*____________________________________________________________________________________________*/
// РЕАЛИЗАЦИЯ ЛОГИКИ ДИНАМИЧЕСКОГО МАССИВА ШАБЛОНОВ

PatternsArray* PatternsArrayInit() {
  PatternsArray* sample = (PatternsArray*)calloc(1, sizeof(PatternsArray));
  sample->actual_size = 0;
  sample->templates = NULL;
  return sample;
}

// void PrintPatterns(PatternsArray* data)
// {
//     printf("Patterns structure:\n");
//     printf("actual size: %d\n", data->actual_size);
//     if (!data->templates)
//         printf("templates list is empty, NULL pointer\n");
//     else for (int i = 0; i < data->actual_size; i++)
//         printf("\"%s\" ", data->templates[i]);
//     printf("\n");
// }

void AddPatternToArray(PatternsArray* data, char* pattern) {
  size_t len = strlen(pattern) + 1;

  data->templates =
      realloc(data->templates, (data->actual_size + 1) * sizeof(char*));
  data->templates[data->actual_size] = (char*)calloc(len, sizeof(char));
  strcpy(data->templates[data->actual_size], pattern);
  data->templates[data->actual_size][len - 1] = '\0';
  ++(data->actual_size);
}

void ClearMemoryForPatternsArray(PatternsArray* data) {
  for (int i = 0; i < data->actual_size; i++) free(data->templates[i]);
  free(data->templates);
  data->actual_size = 0;
  free(data);
}

void GetPatternsFromFile(PatternsArray* data, const char* filename) {
  FILE* file_with_patterns = fopen(filename, "r");
  if (file_with_patterns == NULL)
    fprintf(stderr, "grep: %s: No such file or directory\n", filename);
  else {
    const int max_string_size = 256;
    char pattern_string[max_string_size];
    while (fgets(pattern_string, max_string_size, file_with_patterns) != NULL) {
      int end_ind = strcspn(pattern_string, "\n\0");
      if (end_ind == max_string_size)
        // не нашли завершающих строку символов
        fprintf(stderr,
                "Too long pattern in the file %s, max template size is %d\n",
                filename, max_string_size);
      else {
        if (pattern_string[0] != '\n') pattern_string[end_ind] = '\0';
        if (strlen(pattern_string) > 0) AddPatternToArray(data, pattern_string);
      }
    }
    fclose(file_with_patterns);
  }
}

/*____________________________________________________________________________________________*/
// РАЗБИРАЕМСЯ С ФЛАГАМИ grep:

// обнуляет все флаги опций
void ClearOptions(GrepOptions* option) {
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
int GetOptions(int argc, char** argv, GrepOptions* options,
               PatternsArray* patterns_data) {
  ClearOptions(options);
  int opt_ind = -1;  // индекс опции в массиве длинных аргументов, нужен его
                     // адрес для функции getopt
  int current_opt =
      getopt_long(argc, argv, letter_options, long_options, &opt_ind);

  // перебираем все найденные флаги
  while (current_opt != -1) {
    switch (current_opt) {
      case 'e':
        options->regular_expression = true;
        AddPatternToArray(patterns_data, optarg);
        break;
      case 'i':
        options->ignore_case = true;  // REG_ICASE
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
    current_opt =
        getopt_long(argc, argv, letter_options, long_options, &opt_ind);
  }
  if (patterns_data->actual_size == 0)  // ни одного шаблона не добавили
  {
    AddPatternToArray(patterns_data, argv[optind]);
    optind++;
  }
  return optind;
}

// вспомогательная функция, выводит на экран переданную структуру опций
// void PrintOptions(GrepOptions* options)
// {
//     printf("\n\nOptions:\n");
//     printf("e: %c\n", (options->regular_expression) ? 'y' : 'n');
//     printf("i: %c\n", (options->ignore_case) ? 'y' : 'n');
//     printf("v: %c\n", (options->invert_match) ? 'y' : 'n');
//     printf("c: %c\n", (options->count) ? 'y' : 'n');
//     printf("l: %c\n", (options->list_files) ? 'y' : 'n');
//     printf("n: %c\n", (options->print_line_number) ? 'y' : 'n');
//     printf("h: %c\n", (options->suppress_filename_headers) ? 'y' : 'n');
//     printf("s: %c\n", (options->suppress_error_messages) ? 'y' : 'n');
//     printf("f: %c\n", (options->file_with_patterns) ? 'y' : 'n');
//     printf("o: %c\n", (options->only_matching) ? 'y' : 'n');
// }

// некоторые опции выключают другие, чем меньше опций - тем легче
void OptionsPrioritization(GrepOptions* options) {
  if (options->invert_match) options->only_matching = false;
  if (options->count) {
    options->only_matching = false;
    options->print_line_number = false;
  }
  if (options->list_files) {
    options->only_matching = false;
    options->print_line_number = false;
    options->suppress_filename_headers = false;
    options->count = false;  // на Mac не так, сначала выводит кол-во файлов
  }
}

/*____________________________________________________________________________________________*/
// РЕАЛИЗАЦИЯ ОСНОВНОГО АЛГОРИТМА grep:

void GrepWork(int argc, char** argv, GrepOptions* options,
              PatternsArray* patterns_data) {
  // цикл по аргументам-файлам
  for (int i = optind; i < argc; i++) {
    char* filename = argv[i];
    FILE* file_for_check;
    file_for_check = fopen(filename, "r");
    if ((file_for_check == NULL) && !options->suppress_error_messages)
      fprintf(stderr, "grep: %s: No such file or directory\n", filename);
    else if (file_for_check != NULL) {
      fclose(file_for_check);
      PrintFileWithOptions(filename, options, patterns_data,
                           (argc - optind) > 1);
    }
  }
}

void PrintFileWithOptions(const char* filename, GrepOptions* options,
                          PatternsArray* patterns_data, bool many_files) {
  FILE* file_to_print;
  file_to_print =
      fopen(filename,
            "r");  // файл точно откроется, это обработано в вызывающей функции

  int line_number = 0;
  int matched_lines_counter = 0;

  const int max_size = 1024;
  char line[max_size];
  bool print_header = true;

  while (fgets(line, max_size, file_to_print) !=
         NULL)  // цикл по строкам из открытого файла
  {
    ++line_number;
    bool line_with_matches =
        FoundMatches(line, patterns_data, options->ignore_case);
    if (line_with_matches) ++matched_lines_counter;
    bool print_line = (line_with_matches && !options->invert_match) ||
                      (!line_with_matches && options->invert_match);
    if (print_line) {
      char* header = NULL;
      if (print_header)  //  по умолчанию true
        header = PrintHeader(options, filename, line_number, many_files);
      if (options->only_matching) {
        ShowOnlyMatches(line, patterns_data, options->ignore_case, header);
        print_line = false;
      } else if (options->list_files || options->count) {
        print_line = false;
        print_header = false;
      }
      if (print_line) {
        printf("%s", line);
        if (line[strlen(line) - 1] != '\n') putc('\n', stdout);
      }
      free(header);
    }
  }
  if (options->count) {  // обработка флага c в зависимости от флага v
    int count = (options->invert_match) ? (line_number - matched_lines_counter)
                                        : matched_lines_counter;
    if (count == 0) {
      char* header = PrintHeader(options, filename, line_number, many_files);
      free(header);
    }
    printf("%d\n", count);
  }

  fclose(file_to_print);
}

// печать префикса к строке. обработка флагов l, h, n
char* PrintHeader(GrepOptions* options, const char* filename, int line_number,
                  bool many_files) {
  size_t header_len = 256;
  if (header_len <= strlen(filename)) header_len += strlen(filename);
  char* result_header = (char*)calloc(header_len, sizeof(char));

  if (options->list_files) {
    strcpy(result_header, filename);
    strcat(result_header, "\n\0");
    // флаг l отключает флаг n, поэтому на этом всё
  } else {
    if (many_files && !options->suppress_filename_headers) {
      strcpy(result_header, filename);
      strcat(result_header, ":\0");
    }
    if (options->print_line_number) {
      snprintf(result_header + strlen(result_header),
               sizeof(result_header) - strlen(result_header), "%d",
               line_number);
      strcat(result_header, ":\0");
    }
  }
  printf("%s", result_header);
  return result_header;
}

/*____________________________________________________________________________________________*/
// РЕАЛИЗАЦИЯ ОБРАБОТКИ РЕГУЛЯРНЫХ ВЫРАЖЕНИЙ:

// ищет в строке хоть одно совпадение по шаблонам, возвращает true, если найдено
bool FoundMatches(char* string, PatternsArray* patterns_data,
                  bool ignore_case) {
  bool match_found = false;
  regex_t reg_exp;  // переменная для хранения скомпилированного регулярного
                    // выражения

  // цикл по шаблонам
  for (int i = 0; (i < patterns_data->actual_size) && !match_found; i++) {
    int reg_comp_res = regcomp(&reg_exp, patterns_data->templates[i],
                               ignore_case ? REG_ICASE : 0);

    if (reg_comp_res ==
        0)  // успешно скомпилировалось в настоящее регулярное выражение
    {
      // Проверка строки на совпадение
      int fail_in_match_search = regexec(&reg_exp, string, 0, NULL, 0);
      if (!fail_in_match_search)  // найдено совпадение
        match_found = true;
      else if (fail_in_match_search ==
               REG_NOMATCH)  // нет совпадений с этим шаблоном
        ;   // на нет и суда нет, едем дальше
      else  // ошибка при обработке
        fprintf(stderr,
                "Error of regular expression \"%s\" execution in a matches "
                "search!\n",
                patterns_data->templates[i]);
    } else  // ошибка компиляции
      fprintf(stderr, "Error of regular expression \"%s\" compilation!\n",
              patterns_data->templates[i]);
    regfree(&reg_exp);
  }

  return match_found;
}

// обработка флага -o. Если есть этот флаг, то точно нет флагов l, c, v. Ищет в
// строке все совпадения по всем шаблонам
void ShowOnlyMatches(char* string, PatternsArray* patterns_data,
                     bool ignore_case, const char* const header) {
  // создаем из всех полученных шаблонов один большой:
  int mega_pattern_len = 0;
  for (int i = 0; i < patterns_data->actual_size; i++)
    mega_pattern_len += strlen(patterns_data->templates[i]);
  mega_pattern_len += patterns_data->actual_size;
  char mega_pattern[mega_pattern_len - 1];
  mega_pattern[0] = 0;
  for (int i = 0; i < patterns_data->actual_size; i++) {
    if (i) strcat(mega_pattern, "|");
    strcat(mega_pattern, patterns_data->templates[i]);
  }

  // превращаем шаблон в скомпилированное регулярное выражение:
  regex_t reg_exp;  // переменная для хранения скомпилированного регулярного
                    // выражения
  regmatch_t
      matches;  // массив для хранения совпадений (включая всю строку и группы)
  int comp_flags = REG_EXTENDED | (ignore_case ? REG_ICASE : 0);
  int reg_comp_res = regcomp(&reg_exp, mega_pattern, comp_flags);
  if (reg_comp_res ==
      0)  // успешно скомпилировалось в настоящее регулярное выражение
  {
    // ищем очередное совпадение:
    int reg_exec_res = regexec(&reg_exp, string, 1, &matches, 0);
    bool print_header = false;
    while (reg_exec_res == 0)  // нашлось совпадение
    {
      if (print_header)
        printf("%s", header);
      else
        print_header = true;
      int match_len = matches.rm_eo - matches.rm_so;
      printf(
          "%.*s\n", match_len,
          string +
              matches.rm_so);  // такая конструкция печатает заданное количество
                               // символов начиная с заданной позиции в строке
      string += matches.rm_eo;
      reg_exec_res = regexec(&reg_exp, string, 1, &matches, 0);
    }
  } else if (reg_comp_res == REG_NOMATCH)  // нет совпадений с этим шаблоном
    ;
  else  // ошибка компиляции
    fprintf(stderr, "Error of regular expression \"%s\" compilation!\n",
            mega_pattern);

  regfree(&reg_exp);
}