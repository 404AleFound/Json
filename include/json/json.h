#ifndef JSON_JSON_H
#define JSON_JSON_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <stdexcept>

namespace json{

class Value;

enum class Type {
    Null,
    Boolean,
    Number,
    String,
    Array,
    Object
};

using Array = std::vector<Value>;
using Object = std::map<std::string, Value>;


class Value{
public:
    Value(); 
    Value(std::nullptr_t);    
    Value(bool b);
    Value(int n);
    Value(double n);
    Value(const std::string& str);
    Value(const char* c);
    Value(const Array& arr);
    Value(const Object& obj);

    Value(const Value& other);
    Value& operator=(const Value& other);

    Value(Value&& other) noexcept;
    Value& operator=(Value&& other) noexcept;

    ~Value();

    Type type() const { return type_;}
    bool isNull() const { return type_ == Type::Null;}
    bool isBool() const { return type_ == Type::Boolean;}
    bool isNumber() const { return type_ == Type::Number;}
    bool isString() const { return type_ == Type::String;}
    bool isArray() const { return type_ == Type::Array;}
    bool isObject() const { return type_ == Type::Object;}

    bool asBool() const;
    double asNumber() const;
    const std::string& asString() const;
    const Array& asArray() const;
    const Object& asObject() const;

    Value& operator[](size_t index);
    const Value& operator[](size_t index) const;
    size_t size() const;

    Value& operator[](const std::string& key);
    const Value& operator[](const std::string& key) const;
    bool has(const std::string& key) const;

    bool operator==(const Value& other) const;
    bool operator!=(const Value& other) const;

private:
    Type type_;

    union {
        bool bool_value_;
        double number_value_;
        std::string* string_value_;
        Array* array_value_;
        Object* object_value_;
    };

    void clear();
    void copy(const Value& other);
};

class JsonException : public std::runtime_error {
public:
    explicit JsonException(const std::string& msg) 
        : std::runtime_error(msg) {}
};

};

#endif