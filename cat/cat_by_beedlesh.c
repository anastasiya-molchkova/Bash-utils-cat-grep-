#include <stdio.h>
#include <string.h>

/*
void print_file(char *filename)
{
    FILE *file_to_read = fopen(filename, "r");
    if (file_to_read != NULL)
    {
        char symbol = fgetc(file_to_read);
        while (symbol != EOF)
        {
            putc(symbol, stdout);
            symbol = fgetc(file_to_read);
        }
        fclose(file_to_read);
    }
    else
        printf("No such file %s\n", filename);
}

void print_with_numeration_not_empty(char *filename)
{
    FILE *file_to_read = fopen(filename, "r");
    if (file_to_read != NULL)
    {
        char symbol = fgetc(file_to_read);
        char next_symbol = fgetc(file_to_read);
        int row_number = 1;
        if ((symbol != EOF) && (next_symbol != '\n'))
        {
            printf("\t%d  ", row_number);
            row_number++;
        }
        while (symbol != EOF)
        {
            putc(symbol, stdout);
            if ((symbol == '\n') && (next_symbol != '\n'))
            {
                printf("\t%d  ", row_number);
                row_number++;
            }
            symbol = next_symbol;
            next_symbol = fgetc(file_to_read);
        }
        fclose(file_to_read);
    }
    else
        printf("No such file %s\n", filename);
}

void print_with_numeration(char *filename)
{
    FILE *file_to_read = fopen(filename, "r");
    if (file_to_read != NULL)
    {
        char symbol = fgetc(file_to_read);
        int row_number = 1;
        if (symbol != EOF)
        {
            printf("\t%d  ", row_number);
            row_number++;
        }
        while (symbol != EOF)
        {
            putc(symbol, stdout);
            if (symbol == '\n')
            {
                printf("\t%d  ", row_number);
                row_number++;
            }
            symbol = fgetc(file_to_read);
        }
        fclose(file_to_read);
    }
    else
        printf("No such file %s\n", filename);
}

void print_with_compression(char *filename)
{
    FILE *file_to_read = fopen(filename, "r");
    if (file_to_read != NULL)
    {
        char symbol = fgetc(file_to_read);
        char next_symbol = fgetc(file_to_read);
        while (symbol != EOF)
        {
            putc(symbol, stdout);
            if ((symbol == '\n') && (next_symbol == '\n'))
            {
                putc(symbol, stdout);
                while (symbol == '\n')
                {
                    symbol = next_symbol;
                    next_symbol = fgetc(file_to_read);
                }
            }
            else
            {
                symbol = next_symbol;
                next_symbol = fgetc(file_to_read);
            }
        }
        fclose(file_to_read);
    }
    else
        printf("No such file %s\n", filename);
}
 */

typedef struct
{
    char n;    // нумерует строки
    char b;    // нумерует непустые строки
    char T;    // заменяет Tab на ^I
    char E;    // показывает конец строки как $
    char v;    // отображает непечатаемые символы (Control characters print as ‘^X’ for control-X; the delete character (octal 0177) prints as ‘^?’.  Non-ASCII characters (with the high bit set) are printed as ‘M-’ (for meta) followed by the character for the low 7 bits)
    char s;    // сжимает несколько подряд идущих пустых строк до одной
} Options;

void ClearOptions(Options* option)
{
    option->n = 0;
    option->b = 0;
    option->T = 0;
    option->E = 0;
    option->v = 0;
    option->s = 0;
}

char FillOptionsByLetters(char *str_opt, Options* option)
{
    size_t args_len = strlen(str_opt);
    char unknown_symbol = 0;
    for (size_t i = 1; i < args_len; i++)
    {
        switch (str_opt[i])
        {
            case 'n':
                option->n = 'y';
                break;
            case 'b':
                option->b = 'y';
                break;
            case 's':
                option->s = 'y';
                break;
            case 'E':
                option->E = 'y';
                break;
            case 'T':
                option->T = 'y';
                break;
            case 'v':
                option->v = 'y';
                break;
            case 'e':
                option->E = 'y';
                option->v = 'y';
                break;
            case 't':
                option->T = 'y';
                option->v = 'y';
                break;
            default:
                unknown_symbol = str_opt[i];
                printf("unexpected symbol in options! \n");
                break;
        }
    }
    return unknown_symbol;
}

