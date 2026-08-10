# include <iostream>
# include <fstream>
# include <string>
# include <vector>
# include <algorithm>
# include <stdexcept>
# include <queue>
# include <stack>
# include <cctype>
using namespace std;

string stripZeros(string s);
int compareAbs(string a, string b);

string addAbs(string a, string b);
string subAbs(string a, string b);
string mulAbs(string a, string b);
string divAbs(string a, string b);

bool isUnaryOperator(const string& op);
int precedence(const string& op);

enum TokenType {
    NUMBER,
    OPERATOR,
    LEFT_PAREN,
    RIGHT_PAREN
};

struct Token {
    TokenType type;
    string value;

    Token() {}
    Token(TokenType t, string v) {
        type = t;
        value = v;
    }
};

class BigNum {
private:
    string numerator;
    string denominator;
    bool isNegative;

    void normalize() {
        numerator = stripZeros(numerator);
        denominator = stripZeros(denominator);
        if (denominator == "0")
            throw runtime_error("Error");
        if (numerator == "0") { // when a number = 0: not negative, denominator = 1.
            isNegative = false;
            denominator = "1";
        }
    }

public:
    BigNum() {
        numerator = "0";
        denominator = "1";
        isNegative = false;
    }

    BigNum(string integer) {
        isNegative = false;

        if (!integer.empty() && integer[0] == '-') {
            isNegative = true;
            integer = integer.substr(1);
        }

        numerator = integer.empty() ? "0" : integer;
        denominator = "1";

        normalize();
    }

    BigNum(string n, string d, bool neg) {
        numerator = n; denominator = d; isNegative = neg;
        normalize();
    }

    BigNum operator-() const;
    BigNum operator-(const BigNum& other) const;
    BigNum operator+(const BigNum& other) const;
    BigNum operator*(const BigNum& other) const;
    BigNum operator/(const BigNum& other) const;
    string format() const;
};

queue<Token> tokenize(const string& expression);
queue<Token> toPostfix(queue<Token> tokens);
BigNum evaluatePostfix(queue<Token> postfix);
BigNum evaluateExpression(const string& expression);

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Usage: StudentID input_file output_file" << "\n";
        return 1;
    }

    string inputFileName  = argv[1];  ifstream inputFile(inputFileName);
    string outputFileName = argv[2];  ofstream outputFile(outputFileName);

    if (!inputFile) {
        cout << "Error: Could not open input file " << inputFileName << endl;
        return 1;
    }
    if (!outputFile) {
        cout << "Error: Could not open output file " << outputFileName << endl;
        return 1;
    }

    string line;
    while (getline(inputFile, line)) {
        if (line.empty()) {
            continue;
        }
        try {
            BigNum result = evaluateExpression(line);
            cout << result.format() << "\n";
            outputFile << result.format() << "\n";
        } catch (const exception& error) {
            cout << error.what() << "\n";
            outputFile << error.what() << "\n";
        }
    }

    inputFile.close();
    outputFile.close();
    return 0;
}

string stripZeros(string s) {
    int i = 0;
    while (i + 1 < s.size() && s[i] == '0')
        i++;
    return s.substr(i);
}

