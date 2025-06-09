#include "cat_by_beedlesh.h"

int main(int argc, char** argv)
{
    int start_file_index = 1;
    Options opt;
    GetOptions(argc, argv, &start_file_index, &opt);
    if (opt.n && opt.b) opt.n = false;
    if (start_file_index > 0)
        for (int i = start_file_index; i < argc; i++)
            if (argv[i][0] != '-')   // файл
                PrintWithOptions(argv[i], &opt);
    return 0;
}

// обнуляет все флаги опций
void ClearOptions(Options* option)
{
    option->n = false;
    option->b = false;
    option->T = false;
    option->E = false;
    option->v = false;
    option->s = false;
}

// по переданной строке str_opt заполняет флаги опций по буквам из этой строки
// возвращает истину, если все буквенные аргументы соответствуют опциям и ложь - если не может обработать какой-то символ
bool FillOptionsByLetters(char* str_opt, Options* option)
{
    size_t args_len = strlen(str_opt);
    bool incorrect_option = false;
    for (size_t i = 1; i < args_len; i++)
    {
        switch (str_opt[i])
        {
        case 'n':
            option->n = true;
            break;
        case 'b':
            option->b = true;
            break;
        case 's':
            option->s = true;
            break;
        case 'E':
            option->E = true;
            break;
        case 'T':
            option->T = true;
            break;
        case 'v':
            option->v = true;
            break;
        case 'e':
            option->E = true;
            option->v = true;
            break;
        case 't':
            option->T = true;
            option->v = true;
            break;
        default:
            incorrect_option = true;
            printf("unexpected symbol in options! \n");
            break;
        }
    }
    return incorrect_option;
}

// по переданной строке, начинающейся с -- ставит соответствующие флаги опций
void FillOptionsForGNU(char* command, Options* option)
{
    if (strcmp(command, "--number") == 0)
        option->n = true;
    if (strcmp(command, "--number-nonblank") == 0)
        option->b = true;
    if (strcmp(command, "--squeeze-blank") == 0)
        option->s = true;
    if (strcmp(command, "--show-ends") == 0)
        option->E = true;
    if (strcmp(command, "--show-tabs") == 0)
        option->T = true;
    if (strcmp(command, "--show-nonprinting") == 0)
        option->v = true;
}

// по аргументам командной строки заполняет структуру опций для cat и индекс начала файлов в массиве аргументов
void GetOptions(int argc, char** argv, int* start_file_index, Options* option)
{
    ClearOptions(option);
    for (int i = 1; i < argc; i++)
    {
        if (argv[i][0] == '-' && argv[i][1] == '-') // строковый аргумент начинается с --
            FillOptionsForGNU(argv[i], option);
        if (argv[i][0] == '-' && argv[i][1] != '-') // строковый аргумент начинается с -
            if (FillOptionsByLetters(argv[i], option) != 0)
            {
                *start_file_index = -1;
                return;
            }
    }
}

// вспомогательная функция, выводит на экран переданную структуру опций
void PrintOptions(Options* option)
{
    printf("\n\nOptions:\n");
    printf("n: %c\n", (option->n) ? 'y' : 'n');
    printf("b: %c\n", (option->b) ? 'y' : 'n');
    printf("T: %c\n", (option->T) ? 'y' : 'n');
    printf("E: %c\n", (option->E) ? 'y' : 'n');
    printf("v: %c\n", (option->v) ? 'y' : 'n');
    printf("s: %c\n", (option->s) ? 'y' : 'n');
}

// возвращает истину, если переданный символ - управляющий
bool IsControlSymbol(const int ch)
{
    const char space = 32;
    if ((ch < space) && !((ch == '\n') || (ch == '\t')))
        return true;
    return false;
}

