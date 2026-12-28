# Interpreter
Build (or Ctrl+Shift+B in VS Code):

    g++ -std=c++17 -Wall -Wextra src/main.cpp src/lexer.cpp src/parser.cpp src/evaluator.cpp -o interpreter

Run: `./interpreter examples/demo.txt` (Windows: `.\interpreter.exe examples\demo.txt`)
