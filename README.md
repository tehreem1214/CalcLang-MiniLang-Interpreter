# MiniLang Interpreter
### Compiler Construction PBL Project

## 1. Introduction
MiniLang is a simple programming language developed using C++17. It works as an interpreter and executes user-written statements.

## 2. Project Features
- Lexical Analysis (Scanner)
- Syntax Analysis (Parser)
- Recursive Descent Parsing
- Arithmetic Operations (+, -, *, /, ^)
- Comparison Operators (==, !=, >, <, >=, <=)
- Variables and Assignment
- PRINT Statements
- IF Conditions
- Nested IF Conditions
- String Handling and Concatenation
- Error Handling
- Symbol Table for storing variables

## 3. Technologies Used
- Programming Language: C++
- Standard: C++17
- Compiler: G++
- Editor: Visual Studio Code

## 4. How to Compile

Open the project folder in VS Code terminal and run:

```bash
g++ -std=c++17 main.cpp -o main.exe
```

## 5. How to Run

```bash
.\main.exe
```

Enter MiniLang statements and type `RUN` on a new line to execute the program.

Type `END` to exit.

## 6. Example Program

```text
LET name = "Tehreem"
LET marks = 90
LET bonus = 10
LET total = marks + bonus

PRINT name
PRINT total

IF total >= 50 THEN
    PRINT "Pass"
    IF total >= 80 THEN
        PRINT "Excellent"
    ENDIF
ENDIF

RUN
```

## 7. Expected Output

```text
Tehreem
100
Pass
Excellent
```

## 8. Error Handling
The interpreter detects:
- Invalid characters (Lexical Errors)
- Invalid syntax (Syntax Errors)
- Division by zero
- Undefined variables

## 9. Project Files

- `main.cpp` — Main C++ source code
- `main.exe` — Compiled executable
- `Token_Specification.txt` — Token details
- `DFA_Transition_Diagram.txt` — Scanner transition design
- `Grammar.txt` — Language grammar
- `FIRST_FOLLOW.txt` — FIRST and FOLLOW sets
- `Test_Cases.txt` — Testing documentation

## 10. Conclusion

MiniLang demonstrates the basic working of a programming language interpreter, including scanning, parsing, expression evaluation, variable storage, and error handling.