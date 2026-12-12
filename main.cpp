
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <variant>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <cmath>
#include <iomanip>

using namespace std;

// ==================================================
// 1. ERROR HANDLING
// ==================================================

class MiniLangError : public runtime_error {
public:
    MiniLangError(string message)
        : runtime_error(message) {}
};

// ==================================================
// 2. TOKEN CLASS
// ==================================================

enum class TokenType {
    NUMBER, STRING, IDENT,
    LET, PRINT, IF, THEN, ENDIF,
    PLUS, MINUS, MULTIPLY, DIVIDE, POWER,
    ASSIGN, EQ, NE, LT, GT, LE, GE,
    LPAREN, RPAREN,
    NEWLINE, END_OF_FILE
};

struct Token {
    TokenType type;
    string value;
    int line;
    int column;
};

// ==================================================
// 3. LEXICAL ANALYZER
// ==================================================

class Lexer {
    string source;
    size_t pos = 0;
    int line = 1;
    int column = 1;

    char current() {
        if (pos >= source.size()) return '\0';
        return source[pos];
    }

    char peek() {
        if (pos + 1 >= source.size()) return '\0';
        return source[pos + 1];
    }

    void advance() {
        if (current() == '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
        pos++;
    }

public:
    Lexer(string text) : source(text) {}

    vector<Token> tokenize() {
        vector<Token> tokens;

        while (current() != '\0') {

            if (current() == ' ' ||
                current() == '\t' ||
                current() == '\r') {
                advance();
                continue;
            }

            int startLine = line;
            int startColumn = column;
            char c = current();

            if (c == '\n') {
                tokens.push_back({
                    TokenType::NEWLINE, "\\n",
                    startLine, startColumn
                });
                advance();
                continue;
            }

            if (c == '#') {
                while (current() != '\0' &&
                       current() != '\n') {
                    advance();
                }
                continue;
            }

            if (isdigit(c)) {
                string value;
                bool decimal = false;

                while (isdigit(current()) ||
                       (current() == '.' && !decimal)) {
                    if (current() == '.') decimal = true;
                    value += current();
                    advance();
                }

                if (value.back() == '.') {
                    throw MiniLangError(
                        "Invalid number at line " +
                        to_string(startLine));
                }

                tokens.push_back({
                    TokenType::NUMBER, value,
                    startLine, startColumn
                });
                continue;
            }

            if (isalpha(c) || c == '_') {
                string value;

                while (isalnum(current()) ||
                       current() == '_') {
                    value += current();
                    advance();
                }

                TokenType type = TokenType::IDENT;

                if (value == "LET") type = TokenType::LET;
                else if (value == "PRINT") type = TokenType::PRINT;
                else if (value == "IF") type = TokenType::IF;
                else if (value == "THEN") type = TokenType::THEN;
                else if (value == "ENDIF") type = TokenType::ENDIF;

                tokens.push_back({
                    type, value, startLine, startColumn
                });
                continue;
            }

            if (c == '"') {
                advance();
                string value;

                while (current() != '\0' && current() != '"') {
                    if (current() == '\n') {
                        throw MiniLangError(
                            "Unterminated string at line " +
                            to_string(startLine));
                    }

                    if (current() == '\\') {
                        advance();

                        if (current() == 'n') value += '\n';
                        else if (current() == 't') value += '\t';
                        else if (current() == '"') value += '"';
                        else if (current() == '\\') value += '\\';
                        else {
                            throw MiniLangError(
                                "Invalid string escape");
                        }

                        advance();
                    } else {
                        value += current();
                        advance();
                    }
                }

                if (current() != '"') {
                    throw MiniLangError("Unterminated string");
                }

                advance();

                tokens.push_back({
                    TokenType::STRING, value,
                    startLine, startColumn
                });
                continue;
            }

            auto single = [&](TokenType type) {
                string value(1, current());
                advance();
                tokens.push_back({
                    type, value, startLine, startColumn
                });
            };

            if (c == '+') single(TokenType::PLUS);
            else if (c == '-') single(TokenType::MINUS);
            else if (c == '*') single(TokenType::MULTIPLY);
            else if (c == '/') single(TokenType::DIVIDE);
            else if (c == '^') single(TokenType::POWER);
            else if (c == '(') single(TokenType::LPAREN);
            else if (c == ')') single(TokenType::RPAREN);

            else if (c == '=') {
                advance();

                if (current() == '=') {
                    advance();
                    tokens.push_back({
                        TokenType::EQ, "==",
                        startLine, startColumn
                    });
                } else {
                    tokens.push_back({
                        TokenType::ASSIGN, "=",
                        startLine, startColumn
                    });
                }
            }

            else if (c == '!') {
                advance();

                if (current() == '=') {
                    advance();
                    tokens.push_back({
                        TokenType::NE, "!=",
                        startLine, startColumn
                    });
                } else {
                    throw MiniLangError("Invalid ! operator");
                }
            }

            else if (c == '<' || c == '>') {
                bool less = (c == '<');
                advance();

                if (current() == '=') {
                    advance();
                    tokens.push_back({
                        less ? TokenType::LE : TokenType::GE,
                        less ? "<=" : ">=",
                        startLine, startColumn
                    });
                } else {
                    tokens.push_back({
                        less ? TokenType::LT : TokenType::GT,
                        less ? "<" : ">",
                        startLine, startColumn
                    });
                }
            }

            else {
                throw MiniLangError(
                    string("Invalid character: ") + c +
                    " at line " + to_string(line));
            }
        }

        tokens.push_back({
            TokenType::END_OF_FILE, "",
            line, column
        });

        return tokens;
    }
};

// ==================================================
// 4. VALUE HANDLING
// ==================================================

using Value = variant<double, string, bool>;

string valueToString(Value value) {
    if (holds_alternative<string>(value))
        return get<string>(value);

    if (holds_alternative<bool>(value))
        return get<bool>(value) ? "True" : "False";

    ostringstream out;
    out << setprecision(12) << get<double>(value);
    return out.str();
}

double numberValue(Value value) {
    if (!holds_alternative<double>(value))
        throw MiniLangError("Number required");

    return get<double>(value);
}

bool truthValue(Value value) {
    if (holds_alternative<bool>(value))
        return get<bool>(value);

    if (holds_alternative<double>(value))
        return get<double>(value) != 0;

    return !get<string>(value).empty();
}

// ==================================================
// 5. ABSTRACT SYNTAX TREE
// ==================================================

struct Expr {
    virtual ~Expr() = default;
};

using ExprPtr = shared_ptr<Expr>;

struct NumberExpr : Expr {
    double value;
    NumberExpr(double v) : value(v) {}
};

struct StringExpr : Expr {
    string value;
    StringExpr(string v) : value(v) {}
};

struct VariableExpr : Expr {
    string name;
    VariableExpr(string n) : name(n) {}
};

struct UnaryExpr : Expr {
    TokenType op;
    ExprPtr right;

