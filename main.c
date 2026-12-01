#include <stdio.h>
#include <unistd.h>
#include <ctype.h>

#include "debug.h"

void process_file(FILE *fp, char *filename, long *out_bytes, long *out_lines, long *out_words, long *out_chars, int c_flag, int l_flag, int w_flag, int m_flag, int L_flag) {
    long bytes = 0;
    long lines = 0;
    long words = 0;
    long characters = 0;
    long current_line_length = 0;
    long max_line_length = 0;
    int in_word = 0;

    int ch;

    while ((ch = fgetc(fp)) != EOF) {
        bytes++;
        characters++;

        if (ch == NL) {
            lines++;

            if (current_line_length > max_line_length) {
                max_line_length = current_line_length;
            }
            current_line_length = 0;
        } else {
            current_line_length++;
        }

        if (isspace(ch)) {
            in_word = 0;
        } else {
            if (!in_word) {
                words++;
                in_word = 1;
            }
        }
    }

    // Handle final line with no trailing newline
    if (current_line_length > 0) {
        lines++;
        if (current_line_length > max_line_length) {
            max_line_length = current_line_length;
        }
    }

    printf("Filename: %s\n", filename);

    if (c_flag) printf("Byte count: %ld\n", bytes);
    if (l_flag) printf("Line count: %ld\n", lines);
    if (w_flag) printf("Word count: %ld\n", words);
    if (m_flag) printf("Character count: %ld\n", characters);
    if (L_flag) printf("Max line length: %ld\n", max_line_length);

    printf("--------------------------------------------------------------\n");

    *out_bytes = bytes;
    *out_lines = lines;
    *out_words = words;
    *out_chars = characters;
}

int main(int argc, char **argv) {

    int opt;

    int c_flag = 0;
    int l_flag = 0;
    int w_flag = 0;
    int m_flag = 0;
    int L_flag = 0;

    while ((opt = getopt(argc, argv, "clwmL")) != -1) {
        switch(opt) {
            case 'c':
                debug("Bytes set");
                c_flag = 1;
                break;
            case 'l':
                debug("Lines set");
                l_flag = 1;
                break;
            case 'w':
                debug("Words set");
                w_flag = 1;
                break;
            case 'm':
                debug("Characters set");
                m_flag = 1;
                break;
            case 'L':
                debug("Max line length set");
                L_flag = 1;
                break;
            default:
                fprintf(stderr, "Usage: %s [-c] [-l] [-w] [-m] [-L] [file...]\n", argv[0]);
                return 1;
            }
    }

    if (c_flag + l_flag + w_flag + m_flag + L_flag == 0) {
        debug("No flags set, defaulting to lines, words, and bytes");
        l_flag = 1;
        w_flag = 1;
        c_flag = 1;
    }

    int num_files = argc - optind;
    int has_stdin = (num_files == 0);
    int multiple_files = (num_files + has_stdin) > 1;

    long total_bytes = 0;
    long total_lines = 0;
    long total_words = 0;
    long total_characters = 0;

    if (has_stdin) {
        debug("Reading from stdin");
        long b, l, w, c;
        process_file(stdin, "stdin", &b, &l, &w, &c, c_flag, l_flag, w_flag, m_flag, L_flag);
        total_bytes += b;
        total_lines += l;
        total_words += w;
        total_characters += c;
    }

    FILE *fp;

    for (int i = optind; i < argc; i++) {
        fp = fopen(argv[i], "r");
        if (!fp) {
            perror(argv[i]);
            continue;
        }

        long b, l, w, c;
        process_file(fp, argv[i], &b, &l, &w, &c, c_flag, l_flag, w_flag, m_flag, L_flag);
        total_bytes += b;
        total_lines += l;
        total_words += w;
        total_characters += c;
        fclose(fp);
    }

    if (multiple_files) {
        printf("Total:\n");
        if (c_flag) printf("Byte count: %ld\n", total_bytes);
        if (l_flag) printf("Line count: %ld\n", total_lines);
        if (w_flag) printf("Word count: %ld\n", total_words);
        if (m_flag) printf("Character count: %ld\n", total_characters);
    }

    return 0;
}