void FillOptionsForGNU(char* comand, Options* option)
{
    if (strcmp(comand, "--number") == 0)
        option->n = 'y';
    if (strcmp(comand, "--number-nonblank") == 0)
        option->b = 'y';
    if (strcmp(comand, "--squeeze-blank") == 0)
        option->s = 'y';
    if (strcmp(comand, "--show-ends") == 0)
        option->E = 'y';
    if (strcmp(comand, "--show-tabs") == 0)
        option->T = 'y';
    if (strcmp(comand, "--show-nonprinting") == 0)
        option->v = 'y';
}

void GetOptions(int argc, char **argv, int* start_file_index, Options* option)
{
    ClearOptions(option);
    for (int i = 1; i < argc; i++)
    {
        if (argv[i][0] == '-' && argv[i][1] == '-')
            FillOptionsForGNU(argv[i], option);
        if (argv[i][0] == '-' && argv[i][1] != '-')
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

void PrintOptions(Options* option)
{
    printf("\n\nOptions:\n");
    printf("n: %c\n", (option->n)?'y':'n');
    printf("b: %c\n", (option->b)?'y':'n');
    printf("T: %c\n", (option->T)?'y':'n');
    printf("E: %c\n", (option->E)?'y':'n');
    printf("v: %c\n", (option->v)?'y':'n');
    printf("s: %c\n", (option->s)?'y':'n');
}

int IsControlSymbol(const char ch)
{
    const char space = 32;
    const char del = 127;
    if (((ch < space) && !((ch == '\n') || (ch == '\t') || (ch == '\v') || (ch == '\r'))) || (ch == del))
        return 1;
    return 0;
}

void PrintSymbol(char symbol, const Options* const option, int* row_number, const char next_symbol)
{
    const char tab = '\t';
    const char new_line = '\n';
    const char del = 127;
    const char max_nonprnt = 159;
    const char shift_control = 64;

    if (symbol == new_line)
    {
        if (option->E)
            putc('$', stdout);
        putc(symbol, stdout);
        if (option->n || (option->b && next_symbol != '\n'))
        {
            printf("%6d\t", *row_number);
            (*row_number)++;
        }
        return;
    }
    if ((symbol == tab) && (option->T))
    {
        printf("^I");
        return;
    }
    if (option->v)
    {
        if (IsControlSymbol(symbol))
        {
            printf("^");
            symbol += shift_control;
        }
        if ((symbol > del) && (symbol <= max_nonprnt))
        {
            printf("M-^");
            symbol -= shift_control;
        }
    }
    putc(symbol, stdout);
}

void PrintWithOptions(char* filename,  const Options* const option)
{
    FILE* file_to_read = fopen(filename, "r");
    if (file_to_read != NULL)
    {
        char symbol = fgetc(file_to_read);
        char next_symbol = fgetc(file_to_read);
        
        int row_number = 1;
        if (option->n || (option->b && symbol != '\n'))
        {
            printf("%6d\t", row_number);
            row_number++;
        }

        while (symbol != EOF)
        {
            if (option->s && symbol == '\n')
            {
                int blank_row_printed = 0;
                while (next_symbol == '\n')
                {
                    if (!blank_row_printed)
                    {
                        if (option->E)
                            printf("$\n      \t");
                        blank_row_printed = 1;
                    }
                    next_symbol = fgetc(file_to_read);
                }
            }
            PrintSymbol(symbol, option, &row_number, next_symbol);
            symbol = next_symbol;
            next_symbol = fgetc(file_to_read);
        }
        fclose(file_to_read);
    }
    else
        printf("No such file %s\n", filename);
}

int main(int argc, char **argv)
{
    //char file_name[256];
    int start_file_index = 1;
    Options opt;
    GetOptions(argc, argv, &start_file_index, &opt);
    //PrintOptions(&opt);
    if (start_file_index > 0)
        for (int i = start_file_index; i < argc; i++)
            PrintWithOptions(argv[i], &opt);
    
    return 0;
}
