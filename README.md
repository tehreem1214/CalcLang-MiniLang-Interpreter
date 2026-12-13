
# CalcLang - MiniLang Interpreter

## Project Title
CalcLang: A Scanner and Recursive-Descent Interpreter for a Calculator Language

## Introduction
CalcLang is a simple interpreter developed in C++.
It reads MiniLang statements, identifies tokens, parses expressions, and executes instructions.

## Features
- Lexical Analysis (Scanner)
- Token Recognition
- Recursive Descent Parser
- Arithmetic Operations
- Operator Precedence
- Parentheses Support
- Variables and Symbol Table
- IF Conditions
- String and Number Support
- Lexical, Syntax, and Runtime Error Handling

## Technologies
- C++
- C++17
- Visual Studio Code
- GCC Compiler

## How to Compile
Open the project folder in the terminal and run:

```bash
g++ -std=c++17 main.cpp -o main.exe
```

## How to Run

```bash
.\main.exe
```

## Sample Program

```text
LET a = 10
LET b = 5
LET result = a + b * 2
PRINT result
RUN
```

## Expected Output

```text
20
```

## Project Files
- main.cpp
- sample.min
- Token_Specification.txt
- DFA_Transition_Diagram.txt
- Grammar.txt
- Grammar_Transformation.txt
- FIRST_FOLLOW.txt
- Test_Cases.txt
- MiniLang_Flowchart.md

## Conclusion
This project demonstrates the basic compiler workflow, including scanning, parsing, and interpretation using C++.
