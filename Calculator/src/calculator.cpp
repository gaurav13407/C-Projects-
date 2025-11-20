#include <bits/stdc++.h>
using namespace std;

enum TokenType { NUMBER, OP, LPAREN, RPAREN };

struct Token {
    TokenType type;
    double value;   // for NUMBER
    char op;        // for OP (or for storing '(' / ')')
    Token(double v) : type(NUMBER), value(v), op(0) {}
    Token(TokenType t, char c) : type(t), value(0), op(c) {}
};

// tokenize string into tokens; throws runtime_error on bad input
vector<Token> tokenize(const string &s) {
    vector<Token> tokens;
    size_t i = 0, n = s.size();

    while (i < n) {
        if (isspace((unsigned char)s[i])) { ++i; continue; }
        char c = s[i];

        // parentheses
        if (c == '(') { tokens.emplace_back(LPAREN, '('); ++i; continue; }
        if (c == ')') { tokens.emplace_back(RPAREN, ')'); ++i; continue; }

        // operator chars
        if (c == '+' || c == '-' || c == '*' || c == '/') {
            tokens.emplace_back(OP, c);
            ++i;
            continue;
        }

        // number (integer or floating). allow leading dot like ".5"
        if (isdigit((unsigned char)c) || (c == '.' && i + 1 < n && isdigit((unsigned char)s[i+1]))) {
            size_t j = i;
            bool dot_seen = false;
            while (j < n && (isdigit((unsigned char)s[j]) || s[j] == '.')) {
                if (s[j] == '.') {
                    if (dot_seen) break; // stop at second dot (will parse number until here)
                    dot_seen = true;
                }
                ++j;
            }
            string numstr = s.substr(i, j - i);
            try {
                double v = stod(numstr);
                tokens.emplace_back(v);
            } catch (...) {
                throw runtime_error(string("Invalid number: ") + numstr);
            }
            i = j;
            continue;
        }

        // anything else -> error
        throw runtime_error(string("Invalid character: ") + c);
    }
    return tokens;
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}
bool is_left_assoc(char) { return true; }

// shunting-yard: infix tokens -> RPN tokens
vector<Token> to_rpn(const vector<Token> &tokens) {
    vector<Token> output;
    vector<Token> ops; // store operators and parens as Tokens (type OP/LPAREN)

    for (size_t i = 0; i < tokens.size(); ++i) {
        const Token &t = tokens[i];
        if (t.type == NUMBER) {
            output.push_back(t);
        } else if (t.type == OP) {
            char o1 = t.op;
            while (!ops.empty() && ops.back().type == OP) {
                char o2 = ops.back().op;
                int p1 = precedence(o1), p2 = precedence(o2);
                if ((is_left_assoc(o1) && p1 <= p2) || (!is_left_assoc(o1) && p1 < p2)) {
                    output.push_back(ops.back());
                    ops.pop_back();
                } else break;
            }
            ops.push_back(t);
        } else if (t.type == LPAREN) {
            ops.push_back(t);
        } else if (t.type == RPAREN) {
            bool found = false;
            while (!ops.empty()) {
                Token top = ops.back(); ops.pop_back();
                if (top.type == LPAREN) { found = true; break; }
                output.push_back(top);
            }
            if (!found) throw runtime_error("Mismatched parentheses");
        }
    }

    while (!ops.empty()) {
        Token top = ops.back(); ops.pop_back();
        if (top.type == LPAREN || top.type == RPAREN) throw runtime_error("Mismatched parentheses");
        output.push_back(top);
    }
    return output;
}

double eval_rpn(const vector<Token> &rpn) {
    vector<double> st;
    for (const Token &t : rpn) {
        if (t.type == NUMBER) st.push_back(t.value);
        else if (t.type == OP) {
            if (st.size() < 2) throw runtime_error("Invalid expression (missing operands)");
            double b = st.back(); st.pop_back();
            double a = st.back(); st.pop_back();
            double res = 0;
            switch (t.op) {
                case '+': res = a + b; break;
                case '-': res = a - b; break;
                case '*': res = a * b; break;
                case '/':
                    if (fabs(b) < 1e-15) throw runtime_error("Division by zero");
                    res = a / b; break;
                default: throw runtime_error(string("Unsupported operator: ") + t.op);
            }
            st.push_back(res);
        } else throw runtime_error("Invalid token in RPN");
    }
    if (st.size() != 1) throw runtime_error("Invalid expression (leftover operands)");
    return st.back();
}

// preprocess tokens to convert unary + / - into (0 <op> number) style
vector<Token> fix_unary(const vector<Token> &tokens) {
    vector<Token> out;
    for (size_t i = 0; i < tokens.size(); ++i) {
        const Token &t = tokens[i];
        if (t.type == OP && (t.op == '-' || t.op == '+')) {
            bool is_unary = (i == 0) || (tokens[i-1].type == OP) || (tokens[i-1].type == LPAREN);
            if (is_unary) {
                if (t.op == '+') {
                    // unary + -> no-op, skip it
                    continue;
                } else {
                    // unary - : convert to 0 <minus>
                    out.emplace_back(0.0);
                    out.emplace_back(OP, '-');
                    continue;
                }
            }
        }
        out.push_back(t);
    }
    return out;
}

string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "Simple C++ CLI Calculator (type 'quit' or 'exit')\n";
    cout << "Supports + - * / and parentheses, integers & floats\n";
    string line;
    while (true) {
        cout << "calc> " << flush;
        if (!getline(cin, line)) break;
        string s = trim(line);
        if (s.empty()) continue;
        if (s == "quit" || s == "exit") break;
        if (s == "help") {
            cout << "Enter expression. Examples:\n";
            cout << "  2 + 3 * 4\n  (1 + 2) * 3.5\n  -3 + 5\n";
            continue;
        }
        try {
            auto toks = tokenize(s);
            auto fixed = fix_unary(toks);
            auto rpn = to_rpn(fixed);
            double res = eval_rpn(rpn);
            // print integer-looking values without decimal point
            if (fabs(res - round(res)) < 1e-12) cout << (long long) llround(res) << "\n";
            else cout.setf(std::ios::fixed), cout << setprecision(10) << res << "\n", cout.unsetf(std::ios::fixed);
        } catch (const exception &e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
    cout << "bye\n";
    return 0;
}
