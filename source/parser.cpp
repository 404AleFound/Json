#include "json/parser.h"
#include <cctype>
#include <sstream>

namespace json{

Parser::Parser(const std::string& input) : input_(input), pos_(0) {}

Value Parser::parse() {
    skipWhitespace();
    Value res = parseValue();
    skipWhitespace();

    if (pos_ < input_.size()) {
        error("Unexpected characters after JSON value");
    }
    return res;
}

// ==================================================
char Parser::peek() const {
    if (pos_ >= input_.size()) return '\0';
    return input_[pos_];
};

char Parser::next() {
    if (pos_ >= input_.size()) return '\0';
    return input_[pos_++];
};

void Parser::skipWhitespace() {
    while (pos_ < input_.size() && std::isspace(input_[pos_])) pos_++;
};

bool Parser::match(char expected) {
    if (peek() == expected) {
        next();
        return true;
    }
    return false;
};


// ==================================================
Value Parser::parseValue() {
    skipWhitespace();
    char c = peek();
    switch (c) {
    case 'n':
        return parserNull();
    case 't':case 'f':
        return parserBool();
    case '"':
        return parserString();
    case '[':
        return parserArray();
    case '{':
        return parserObject();
    case '-': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9': case '0':
        return parserNumber();
    default:
        error("Unexpected character: " + std::string(1, c));
    }
};
Value Parser::parserNull() {
    if (next() == 'n' && next() == 'u' && next() == 'l' && next() == 'l') {
        return Value(nullptr);
    }
    error("Invalid null value");
};
Value Parser::parserBool() {
    if (peek() == 't') {
        if (next() == 't' && next() == 'r' && 
            next() == 'u' && next() == 'e') return Value(true);
        error("Invalid boolean value");
    } else {
        if (next() == 'f' && next() == 'a' && next() == 'l' && 
            next() == 's' && next() == 'e') return Value(false);
        error("Invalid boolean value");
    }
};
Value Parser::parserNumber() {
    size_t start = pos_;

    if (peek() == '-') next();

    if (peek() == '0') {
        next();
    } else if (std::isdigit(peek())) {
        while (std::isdigit(peek())) {
            next();
        }
    } else {
        error("Invalid number");
    }

    if (peek() == '.') {
        next();
        if (!std::isdigit(peek())) {
            error("Invalid number: expected digit after decimal point");
        }
        while (std::isdigit(peek())) {
            next();
        }
    }

    if (peek() == 'e' || peek() == 'E') {
        next();
        if (peek() == '+' || peek() == '-') {
            next();
        }
        if (!std::isdigit(peek())) {
            error("Invalid number: expected digit in exponent");
        }
        while (std::isdigit(peek())) {
            next();
        }
    }
    std::string num_str = input_.substr(start, pos_ - start);
    return Value(std::stod(num_str));
};
Value Parser::parserString() {
    if (next() != '"') {
        error("Expected '\"'");
    }

    std::string res;

    while (peek() != '"' && peek() != '\0') {
        char c = next();
        if (c == '\\') {
            char escaped = next();
            switch (escaped) {
            case '"':   res += '"';     break;
            case '\\':  res += '\\';    break;
            case '/':   res += '/';     break;
            case 'b':   res += '\b';    break;
            case 'f':   res += '\f';    break;
            case 'n':   res += '\n';    break;
            case 'r':   res += '\r';    break;
            case 't':   res += '\t';    break;
            default:
                error("Invalid escape sequence");
            }
        } else {
            res += c;
        }
    }

    if (next() != '"') {
        error("Unterminated string");
    }
    return Value(res);
};

Value Parser::parserArray() {
    if (next() != '[') {
        error("Expected [");
    }

    Array arr;
    skipWhitespace();

    // empty array
    if (peek() == ']') {
        next();
        return Value(arr);
    }

    while (true) {
        arr.push_back(parseValue());
        if (peek() == ']') {
            next();
            break;
        }

        if (peek() != ',') {
            error("Expected ',' or ']' in array");
        }
        next();
        skipWhitespace();
    }
    return Value(arr);
};
Value Parser::parserObject() {
    if (next() != '{') {
        error("Expected '{'");
    }

    Object obj;
    skipWhitespace();
    
    // empty obj
    if (peek() == '}') {
        next();
        return Value(obj);
    }
    
    while (true) {
        skipWhitespace();
        if (peek() != '"') {
            error("Expected string key in object");
        }
        std::string key = parserString().asString();

        skipWhitespace();
        if (peek() != ':') {
            error("Expected ':' after object key");
        }
        next();

        obj[key] = parseValue();
        skipWhitespace();

        if (peek() == '}') {
            next();
            break;
        }

        if (peek() != ',') {
            error("Expected ',' or '}' in object");
        }
        next();
    }
    return Value(obj);
};

[[noreturn]] void Parser::error(const std::string& msg) {
    std::ostringstream oss;
    oss << "Parse error at position " << pos_ << ": " << msg;
    throw JsonException(oss.str());
};

}
