CFLAGS = -Wall -Wextra -Werror
SOURCES = cat_by_beedlesh.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = s21_cat

all: s21_cat

s21_cat: $(OBJECTS)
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
	bash cat_tests.sh
