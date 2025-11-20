// tokenizer.cpp
#include <bits/stdc++.h>
using namespace std;

enum class TokenType { NUMBER, OP, LPAREN, RPAREN };

struct Token {
    TokenType type;
    double value;   // valid when type == NUMBER
    char op;        // valid when type == OP, or store '(' / ')'

    // number constructor
    Token(double v) : type(TokenType::NUMBER), value(v), op(0) {}
    // operator/paren constructor
    Token(TokenType t, char c) : type(t), value(0), op(c) {}
};

// Helper: is this char an operator symbol?
inline bool is_op_char(char c) {
    return c=='+'||c=='-'||c=='*'||c=='/'||c=='^';
}

// Tokenize string -> vector<Token>
// Throws runtime_error on invalid character
vector<Token> tokenize(const string &s) {
    vector<Token> out;
    int n = (int)s.size();
    for (int i = 0; i < n; ) {
        char c = s[i];

        // skip whitespace
        if (isspace((unsigned char)c)) { ++i; continue; }

        // number: digit or ".digit"
        if (isdigit((unsigned char)c) || (c=='.' && i+1<n && isdigit((unsigned char)s[i+1]))) {
            int j = i;
            bool dot_seen = false;
            while (j < n && (isdigit((unsigned char)s[j]) || s[j]=='.')) {
                if (s[j]=='.') {
                    if (dot_seen) break; // second dot -> stop number here (we could error instead)
                    dot_seen = true;
                }
                ++j;
            }
            string numstr = s.substr(i, j - i);
            try {
                double val = stod(numstr);
                out.emplace_back(val);
            } catch (...) {
                throw runtime_error("Invalid number format: " + numstr);
            }
            i = j;
            continue;
        }

        // parentheses
        if (c == '(') { out.emplace_back(TokenType::LPAREN, '('); ++i; continue; }
        if (c == ')') { out.emplace_back(TokenType::RPAREN, ')'); ++i; continue; }

        // operator: + - * / ^
        if (is_op_char(c)) {
            // Detect unary + / -
            bool unary = false;
            if (c == '+' || c == '-') {
                // unary if at begin or after '(' or after another operator
                if (out.empty()) unary = true;
                else {
                    Token &prev = out.back();
                    if (prev.type == TokenType::OP || prev.type == TokenType::LPAREN) unary = true;
                }
            }
            if (unary) {
                if (c == '+') {
                    // unary plus: no-op, just skip it
                    ++i;
                    continue;
                } else { // unary '-': transform "- x" into "0 - x"
                    out.emplace_back(0.0);            // push 0
                    out.emplace_back(TokenType::OP, '-'); // push minus op
                    ++i;
                    continue;
                }
            } else {
                out.emplace_back(TokenType::OP, c);
                ++i;
                continue;
            }
        }

        // unknown char -> error
        throw runtime_error(string("Invalid character in expression: '") + c + "'");
    }
    return out;
}

// Pretty-print tokens for debugging
void print_tokens(const vector<Token> &tokens) {
    for (const auto &t : tokens) {
        if (t.type == TokenType::NUMBER) {
            // print integer-looking values without trailing ".0"
            double v = t.value;
            if (fabs(v - round(v)) < 1e-12) cout << (long long) llround(v);
            else cout << v;
        } else if (t.type == TokenType::OP) {
            cout << t.op;
        } else if (t.type == TokenType::LPAREN) {
            cout << '(';
        } else if (t.type == TokenType::RPAREN) {
            cout << ')';
        }
        cout << " ";
    }
    cout << "\n";
}

// Example REPL
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Tokenizer REPL. Enter expressions (empty line or EOF to exit).\n";
    string line;
    while (true) {
        cout << "expr> ";
        if (!getline(cin, line)) break;
        if (line.size() == 0) break;
        try {
            auto tokens = tokenize(line);
            cout << "Tokens: ";
            print_tokens(tokens);
        } catch (const exception &e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
    cout << "bye\n";
    return 0;
}
