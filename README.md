# build-your-own-shell-cpp

A small Unix shell in C++: it reads a command, runs it, and prints the
result, in a loop (a REPL: read, evaluate, print, loop).

I wrote it while working through the first stages of the
**["Build Your Own Shell" challenge](https://app.codecrafters.io/courses/shell/overview)
by [CodeCrafters](https://codecrafters.io)**. CodeCrafters designed the
stages and the tests and provided the starter project (`CMakeLists.txt` and
the empty `main`). The code in `src/main.cpp` is my solution.

## What it supports

| Command | What it does |
|---|---|
| `echo <text>` | prints the text |
| `type <name>` | says whether `name` is a builtin or which file in `PATH` runs it |
| `pwd` | prints the current folder |
| `cd <dir>` | changes folder; `cd` and `cd ~` go home |
| `exit [code]` | quits with that exit code (default 0); Ctrl-D also quits |
| anything else | searched for in every folder of `PATH` and run; otherwise `command not found` |

## Sample session

```
$ echo hello world
hello world
$ type cd
cd is a shell builtin
$ type ls
ls is /bin/ls
$ type nosuchcmd
nosuchcmd: not found
$ cd /usr/bin
$ pwd
/usr/bin
$ cd /does_not_exist
cd: /does_not_exist: No such file or directory
$ ls -d /usr
/usr
$ foo bar
foo bar: command not found
$ exit 0
```

## How to run it

You need CMake 3.13 or newer and a C++23 compiler (recent Clang or GCC).
There are no other dependencies.

```bash
./run.sh
```

Or by hand:

```bash
cmake -S . -B build
cmake --build build
./build/shell
```

## How it works

- `splitString` breaks the input line on spaces.
- `findExecutable` walks each folder listed in `PATH` and returns the first
  executable file with the right name.
- Builtins (`echo`, `type`, `pwd`, `cd`, `exit`) are handled inside the
  shell. `cd` has to be a builtin: a child process can't change its
  parent's folder.
- Other commands are handed to the system to run.

**Not done yet** (later CodeCrafters stages): quoting, redirection (`>`),
pipes (`|`), tab completion and history.

## Tech stack

C++23 · `std::filesystem` · POSIX (`stat`, `chdir`) · CMake

## License

[MIT](LICENSE) for my code. The challenge itself belongs to CodeCrafters.
