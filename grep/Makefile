CFLAGS = -Wall -Wextra -Werror -std=c11
SOURCES = grep_by_beedlesh.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = s21_grep

all: clean s21_grep

s21_grep: $(OBJECTS)
	gcc $(CFLAGS) $(OBJECTS) -o $(TARGET)
	
.c.o:
	gcc $(CFLAGS) -c $< -o $@

rebuild: clean all

clean:
	rm -rf $(OBJECTS) $(TARGET)

clang:
	cp ../../materials/linters/.clang-format .
	clang-format -n *.c *.h
	clang-format -i *.c *.h
	rm ./.clang-format

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem *.h
	cppcheck --enable=all --suppress=missingIncludeSystem *.c

test: rebuild
	bash grep_tests.sh