    UnaryExpr(TokenType o, ExprPtr r)
        : op(o), right(r) {}
};

struct BinaryExpr : Expr {
    ExprPtr left;
    TokenType op;
    ExprPtr right;

    BinaryExpr(ExprPtr l, TokenType o, ExprPtr r)
        : left(l), op(o), right(r) {}
};

// Statements

struct Stmt {
    virtual ~Stmt() = default;
};

using StmtPtr = shared_ptr<Stmt>;

struct LetStmt : Stmt {
    string name;
    ExprPtr expression;

    LetStmt(string n, ExprPtr e)
        : name(n), expression(e) {}
};

struct PrintStmt : Stmt {
    ExprPtr expression;

    PrintStmt(ExprPtr e) : expression(e) {}
};

struct IfStmt : Stmt {
    ExprPtr condition;
    vector<StmtPtr> body;

    IfStmt(ExprPtr c, vector<StmtPtr> b)
        : condition(c), body(b) {}
};

// ==================================================
// 6. RECURSIVE DESCENT PARSER
// ==================================================

class Parser {
    vector<Token> tokens;
    size_t pos = 0;

    Token current() {
        return tokens[pos];
    }

    Token previous() {
        return tokens[pos - 1];
    }

    bool check(TokenType type) {
        return current().type == type;
    }

    Token advance() {
        if (!check(TokenType::END_OF_FILE)) pos++;
        return previous();
    }

    bool match(TokenType type) {
        if (!check(type)) return false;
        advance();
        return true;
    }

    Token consume(TokenType type, string message) {
        if (check(type)) return advance();

        throw MiniLangError(
            message + " at line " +
            to_string(current().line));
    }

    void skipNewlines() {
        while (match(TokenType::NEWLINE)) {}
    }

    ExprPtr expression() {
        return comparison();
    }

