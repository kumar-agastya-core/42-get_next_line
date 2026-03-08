*This project has been created as part of the 42 curriculum by kkumar.*

# Get Next Line

## Description
This project focuses on programming a function that returns a single line read from a file descriptor. The primary educational goal of this activity is to introduce and solidify the concept of static variables in C programming. By repeatedly calling this function, a program can read a text file one line at a time until the end of the file is reached. It handles dynamic memory allocation and strictly manages memory to avoid leaks.

## Instructions
**Compilation:**
Because the function must read files dynamically, it must be compiled with a specific buffer size defined at compile time. 

You will compile the project using the `cc` compiler, the standard strict flags (`-Wall -Wextra -Werror`), and the `-D BUFFER_SIZE=n` flag.

Example compilation command for testing:
`cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c`

**Execution:**
To use this function, include `"get_next_line.h"` in your C files. You must create your own `main.c` file that opens a target file (or uses standard input `0`) and loops `get_next_line(fd)`. Ensure you `free()` the string returned by `get_next_line` after use to prevent memory leaks.

## Resources
* **System Calls & Libc:** Standard Linux manual pages were referenced for `read` (man 2 read), `malloc` (man 3 malloc), and `free` (man 3 free).
* **AI Usage:** AI (Gemini) was used strictly as a debugging and formatting assistant. It helped analyze Francinette tester timeouts (explaining the O(N²) time complexity bottleneck of `ft_strjoin` loops) and was used to format this README to comply with the Version 14.2 subject requirements. No AI was used to write the core logic, memory management, or algorithm.

---

## Algorithm Explanation & Detailed Notes

This section explains in detail how the Get Next Line algorithm works. It covers all three files used in the mandatory part of the project. Every function and every important line of code is explained to demonstrate full understanding of the implementation.

The algorithm relies on a **static variable** to retain data read from the file descriptor across multiple function calls. Since `read()` grabs chunks of data based on `BUFFER_SIZE`, a chunk might contain multiple lines, or only a fraction of a line. The static variable acts as an accumulator (a "store") that holds this leftover data until a complete line (ending in `\n`) can be extracted.

### 1. `get_next_line.h`
This is the header file. It declares the main function, helper functions, and sets up safeguards.

* **Header Guards (`#ifndef`, `#define`):** Prevents the compiler from processing the file multiple times, avoiding redefinition errors.
* **Libraries:** Includes `<unistd.h>` for `read()` and `<stdlib.h>` for `malloc()` and `free()`.
* **BUFFER_SIZE Fallback:** If the user forgets to compile with `-D BUFFER_SIZE`, it safely defaults it to 42 so the program still runs.
* **Prototypes:** Declares `get_next_line` and the four utility functions.

### 2. `get_next_line_utils.c`
Since external libraries (like `libft`) are forbidden, this file contains necessary custom string manipulation tools.

* **`ft_strlen`:** Calculates string length. Safely returns `0` if passed a `NULL` pointer to prevent segfaults.
* **`ft_strchr`:** Scans a string for a specific character (like `\n`). It returns a pointer to the first occurrence, allowing the main logic to know exactly where a line ends.
* **`ft_substr`:** Extracts a portion of a string into a freshly `malloc`'d string. It carefully checks bounds to ensure it doesn't read past the end of the original string.
* **`ft_strjoin`:** Concatenates two strings (`s1` and `s2`). **Crucial detail:** It automatically calls `free(s1)` at the end. This is a deliberate design choice so that when the static `store` is updated with a new read buffer, the old `store` is cleanly freed in one step, preventing memory leaks.

### 3. `get_next_line.c`
This file contains the core logic, split into modular, norm-compliant helper functions.

**`read_and_store(int fd, char *store)`**
Responsible for pulling data from the file descriptor until a newline is found or the file ends.
1. Allocates a temporary buffer of `BUFFER_SIZE + 1`.
2. Enters a `while` loop that runs as long as `ft_strchr(store, '\n')` is false and `read` keeps finding bytes.
3. Calls `read(fd, buf, BUFFER_SIZE)`. If `read` returns `-1` (error), it immediately frees the buffer and the static `store` to prevent leaks, returning `NULL`.
4. Null-terminates the buffer (`buf[bytes] = '\0'`).
5. Appends the buffer to the static `store` using `ft_strjoin`.
6. Frees the temporary buffer and returns the updated `store`.

**`extract_line(char *store)`**
Responsible for parsing the `store` to pull out the exact line to return to the user.
1. Checks if `store` is empty. If so, returns `NULL`.
2. Uses a `while` loop to count characters until it hits `\n` or `\0`.
3. Returns the extracted line using `ft_substr`. *Note: It uses the math `i + (store[i] == '\n')` to ensure the `\n` character itself is included in the final returned line, as required by the subject.*

**`clean_store(char *store)`**
Responsible for trimming the returned line out of the static variable, saving only the unread leftovers for the next function call.
1. Iterates through the `store` to find where the newline is.
2. If it reaches the end of the string without finding a newline (`!store[i]`), it means the entire store was consumed. It frees `store` and returns `NULL`.
3. If there is data *after* the newline, it uses `ft_substr` to duplicate that leftover data into a `new` string.
4. It frees the old `store` and returns the `new` string to update the static variable.

**`get_next_line(int fd)`**
The main wrapper function.
1. Declares `static char *store;` which persists between calls.
2. Checks for invalid inputs (`fd < 0` or `BUFFER_SIZE <= 0`).
3. Calls `read_and_store` to fill the static variable.
4. Calls `extract_line` to grab the single line.
5. If extraction fails, it thoroughly cleans up `store` and returns `NULL`.
6. Calls `clean_store` to prep the static variable for the *next* time the user calls the function.
7. Returns the extracted `line`.

## main.c

#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(int argc, char **argv)
{
    int     fd;
    char    *line;
    int     lines_read = 0;

    // Check if a file was provided as an argument
    if (argc != 2)
    {
        printf("Usage: ./test_program <filename>\n");
        return (1);
    }

    // Open the file in read-only mode
    fd = open(argv[1], O_RDONLY);
    if (fd < 0)
    {
        printf("Error: Cannot open file %s\n", argv[1]);
        return (1);
    }

    printf("--- Starting to read %s ---\n", argv[1]);

    // Loop through the file until get_next_line returns NULL
    while ((line = get_next_line(fd)) != NULL)
    {
        lines_read++;
        printf("Line %d: %s", lines_read, line);
        
        // Always free the line to prevent memory leaks!
        free(line);
    }

    printf("\n--- Finished reading. Total lines: %d ---\n", lines_read);
    
    close(fd);
    return (0);
}

echo -e "This is line 1\nThis is line 2\nAnd this is the final line 3" > test.txt

cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o test_program

./test_program test.txt

