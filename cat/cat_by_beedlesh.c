#include "cat_by_beedlesh.h"

int main(int argc, char** argv)
{
    int start_file_index = 1;
    Options opt;
    GetOptions(argc, argv, &start_file_index, &opt);
    if (start_file_index > 0)
        for (int i = start_file_index; i < argc; i++)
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
        if (argv[i][0] != '-')
        {
            *start_file_index = i;
            break;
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
bool IsControlSymbol(const char ch)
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
        char symbol = fgetc(file_to_read);
        char next_symbol = fgetc(file_to_read);
        const char new_line = '\n';

        int row_number = 1;
        // до печати первого символа печатаем номер строки, если нужно
        if (option->n || ((option->b) && (symbol != new_line)))
        {
            printf("%6d\t", row_number);
            row_number++;
        }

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
            symbol = next_symbol;
            next_symbol = fgetc(file_to_read);
        }
        fclose(file_to_read);
    }
    else
        printf("No such file %s\n", filename);
}

// печатает переданный символ в соответствии с выставленными флагами опций
void PrintSymbol(char symbol, const Options* const option)
{
    const char tab = '\t';
    const char del = 127;
    const char max_nonprnt = 159;
    const char shift_control = 64;
    const char last_ascii_symbol = 255;

    if ((symbol == tab) && (option->T))
    {
        printf("^I");
        return;
    }
    char modified_symbol = symbol;
    if (option->v)
    {
        if (IsControlSymbol(symbol))
        {
            printf("^");
            modified_symbol += shift_control;
        }
        else if ((symbol >= del) && (symbol <= max_nonprnt))
        {
            printf("M-^");
            modified_symbol -= shift_control;
        }
        else if ((symbol > max_nonprnt) && (symbol < last_ascii_symbol))
        {
            printf("M-");
            modified_symbol -= (2*shift_control);
        }
        else if (symbol == last_ascii_symbol)
        {
            printf("M-^");
            modified_symbol = '?';
        }
    }
    putc(modified_symbol, stdout);
}

// символ для печати - '\n', функция учитывает все опции для печати и правильно печатает все идущие за ним пустые строки
void NewLineExecution(const Options* const option, int* row_number, FILE* file_to_read, int* position)
{
    const char new_line = '\n';

    // печатаем символ конца строки, если нужно
    if (option->E)
        putc('$', stdout);
    putc(new_line, stdout);

    fseek(file_to_read, *position, SEEK_SET);
    char next_symbol = fgetc(file_to_read);

    // печатаем номер строки, если нужно
    if (option->n || ((option->b) && (next_symbol != new_line)))
    {
        printf("%6d\t", *row_number);
        (*row_number)++;
    }

    if (next_symbol == new_line)
    {
        do
        {
            if (option->E)
            {
                if (option->n)
                {
                    printf("$\n%6d\t", *row_number);
                    (*row_number)++;
                }
                if (option->b)
                    printf("      \t$\n");
                if (!(option->n) && !(option->b))
                    printf("$\n");
            }
            next_symbol = fgetc(file_to_read);
        } while ((next_symbol == new_line) && !(option->s));
        *position = ftell(file_to_read);
    }
}