// выводит на экран файл в соответствии с выставленными флагами опций
void PrintWithOptions(char* filename, const Options* const option)
{
    FILE* file_to_read = fopen(filename, "r");
    if (file_to_read != NULL)
    {
        const int new_line = '\n';
        int symbol = new_line;

        int row_number = 1;

        while (symbol != EOF)
        {
            if (symbol == new_line)
            {
                int cur_position = ftell(file_to_read);
                NewLineExecution(option, &row_number, file_to_read, &cur_position);
                fseek(file_to_read, cur_position, SEEK_SET);  // SEEK_SET - начало файла
            }
            else
                PrintSymbol(symbol, option);
            symbol = fgetc(file_to_read);
        }
        fclose(file_to_read);
    }
    else
        printf("No such file %s\n", filename);
}

// печатает переданный символ в соответствии с выставленными флагами опций
void PrintSymbol(const int symbol, const Options* const option)
{
    const int tab = '\t';
    const int del = 127;
    const int max_nonprnt = 159;
    const int shift_control = 64;
    const int last_ascii_symbol = 255;

    if ((symbol == tab) && (option->T))
    {
        printf("^I");
        return;
    }
    else 
    {
        int modified_symbol = symbol;
        if (option->v)
        {
            if (IsControlSymbol(symbol))
            {
                printf("^");
                modified_symbol += shift_control;
            }
            else if (symbol == del)
            {
                printf("^");
                modified_symbol = '?';
            }
            else if ((symbol > del) && (symbol <= max_nonprnt))
            {
                printf("M-^");
                modified_symbol -= shift_control;
            }
            else if ((symbol > max_nonprnt) && (symbol < last_ascii_symbol))
            {
                printf("M-");
                modified_symbol -= (2*shift_control);
            }
            else if (symbol >= last_ascii_symbol)
            {
                printf("M-^");
                modified_symbol = '?';
            }
        }
        putc(modified_symbol, stdout);
    }
}

// символ для печати - '\n', функция учитывает все опции для печати и правильно печатает все идущие за ним пустые строки
void NewLineExecution(const Options* const option, int* row_number, FILE* file_to_read, int* position)
{
    const char new_line = '\n';
    fseek(file_to_read, *position, SEEK_SET);
    int symbol = fgetc(file_to_read);
    int printed_empty_rows = 0;
    bool should_print_next_line = (*position) || (symbol == new_line);
    int end_printed = 0;

    do
    {
        //printf("\n*position = %d     symbol = %d     printed_empty_rows = %d     should_print_next_line = %s\n", *position, symbol, printed_empty_rows, (should_print_next_line)? "true" : "false");
        if (option->s && (printed_empty_rows > 0)) 
                should_print_next_line = false;
        //printf("should_print_next_line = %s\n", (should_print_next_line)? "true" : "false");

        if (option->E && should_print_next_line && (!option->s || (end_printed < 2)))
        {
            if (!(*position) && option->b)
            {
                printf("      \t");
                //shift_printed = true;
                //printf("shift_printed = %s\tprinted_empty_rows = %d", (shift_printed)? "true" : "false", printed_empty_rows);
            }
            putc('$', stdout);
            ++end_printed;
            //printf("shift_printed = %s\tprinted_empty_rows = %d", (shift_printed)? "true" : "false", printed_empty_rows);
        }

        if (should_print_next_line && (*position))
        {
            putc(new_line, stdout);
            ++printed_empty_rows;
        }

        bool print_row_number = (option->n || (option->b && (symbol != new_line)));
        bool print_shift = (option->b && option->E && (symbol == new_line)) && (*position) && (!option->s || (printed_empty_rows == 0));
        //printf("print_row_number = %s     print_shift = %s\n", (print_row_number)? "true" : "false", (print_shift)? "true" : "false");
        if (print_row_number)
            {
                printf("%6d\t", *row_number);
                (*row_number)++;
            }
        else if (print_shift)
        {
            printf("      \t");
            //shift_printed = true;
        }
        symbol = fgetc(file_to_read);
        (*position)++;
    } while (symbol == new_line);

    *position = ftell(file_to_read) - 2;
}
