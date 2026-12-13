
# CalcLang - MiniLang Interpreter

## Project Title
CalcLang: A Scanner and Recursive-Descent Interpreter for a Calculator Language

## Introduction
CalcLang is a simple interpreter developed in C++17. It reads MiniLang statements, identifies tokens through lexical analysis, parses expressions using a recursive descent parser, and executes instructions.

## Project Features
- Lexical Analysis (Scanner)
- Token Recognition
- Recursive Descent Parser
- Abstract Syntax Tree (AST)
- Arithmetic Operations
- Operator Precedence
- Parentheses Support
- Power Operator
- Variables and Symbol Table
- IF Conditions
- Nested IF Statements
- String and Number Support
- Lexical, Syntax, and Runtime Error Handling

## Technologies Used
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
```

## Expected Output

```text
20
```

## Project Files

- main.cpp
- README.md
- sample.min
- Token_Specification.txt
- DFA_Transition_Diagram.txt
- Grammar.txt
- Grammar_Transformation.txt
- FIRST_FOLLOW.txt
- Test_Cases.txt
- MiniLang_Flowchart.md
- TEAM.md

## Conclusion

This project demonstrates the basic compiler workflow, including lexical analysis, token recognition, parsing, abstract syntax tree construction, and interpretation using C++17.
