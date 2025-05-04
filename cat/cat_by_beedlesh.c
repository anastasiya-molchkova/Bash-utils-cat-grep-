#include <stdio.h>
#include <string.h>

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

/*
void change_symbol(char* init_symbol, char new_symbol)
{
    init symbol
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
    for (size_t j = 1; j < args_len; j++)
    {
        switch (str_opt[j])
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
                unknown_symbol = str_opt[j];
                printf("unexpected symbol in options! \n");
                break;
        }
    }
    return unknown_symbol;
}

void GetOptions(int argc, char **argv, int* start_file_index, Options* option)
{
    ClearOptions(option);
    for (int i = 1; i < argc; i++)
    {
        if (argv[i][0] == '-' && argv[i][1] == '-')
        {
            if (strcmp(argv[i], "--number") == 0)
                option->n = 'y';
            if (strcmp(argv[i], "--number-nonblank") == 0)
                option->b = 'y';
            if (strcmp(argv[i], "--squeeze-blank") == 0)
                option->s = 'y';
        }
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

int main(int argc, char **argv)
{
    //char file_name[256];
    int start_file_index = 1;
    Options opt;
    GetOptions(argc, argv, &start_file_index, &opt);
    PrintOptions(&opt);
    for (int i = start_file_index; i < argc; i++)
        print_file(argv[i]);
    
    //printf("argc =  %d\n", argc);
    //scanf("%s", file_name);
    
    //print_file(file_name);
    //print_with_numeration(file_name);
    //print_with_numeration_not_empty(file_name);
    //print_with_compression(file_name);
    
    /*
    FILE *f = fopen("data-samples/f3.txt", "a");
    for (int i = 0; i < 256; i++)
        fprintf(f, "%d %c\n", i, i);
    printf("DONE\n");
    fclose(f);
     */
    return 0;
}