    ExprPtr comparison() {
        ExprPtr expr = addition();

        while (check(TokenType::EQ) ||
               check(TokenType::NE) ||
               check(TokenType::LT) ||
               check(TokenType::GT) ||
               check(TokenType::LE) ||
               check(TokenType::GE)) {

            TokenType op = advance().type;
            ExprPtr right = addition();

            expr = make_shared<BinaryExpr>(
                expr, op, right);
        }

        return expr;
    }

    ExprPtr addition() {
        ExprPtr expr = multiplication();

        while (check(TokenType::PLUS) ||
               check(TokenType::MINUS)) {

            TokenType op = advance().type;
            ExprPtr right = multiplication();

            expr = make_shared<BinaryExpr>(
                expr, op, right);
        }

        return expr;
    }

    ExprPtr multiplication() {
        ExprPtr expr = unary();

        while (check(TokenType::MULTIPLY) ||
               check(TokenType::DIVIDE)) {

            TokenType op = advance().type;
            ExprPtr right = unary();

            expr = make_shared<BinaryExpr>(
                expr, op, right);
        }

        return expr;
    }

    ExprPtr unary() {
        if (match(TokenType::PLUS) ||
            match(TokenType::MINUS)) {

            TokenType op = previous().type;

            return make_shared<UnaryExpr>(
                op, unary());
        }

        return power();
    }

    ExprPtr power() {
        ExprPtr expr = primary();

        if (match(TokenType::POWER)) {
            ExprPtr right = unary();

            expr = make_shared<BinaryExpr>(
                expr, TokenType::POWER, right);
        }

        return expr;
    }

    ExprPtr primary() {
        if (match(TokenType::NUMBER))
            return make_shared<NumberExpr>(
                stod(previous().value));

        if (match(TokenType::STRING))
            return make_shared<StringExpr>(
                previous().value);

        if (match(TokenType::IDENT))
            return make_shared<VariableExpr>(
                previous().value);

        if (match(TokenType::LPAREN)) {
            ExprPtr expr = expression();

            consume(TokenType::RPAREN,
                    "Expected closing parenthesis");

            return expr;
        }

        throw MiniLangError(
            "Expected expression at line " +
            to_string(current().line));
    }

    StmtPtr statement() {
        if (match(TokenType::LET)) {
            Token name = consume(
                TokenType::IDENT,
                "Expected variable name");

            consume(TokenType::ASSIGN,
                    "Expected =");

            return make_shared<LetStmt>(
                name.value, expression());
        }

        if (match(TokenType::PRINT)) {
            return make_shared<PrintStmt>(
                expression());
        }

        if (match(TokenType::IF)) {
            ExprPtr condition = expression();

            consume(TokenType::THEN,
                    "Expected THEN");

            consume(TokenType::NEWLINE,
                    "Expected new line after THEN");

            skipNewlines();

            vector<StmtPtr> body;

            while (!check(TokenType::ENDIF) &&
                   !check(TokenType::END_OF_FILE)) {

                body.push_back(statement());

                consume(TokenType::NEWLINE,
                        "Expected new line");

                skipNewlines();
            }

            consume(TokenType::ENDIF,
                    "Expected ENDIF");

            return make_shared<IfStmt>(
                condition, body);
        }

        throw MiniLangError(
            "Expected LET, PRINT or IF at line " +
            to_string(current().line));
    }

public:
    Parser(vector<Token> t) : tokens(move(t)) {}

    vector<StmtPtr> parse() {
        vector<StmtPtr> statements;

        skipNewlines();

        while (!check(TokenType::END_OF_FILE)) {
            statements.push_back(statement());

            if (!check(TokenType::END_OF_FILE) &&
                !check(TokenType::NEWLINE)) {
                throw MiniLangError(
                    "Expected new line at line " +
                    to_string(current().line));
            }

            skipNewlines();
        }

        return statements;
    }
};

// ==================================================
// 7. INTERPRETER AND SYMBOL TABLE
// ==================================================

class Interpreter {
    map<string, Value> variables;

