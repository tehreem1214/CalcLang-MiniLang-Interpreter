
# CalcLang / MiniLang - DFA Transition Diagram

The following transition diagram represents the main states used by the lexical analyzer to recognize tokens.

```mermaid
flowchart TD
    S0([Start: S0]) -->|Letter or underscore| ID[S1: Identifier]
    ID -->|Letter, digit or underscore| ID
    ID -->|Other character| IDA[Accept Identifier / Check Keyword]

    S0 -->|Digit| NUM[S2: Integer]
    NUM -->|Digit| NUM
    NUM -->|Decimal point| DEC[S3: Decimal Point]
    DEC -->|Digit| FRAC[S4: Fraction]
    FRAC -->|Digit| FRAC
    FRAC -->|Other character| NA[Accept Number]
    NUM -->|Other character| NA
    DEC -->|Non-digit or EOF| ERR[Lexical Error]

    S0 -->|Double quote| STR[S5: String]
    STR -->|Normal character| STR
    STR -->|Backslash| ESC[S6: Escape]
    ESC -->|n, t, quote or backslash| STR
    STR -->|Closing quote| SA[Accept String]
    STR -->|Newline or EOF| ERR
    ESC -->|Invalid escape or EOF| ERR

    S0 -->|Plus, minus, star, slash, power| OP[Accept Operator]
    S0 -->|Left or right parenthesis| PA[Accept Parenthesis]

    S0 -->|Equals| EQ[S7: Equals]
    EQ -->|Equals| EQA[Accept ==]
    EQ -->|Other character| AASS[Accept = and reprocess character]

    S0 -->|Exclamation| EX[S8: Exclamation]
    EX -->|Equals| NEA[Accept !=]
    EX -->|Other character or EOF| ERR

    S0 -->|Less than or greater than| CMP[S9: Comparison]
    CMP -->|Equals| CMA[Accept <= or >=]
    CMP -->|Other character| CMB[Accept < or > and reprocess character]

    S0 -->|Space or tab| SKIP[Ignore whitespace]
    S0 -->|Newline| NL[Accept NEWLINE]
    S0 -->|Hash #| COMMENT[Skip until newline]
    S0 -->|Invalid character| ERR

    IDA --> END([Token Complete])
    NA --> END
    SA --> END
    OP --> END
    PA --> END
    EQA --> END
    AASS --> END
    NEA --> END
    CMA --> END
    CMB --> END
    SKIP --> END
    NL --> END
    COMMENT --> END
    ERR --> ERROR([Display Lexical Error])
```

## DFA State Explanation

- S0: Initial state.
- S1: Recognizes identifiers and keywords.
- S2: Recognizes integer numbers.
- S3: Checks the decimal point.
- S4: Recognizes decimal fractions.
- S5: Recognizes string literals.
- S6: Handles string escape sequences.
- S7: Recognizes assignment and equality operators.
- S8: Recognizes the not-equal operator.
- S9: Recognizes comparison operators.

**Note:** The scanner skips whitespace and comments, while invalid characters and malformed tokens produce lexical errors.
