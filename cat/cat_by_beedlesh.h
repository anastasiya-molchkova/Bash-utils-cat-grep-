#ifndef CAT_BY_BEEDLESH_H
#define CAT_BY_BEEDLESH_H

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  bool n;  // нумерует строки
  bool b;  // нумерует непустые строки
  bool T;  // заменяет Tab на ^I
  bool E;  // показывает конец строки как $
  bool v;  // отображает непечатаемые символы (Control characters print as ‘^X’
           // for control-X; the delete character (octal 0177) prints as ‘^?’.
           // Non-ASCII characters (with the high bit set) are printed as ‘M-’
           // (for meta) followed by the character for the low 7 bits)
  bool s;  // сжимает несколько подряд идущих пустых строк до одной
} Options;

void GetOptions(int argc, char** argv, int* start_file_index, Options* option);
void ClearOptions(Options* option);
void FillOptionsForGNU(char* command, Options* option);
bool FillOptionsByLetters(char* str_opt, Options* option);
void PrintOptions(Options* option);

void PrintWithOptions(char* filename, const Options* const option);
void PrintSymbol(const int symbol, const Options* const option);
void FlagsEbnExecution(const Options* const option, int* row_number,
                       int prvs_symbol, int cur_symbol);
bool IsControlSymbol(const int ch);

#endif