int compareAbs(string a, string b) {
    a = stripZeros(a);
    b = stripZeros(b);
    if (a.size() < b.size()) return -1;
    if (a.size() > b.size()) return 1;
    if (a == b) return 0;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

string addAbs(string a, string b) {
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    string result;
    int n = max(a.size(), b.size());
    int carry = 0;

    for (int i = 0; i < n; i++) {
        int digita = (i < a.size()) ? a[i] - '0' : 0;
        int digitb = (i < b.size()) ? b[i] - '0' : 0;
        int sum = digita + digitb + carry;

        result.push_back(char((sum % 10) + '0'));
        carry = sum / 10;
    }
    if (carry > 0)
        result.push_back(char(carry + '0'));
    reverse(result.begin(), result.end());
    return stripZeros(result);
}

string subAbs(string a, string b) {
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    string result;
    int borrow = 0;

    for (int i = 0; i < a.size(); i++) {
        int digita = (a[i] - '0') - borrow; 
        int digitb = (i < b.size()) ? b[i] - '0' : 0;
        if (digita < digitb) {
            digita += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.push_back(char((digita - digitb) + '0'));
    }

    reverse(result.begin(), result.end());
    return stripZeros(result);
}

string mulAbs(string a, string b) {
    a = stripZeros(a);
    b = stripZeros(b);
    if (a == "0" || b == "0") return "0";

    vector<int> result(a.size() + b.size(), 0);

    for (int i = a.size() - 1; i >= 0; i--) 
        for (int j = b.size() - 1; j >= 0; j--) {
            int temp = (a[i] - '0') * (b[j] - '0') + result[i+j+1];
            result[i+j+1] = temp % 10;
            result[i+j] += temp / 10;
        }
    
    string s; 
    for (int i = 0; i < result.size(); i++) {
        s.push_back(char('0' + result[i]));
    }
    return stripZeros(s);
}

string divAbs(string a, string b) {
    a = stripZeros(a);
    b = stripZeros(b);

    if (b == "0") throw runtime_error("Error");
    if (b == "1") return a;
    if (compareAbs(a, b) == -1) return "0";

    string quotient;
    string current = "0";

    for (char c: a) {
        if (current == "0") 
            current = string(1, c);
        else 
            current.push_back(c);
        
        current = stripZeros(current);
        int qDigit = 0;

        for (int d = 9; d >= 0; d--) {
            string product = mulAbs(b, to_string(d));
            if (compareAbs(product, current) <= 0) {
                qDigit = d;
                current = subAbs(current, product);
                break;
            }
        }
        quotient.push_back(char(qDigit + '0'));
    }
    return stripZeros(quotient);
}

BigNum BigNum::operator-() const {
    BigNum result = *this;
    if (!(result.numerator == "0"))
        result.isNegative = !result.isNegative;
    return result;
}

BigNum BigNum::operator-(const BigNum& other) const {
    return *this + (-other);
}

BigNum BigNum::operator+(const BigNum& other) const {
    string left = mulAbs(numerator, other.denominator);
    string right = mulAbs(other.numerator, denominator);
    string newDenominator = mulAbs(denominator, other.denominator);

    string newNumerator;
    bool newNegative;

    if (isNegative == other.isNegative) {
        newNumerator = addAbs(left, right);
        newNegative = isNegative;
    } else {
        int temp = compareAbs(left, right);
        if (temp == 0) {
            newNumerator = "0";
            newNegative = false;
        } else if (temp == 1) {
            newNumerator = subAbs(left, right);
            newNegative = isNegative;
        } else {
            newNumerator = subAbs(right, left);
            newNegative = other.isNegative;
        }
    }
    return BigNum(newNumerator, newDenominator, newNegative);
}

BigNum BigNum::operator*(const BigNum& other) const {
    string newNumerator = mulAbs(numerator, other.numerator);
    string newDenominator = mulAbs(denominator, other.denominator);
    bool newNegative = (isNegative != other.isNegative);

    return BigNum(newNumerator, newDenominator, newNegative);
}

BigNum BigNum::operator/(const BigNum& other) const {
    if (other.numerator == "0") 
        throw runtime_error("Error");

    string newNumerator = mulAbs(numerator, other.denominator);
    string newDenominator = mulAbs(denominator, other.numerator);
    bool newNegative = (isNegative != other.isNegative);

    return BigNum(newNumerator, newDenominator, newNegative);
}

string BigNum::format() const {
    string temp = numerator;

    if (temp != "0")
        temp += "000";
    
    string thousandths = divAbs(temp, denominator);

    char thirdDigit = thousandths.back();
    string hundredths = thousandths.substr(0, thousandths.size() - 1);

    if (hundredths.empty()) {
        hundredths = "0";
    }
    if (thirdDigit >= '5') {
        hundredths = addAbs(hundredths, "1");
    }
    hundredths = stripZeros(hundredths);

    string whole, decimal;

    if (hundredths.size() <= 2) {
        whole = "0";
        decimal = string(2 - hundredths.size(), '0') + hundredths;
    } else {
        whole = hundredths.substr(0, hundredths.size() - 2);
        decimal = hundredths.substr(hundredths.size() - 2);
    }

    string result;
    if (decimal == "00") {
        result = whole;
    } else if (decimal.back() == '0') {
        decimal.pop_back();
        result = whole + '.' + decimal;
    } else {
        result = whole + '.' + decimal;
    }
    if (isNegative && result != "0") {
        result = '-' + result;
    }
    return result;
}

bool isUnaryOperator(const string& op) {
    return (op == "+u" || op == "-u");
}

int precedence(const string& op) {
    if (isUnaryOperator(op)) return 3;
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

queue<Token> tokenize(const string& expression) {
    int i = 0;
    queue<Token> tokens;
    bool nextOperand = true;

    while (i < expression.size()) {
        char c = static_cast<unsigned char>(expression[i]);
        if (isspace(c)) {
            i++;
            continue;
        } else if (isdigit(c)) {
            if (!nextOperand)
                throw runtime_error("Error");
            string number;
            while (i < expression.size() && isdigit(static_cast<unsigned char>(expression[i]))) {
                number.push_back(expression[i]);
                i++;
            }
            tokens.push(Token(NUMBER, number));
            nextOperand = false;
            continue;
        } else if (c == '(') {
            if (!nextOperand)
                throw runtime_error("Error");
            tokens.push(Token(LEFT_PAREN, "("));
            nextOperand = true;
            i++;
            continue;
        } else if (c == ')') {
            if (nextOperand)
                throw runtime_error("Error");
            tokens.push(Token(RIGHT_PAREN, ")"));
            nextOperand = false;
            i++;
            continue;
        } else if (c == '*' || c == '/') {
            if (nextOperand) 
                throw runtime_error("Error");
            tokens.push(Token(OPERATOR, string(1, c)));
            nextOperand = true;
            i++;
            continue;
        } else if (c == '+' || c == '-') {
            if (nextOperand) {
                string t;
                if (c == '+') t = "+u";
                else if (c == '-') t = "-u";
                tokens.push(Token(OPERATOR, t));
            } else {
                tokens.push(Token(OPERATOR, string(1, c)));
                nextOperand = true;
            }
            i++; 
            continue;
        } else {
            throw runtime_error("Error");
        }
    }
    if (tokens.empty()) 
        throw runtime_error("Error");
    if (nextOperand)
        throw runtime_error("Error");
    return tokens;
}

queue<Token> toPostfix(queue<Token> tokens) {
    queue<Token> postfix;
    stack<Token> operators;

    while (!tokens.empty()) {
        Token token = tokens.front();
        tokens.pop();

        if (token.type == NUMBER) {
            postfix.push(token);
        } else if (token.type == OPERATOR) {
            while (!operators.empty() && operators.top().type == OPERATOR) {
                string currentOp = token.value;
                string topOp = operators.top().value;

                if (!isUnaryOperator(currentOp) && precedence(currentOp) <= precedence(topOp)) {
                    postfix.push(operators.top());
                    operators.pop();
                } else {
                    break;
                }
            }
            operators.push(token);
        } else if (token.type == LEFT_PAREN) {
            operators.push(token);
        } else if (token.type == RIGHT_PAREN) {
            bool foundLeftParen = false;

            while (!operators.empty()) {
                if (operators.top().type == LEFT_PAREN) {
                    foundLeftParen = true;
                    operators.pop();
                    break;
                }
                postfix.push(operators.top());
                operators.pop();
            }
            if (!foundLeftParen) {
                throw runtime_error("Error");
            }
        }
    }

    while (!operators.empty()) {
        if (operators.top().type == LEFT_PAREN || operators.top().type == RIGHT_PAREN) {
            throw runtime_error("Error");
        }
        postfix.push(operators.top());
        operators.pop();
    }

    return postfix;
}

BigNum evaluatePostfix(queue<Token> postfix) {
    stack<BigNum> num;
    while (!postfix.empty()) {
        Token token = postfix.front();
        if (token.type == NUMBER) {
            num.push(BigNum(token.value));
        } else if (token.type == OPERATOR) {
            if (token.value == "+u" || token.value == "-u") {
                if (num.size() == 0)
                    throw runtime_error("Error");
                if (token.value == "-u") {
                    BigNum temp = num.top();
                    num.pop();
                    num.push(-temp);
                }
            } else {
                if (num.size() < 2)
                    throw runtime_error("Error");

                BigNum temp1 = num.top();
                num.pop();
                BigNum temp2 = num.top();
                num.pop();

                if (token.value == "+") {
                    num.push(temp1 + temp2);
                } else if (token.value == "-") {
                    num.push(temp2 - temp1);
                } else if (token.value == "*") {
                    num.push(temp2 * temp1);
                } else if (token.value == "/") {
                    num.push(temp2 / temp1);
                } else {
                    throw runtime_error("Error");
                }
            }
        } else {
            throw runtime_error("Error");
        }
        postfix.pop();
    }
    if (num.size() != 1) {
        throw runtime_error("Error");
    }

    return num.top();
}

BigNum evaluateExpression(const string& expression) {
    queue<Token> tokens = tokenize(expression);
    queue<Token> postfix = toPostfix(tokens);
    BigNum result = evaluatePostfix(postfix);
    return result;
}