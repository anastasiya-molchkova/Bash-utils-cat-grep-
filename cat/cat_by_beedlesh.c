#include <stdio.h>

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

//int main(int argc, char **argv)
int main()
{
    char file_name[256];
    scanf("%s", file_name);
    //print_file(file_name);
    //print_with_numeration(file_name);
    //print_with_numeration_not_empty(file_name);
    print_with_compression(file_name);
    return 0;
}
