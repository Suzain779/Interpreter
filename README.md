# Interpreter

A small programming language with Hindi keywords, interpreted in C++17.

## Build and run

    g++ -std=c++17 -Wall -Wextra src/*.cpp -o interpreter
    ./interpreter examples/fibonacci.txt   # run a file
    ./interpreter                          # REPL, type bahar to exit
    bash run_tests.sh                      # tests

## Keywords

| Word | Meaning | Word | Meaning |
|---|---|---|---|
| rakho | declare variable | likho | print |
| agar | if | nahito | else |
| jabtak | while | har | for |
| bas | break | agla | continue |
| sahi / galat | true / false | khali | null |
| aur / ya | and / or | ! | not |

Input: `lo()` reads a line, `sankhya(x)` converts it to a number.

## Example

    har (rakho i = 1; i <= 3; i = i + 1) {
        likho i;
    }

## Rules

- Conditions must be sahi or galat.
- `+` works on two numbers or two strings.
- `{ }` is required after agar, nahito, jabtak and har.

## Code

`lexer` (tokens), `parser` (AST), `evaluator` (runs it), `environment` (variables and scopes).
