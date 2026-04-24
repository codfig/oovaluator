#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>

class Number {
public:
    explicit Number(int value = 0) : value_(value) {
        if (value_ < 0) {
            throw std::invalid_argument("number cannot be negative");
        }
    }

    int value() const {
        return value_;
    }

private:
    int value_;
};

class Operation {
public:
    explicit Operation(char symbol = '+') : symbol_(symbol) {
        if (symbol_ != '+' && symbol_ != '-') {
            throw std::invalid_argument("operation must be + or -");
        }
    }

    int apply(int left, int right) const {
        if (symbol_ == '+') {
            return left + right;
        }
        return left - right;
    }

private:
    char symbol_;
};

class Expression {
public:
    Expression() : type_(Type::Number), number_(0), operation_('+'), left_(nullptr), right_(nullptr) {}

    explicit Expression(const Number& number)
        : type_(Type::Number), number_(number), operation_('+'), left_(nullptr), right_(nullptr) {}

    Expression(const Expression& left, const Operation& operation, const Expression& right)
        : type_(Type::Operation), number_(0), operation_(operation), left_(new Expression(left)), right_(new Expression(right)) {}

    Expression(const Expression& other)
        : type_(other.type_), number_(other.number_), operation_(other.operation_), left_(nullptr), right_(nullptr) {
        if (other.left_ != nullptr) {
            left_ = new Expression(*other.left_);
        }
        if (other.right_ != nullptr) {
            right_ = new Expression(*other.right_);
        }
    }

    Expression& operator=(const Expression& other) {
        if (this == &other) {
            return *this;
        }

        delete left_;
        delete right_;

        type_ = other.type_;
        number_ = other.number_;
        operation_ = other.operation_;
        left_ = nullptr;
        right_ = nullptr;

        if (other.left_ != nullptr) {
            left_ = new Expression(*other.left_);
        }
        if (other.right_ != nullptr) {
            right_ = new Expression(*other.right_);
        }

        return *this;
    }

    ~Expression() {
        delete left_;
        delete right_;
    }

    int evaluate() const {
        if (type_ == Type::Number) {
            return number_.value();
        }
        return operation_.apply(left_->evaluate(), right_->evaluate());
    }

private:
    enum class Type {
        Number,
        Operation
    };

    Type type_;
    Number number_;
    Operation operation_;
    Expression* left_;
    Expression* right_;
};

class Parser {
public:
    explicit Parser(std::string text) : text_(std::move(text)), position_(0) {}

    Expression parse() {
        Expression expression = parseExpression();
        skipSpaces();
        if (position_ != text_.size()) {
            throw std::runtime_error("unexpected character at end");
        }
        return expression;
    }

private:
    Expression parseExpression() {
        Expression left = parsePrimary();

        while (true) {
            skipSpaces();
            if (!hasMore() || (peek() != '+' && peek() != '-')) {
                break;
            }

            Operation operation(read());
            Expression right = parsePrimary();
            left = Expression(left, operation, right);
        }

        return left;
    }

    Expression parsePrimary() {
        skipSpaces();
        if (!hasMore()) {
            throw std::runtime_error("unexpected end of input");
        }

        if (peek() == '(') {
            read();
            Expression inner = parseExpression();
            skipSpaces();
            if (!hasMore() || read() != ')') {
                throw std::runtime_error("missing closing parenthesis");
            }
            return inner;
        }

        return Expression(parseNumber());
    }

    Number parseNumber() {
        skipSpaces();
        if (!hasMore() || !std::isdigit(static_cast<unsigned char>(peek()))) {
            throw std::runtime_error("expected a positive integer");
        }

        int value = 0;
        while (hasMore() && std::isdigit(static_cast<unsigned char>(peek()))) {
            value = (value * 10) + (read() - '0');
        }

        return Number(value);
    }

    void skipSpaces() {
        while (hasMore() && std::isspace(static_cast<unsigned char>(peek()))) {
            ++position_;
        }
    }

    bool hasMore() const {
        return position_ < text_.size();
    }

    char peek() const {
        return text_[position_];
    }

    char read() {
        return text_[position_++];
    }

    std::string text_;
    std::size_t position_;
};

Expression parse(const std::string& text) {
    Parser parser(text);
    return parser.parse();
}

int main() {
    std::cout << "Enter an expression with positive integers, +, -, and parentheses:\n";

    std::string line;
    std::getline(std::cin, line);

    try {
        Expression expression = parse(line);
        std::cout << "Result: " << expression.evaluate() << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
