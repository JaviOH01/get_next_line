# get_next_line

<p>
  <img src="https://img.shields.io/badge/C-A8B9CC?style=for-the-badge&logo=c&logoColor=black" alt="C" />
  <img src="https://img.shields.io/badge/I%2FO-File%20Descriptors-00599C?style=for-the-badge" alt="File Descriptors" />
  <img src="https://img.shields.io/badge/UNIX%20%2F%20Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black" alt="Linux" />
  <img src="https://img.shields.io/badge/42-Telef%C3%B3nica%20M%C3%A1laga-000000?style=for-the-badge&logo=42&logoColor=white" alt="42 Málaga" />
</p>

A fundamental **C** programming project from the **42 Telefónica Málaga** Common Core that implements a function capable of reading and returning one line at a time from any given file descriptor. This project focuses on **static variables**, **buffered file I/O**, **dynamic memory management**, and handling arbitrary read buffer sizes.

---

## 📌 Function Prototype

```c
char *get_next_line(int fd);
```

- **Parameter:** `fd` — the file descriptor to read from (e.g., an open file or `stdin`).
- **Return value:** A newly allocated string containing the next line read (including the terminating `\n`, if present), or `NULL` if there is nothing left to read or an error occurs.

---

## ⚙️ How It Works

Because `read()` retrieves a fixed number of bytes defined at compile time by `BUFFER_SIZE`, a single read may contain less than a line, exactly one line, or multiple lines.

1. **Buffered reading:** Reads chunks of `BUFFER_SIZE` bytes into a temporary buffer and appends them to a **static stash** until a newline (`\n`) or EOF is encountered.
2. **Line extraction:** Copies everything up to and including `\n` (or up to EOF) into a new string to return to the caller.
3. **Remainder persistence:** Updates the static variable to keep any leftover characters after `\n` so they are returned on the next call.
4. **Cleanup:** Frees all temporary buffers and clears the static storage once EOF is reached or on read/allocation errors.

---

## ✨ Key Features

- **Configurable `BUFFER_SIZE`:** Works reliably with any positive `BUFFER_SIZE` (from `1` byte up to large chunks like `42`, `1024`, or more).
- **No external dependencies:** Built using only `read`, `malloc`, and `free`.
- **Safe edge-case handling:** Handles invalid file descriptors, empty files, files without a trailing newline, and very long lines.
- **Standard & bonus support:** Reads sequentially from a single file descriptor in the mandatory part, and can track independent buffers across multiple file descriptors if compiled with the bonus files (if included).

---

## 🛠️ Compilation & Usage

Because `get_next_line` is a library-style function rather than a standalone program, compile it together with your own `main.c` and define `BUFFER_SIZE` with the `-D` flag:

```bash
git clone [https://github.com/JaviOH01/get_next_line.git](https://github.com/JaviOH01/get_next_line.git)
cd get_next_line

cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl_test
./gnl_test
```

### Minimal Usage Example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int   fd;
    char  *line;

    fd = open("example.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

---

## 📝 Note on Academic Integrity

In accordance with 42's policy, official project subject PDFs are not included in this repository. Only personal implementations are shared.
