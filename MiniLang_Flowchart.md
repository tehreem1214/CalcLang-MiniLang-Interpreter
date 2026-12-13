
# MiniLang Interpreter Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[MiniLang Source Code]
    B --> C[Lexical Analyzer / Scanner]
    C --> D[Tokens]
    D --> E[Recursive Descent Parser]
    E --> F[Abstract Syntax Tree]
    F --> G[Interpreter / Evaluation]
    G --> H[Symbol Table]
    H --> I[Display Output]
    I --> J([End])

    C --> K[Lexical Error]
    E --> L[Syntax Error]
    G --> M[Runtime Error]

    K --> N([Error Message])
    L --> N
    M --> N
```
