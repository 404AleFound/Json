#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include "json.h"
#include <string>

namespace json {

class Parser {
public:
    explicit Parser(const std::string& input);
    Value parse();
private:
    std::string input_;
    size_t pos_;

    char peek() const;
    char next();
    void skipWhitespace();
    bool match(char expected);

    Value parseValue();
    Value parserNull();
    Value parserBool();
    Value parserString();
    Value parserNumber();
    Value parserArray();
    Value parserObject();

    [[noreturn]] void error(const std::string& msg);
};

}

#endif