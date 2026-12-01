# C Word Count Utility

A command-line utility written in C that replicates core functionality of the Unix `wc` (word count) command. It processes text files or standard input and calculates various text statistics, including byte count, line count, word count, character count, and maximum line length.

## Features

- **Byte Count (`-c`):** Counts the total number of bytes in a file.
- **Line Count (`-l`):** Counts the number of lines.
- **Word Count (`-w`):** Counts the number of words, using whitespace to identify word boundaries.
- **Character Count (`-m`):** Counts the number of characters.
- **Maximum Line Length (`-L`):** Determines the length of the longest line.
- **Standard Input Support:** Accepts input through stdin when no file arguments are provided.
- **Multiple File Support:** Processes multiple files and calculates aggregate totals.

When no options are specified, the program defaults to displaying byte, line, and word counts.

## Requirements

- GCC or another compatible C compiler
- GNU Make
- Unix-like environment (Linux, macOS, or WSL)

## Building

Clone the repository:

```bash
git clone https://github.com/[YOUR-USERNAME]/word-count.git
cd c-word-count
```

Compile the program using Make:

```bash
make
```

This generates the executable `main` (or `main.exe` on Windows).

### Debug Build

To compile with debugging information and enabled debug logging:

```bash
make debug
```

### Clean Build Files

Remove the generated executable:

```bash
make clean
```

## Usage

```bash
./main [options] [file...]
```

### Available Options

| Option | Description |
|:---:|---|
| `-c` | Display byte count |
| `-l` | Display line count |
| `-w` | Display word count |
| `-m` | Display character count |
| `-L` | Display maximum line length |

### Examples

Count lines, words, and bytes (default behavior):

```bash
./main sample.txt
```

Display only the number of lines:

```bash
./main -l sample.txt
```

Display multiple statistics:

```bash
./main -l -w -c sample.txt
```

Process multiple files:

```bash
./main -l -w file1.txt file2.txt
```

Read from standard input:

```bash
echo "Hello World" | ./main
```

## Implementation Details

- Uses `getopt()` to parse command-line options.
- Uses `fgetc()` to process input one character at a time.
- Uses `isspace()` to identify whitespace and determine word boundaries.
- Tracks individual file statistics and maintains aggregate totals when processing multiple files.
- Handles files that do not end with a trailing newline when calculating line counts.
- Uses a Makefile to simplify compilation and provide separate debug and clean targets.