    Value evaluate(ExprPtr expr) {
        if (auto n = dynamic_pointer_cast<NumberExpr>(expr))
            return n->value;

        if (auto s = dynamic_pointer_cast<StringExpr>(expr))
            return s->value;

        if (auto v = dynamic_pointer_cast<VariableExpr>(expr)) {
            if (variables.find(v->name) == variables.end())
                throw MiniLangError(
                    "Undefined variable: " + v->name);

            return variables[v->name];
        }

        if (auto u = dynamic_pointer_cast<UnaryExpr>(expr)) {
            double n = numberValue(evaluate(u->right));

            return u->op == TokenType::MINUS ? -n : n;
        }

        if (auto b = dynamic_pointer_cast<BinaryExpr>(expr)) {
            Value left = evaluate(b->left);
            Value right = evaluate(b->right);

            switch (b->op) {
                case TokenType::PLUS:
                    if (holds_alternative<string>(left) &&
                        holds_alternative<string>(right))
                        return get<string>(left) +
                               get<string>(right);

                    return numberValue(left) +
                           numberValue(right);

                case TokenType::MINUS:
                    return numberValue(left) -
                           numberValue(right);

                case TokenType::MULTIPLY:
                    return numberValue(left) *
                           numberValue(right);

                case TokenType::DIVIDE: {
                    double divisor = numberValue(right);

                    if (divisor == 0)
                        throw MiniLangError("Division by zero");

                    return numberValue(left) / divisor;
                }

                case TokenType::POWER: {
                    double result = pow(
                        numberValue(left),
                        numberValue(right));

                    if (!isfinite(result))
                        throw MiniLangError(
                            "Invalid power operation");

                    return result;
                }

                case TokenType::EQ:
                    if (left.index() != right.index())
                        return false;
                    return left == right;

                case TokenType::NE:
                    if (left.index() != right.index())
                        return true;
                    return left != right;

                case TokenType::LT:
                case TokenType::GT:
                case TokenType::LE:
                case TokenType::GE: {
                    if (holds_alternative<double>(left) &&
                        holds_alternative<double>(right)) {

                        double a = get<double>(left);
                        double c = get<double>(right);

                        if (b->op == TokenType::LT) return a < c;
                        if (b->op == TokenType::GT) return a > c;
                        if (b->op == TokenType::LE) return a <= c;
                        if (b->op == TokenType::GE) return a >= c;
                    }

                    if (holds_alternative<string>(left) &&
                        holds_alternative<string>(right)) {

                        string a = get<string>(left);
                        string c = get<string>(right);

                        if (b->op == TokenType::LT) return a < c;
                        if (b->op == TokenType::GT) return a > c;
                        if (b->op == TokenType::LE) return a <= c;
                        if (b->op == TokenType::GE) return a >= c;
                    }

                    throw MiniLangError(
                        "Invalid comparison operands");
                }

                default:
                    throw MiniLangError("Unknown operator");
            }
        }

        throw MiniLangError("Invalid expression");
    }

    void execute(StmtPtr stmt) {
        if (auto let = dynamic_pointer_cast<LetStmt>(stmt)) {
            variables[let->name] =
                evaluate(let->expression);
        }

        else if (auto print =
                 dynamic_pointer_cast<PrintStmt>(stmt)) {

            cout << valueToString(
                evaluate(print->expression)) << endl;
        }

        else if (auto ifStmt =
                 dynamic_pointer_cast<IfStmt>(stmt)) {

            if (truthValue(evaluate(ifStmt->condition))) {
                for (auto& child : ifStmt->body)
                    execute(child);
            }
        }
    }

public:
    void run(vector<StmtPtr> statements) {
        variables.clear();

        for (auto& stmt : statements)
            execute(stmt);

        cout << "\n--- VARIABLES ---\n";

        for (auto& item : variables) {
            cout << item.first << " = "
                 << valueToString(item.second) << endl;
        }

        cout << "\nProgram executed successfully.\n";
    }
};

// ==================================================
// 8. MAIN FUNCTION
// ==================================================

int main() {
    cout << "====================================\n";
    cout << "       MINILANG INTERPRETER\n";
    cout << "====================================\n";

    cout << "Enter MiniLang statements.\n";
    cout << "Type RUN on a new line to execute.\n";
    cout << "Type END on a new line to exit.\n\n";

    string source, line;

    while (true) {
        cout << ">> ";

        if (!getline(cin, line))
            break;

        if (line == "END")
            break;

        if (line == "RUN") {
            try {
                Lexer lexer(source);
                vector<Token> tokens = lexer.tokenize();

                Parser parser(tokens);
                vector<StmtPtr> statements = parser.parse();

                cout << "\n--- OUTPUT ---\n";

                Interpreter interpreter;
                interpreter.run(statements);
            }
            catch (const exception& e) {
                cout << "\nERROR: "
                     << e.what() << endl;
            }

            source.clear();
            cout << endl;
            continue;
        }

        source += line + "\n";
    }

    cout << "\nProgram closed.\n";
    return 0;
}
