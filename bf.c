#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define SIZE 1024

typedef struct {
        size_t count;
        size_t capacity;
        char *word;
} Source;

char Tape[SIZE] = {0};

void read_file_into_source(Source *source, FILE *fp)
{
        char current;
        size_t column, row, count;
        while ((current = getc(fp)) != EOF) {
                if (source->count >= source->capacity) {
                        if (source->capacity == 0) source->capacity = 1024;
                        else source->capacity *= 2;
                        source->word = realloc(source->word, source->capacity * 2);
                }
                source->word[source->count] = current;
                source->count++;
        }
        return;
}

int main(int argc, char **argv)
{
        FILE *fp = fopen("source.bf", "r");
        Source source = {0};
        int dataPointer = 0;
        int tapePointer = 0;
        read_file_into_source(&source, fp);
        fclose(fp);
        while (dataPointer < source.count && dataPointer >= 0 && tapePointer >= 0 && tapePointer < SIZE) {
                switch (source.word[dataPointer]) {
                case '<':
                        tapePointer--;
                        break;
                case '>':
                        tapePointer++;
                        break;
                case '+':
                        Tape[tapePointer]++;
                        break;
                case '-':
                        Tape[tapePointer]--;
                        break;
                case ',':
                        Tape[tapePointer] = getchar();
                        break;
                case '.':
                        putchar(Tape[tapePointer]);
                        break;
                case '[':
                        if (Tape[tapePointer] == 0) {
                                int nest = 1;
                                while (nest != 0) {
                                        dataPointer++;
                                        if (source.word[dataPointer] == ']') {
                                                nest--;
                                        } else if (source.word[dataPointer] == '[') {
                                                nest++;
                                        }
                                }
                        }
                        break;
                case ']':
                        if (Tape[tapePointer] != 0) {
                                int nest = 1;
                                while (nest > 0) {
                                        dataPointer--;
                                        if (source.word[dataPointer] == '[') {
                                                nest--;
                                        } else if (source.word[dataPointer] == ']') {
                                                nest++;
                                        }
                                }
                        }
                        break;
                }
                dataPointer++;
        }
        return 0;
}
