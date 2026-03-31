#include "json/json.h"
#include <cstring>

namespace json {

// ==================== 构造函数 ====================

Value::Value() 
    : type_(Type::Null) {}

Value::Value(std::nullptr_t) 
    : type_(Type::Null) {}

Value::Value(bool b) 
    : type_(Type::Boolean), bool_value_(b) {}

Value::Value(int n) 
    : type_(Type::Number), number_value_(n) {}

Value::Value(double n) 
    : type_(Type::Number), number_value_(n) {}

Value::Value(const std::string& str) 
    : type_(Type::String), string_value_(new std::string(str)) {}

Value::Value(const char* c) 
    : type_(Type::String), string_value_(new std::string(c)) {}

Value::Value(const Array& arr)
    : type_(Type::Array), array_value_(new Array(arr)) {}
    
Value::Value(const Object& obj)
    : type_(Type::Object), object_value_(new Object(obj)) {}

// ==================== 拷贝构造和赋值 ====================

Value::Value(const Value& other): type_(Type::Null) {
    copy(other);
}

Value& Value::operator=(const Value& other) {
    if (this != &other) {
        clear();
        copy(other);
    }
    return *this;
};

// ==================== 移动构造和赋值 ====================

Value::Value(Value&& other) noexcept : type_(other.type_)  {
    switch (type_) {
        case Type::Null:
            break;
        case Type::Boolean:
            bool_value_ = other.bool_value_;
            break;
        case Type::Number:
            number_value_ = other.number_value_;
            break;
        case Type::String:
            string_value_ = other.string_value_;
            other.string_value_ = nullptr;
            break;
        case Type::Array:
            array_value_ = other.array_value_;
            other.array_value_ = nullptr;
            break;
        case Type::Object:
            object_value_ = other.object_value_;
            other.object_value_ = nullptr;
            break;
    }
    other.type_ = Type::Null;
};


Value& Value::operator=(Value&& other) noexcept {
    if (this != &other) {
        clear();
        type_ = other.type_;
        switch (type_) {
            case Type::Null:
                break;
            case Type::Boolean:
                bool_value_ = other.bool_value_;
                break;
            case Type::Number:
                number_value_ = other.number_value_;
                break;
            case Type::String:
                string_value_ = other.string_value_;
                other.string_value_ = nullptr;
                break;
            case Type::Array:
                array_value_ = other.array_value_;
                other.array_value_ = nullptr;
                break;
            case Type::Object:
                object_value_ = other.object_value_;
                other.object_value_ = nullptr;
                break;
        }
        other.type_ = Type::Null;
    }
    return *this;
}

// ==================== 析构函数 ====================

Value::~Value() {
    clear();
}

// ==================== 类型转换 ====================

bool Value::asBool() const {
    if (type_ != Type::Boolean) {
        throw JsonException("Value is not a boolean");
    }
    return bool_value_;
};
double Value::asNumber() const {
    if (type_ != Type::Number) {
        throw JsonException("Value is not a number");
    }
    return number_value_;
};
const std::string& Value::asString() const {
    if (type_ != Type::String) {
        throw JsonException("Value is not a string");
    }
    return *string_value_;
}
const Array& Value::asArray() const {
    if (type_ != Type::Array) {
        throw JsonException("Value is not an array");
    }
    return *array_value_;
};
const Object& Value::asObject() const {
    if (type_ != Type::Object) {
        throw JsonException("Value is not an object");
    }
    return *object_value_;
};

// ==================== 数组访问 ====================

Value& Value::operator[](size_t index) {
    if (type_ != Type::Array) {
        throw JsonException("Value is not an array");
    }
    if (index >= array_value_->size()) {
        throw JsonException("Array index out of bounds");
    }
    return (*array_value_)[index];
}

const Value& Value::operator[](size_t index) const {
    if (type_ != Type::Array) {
        throw JsonException("Value is not an array");
    }
    if (index >= array_value_->size()) {
        throw JsonException("Array index out of bounds");
    }
    return (*array_value_)[index];
}

size_t Value::size() const {
    if (type_ == Type::Array) {
        return array_value_->size();
    } else if (type_ == Type::Object){
        return object_value_->size();
    }
    throw JsonException("Value is not an array or object");
};

// ==================== 对象访问 ====================

Value& Value::operator[](const std::string& key) {
    if (type_ != Type::Object) {
        throw JsonException("Value is not an object");
    }
    return (*object_value_)[key];
};
const Value& Value::operator[](const std::string& key) const {
    if (type_ != Type::Object) {
        throw JsonException("Value is not an object");
    }
    auto it = object_value_->find(key);
    if (it == object_value_->end()) {
        throw JsonException("Key not found: " + key);
    }
    return it->second;
};

bool Value::has(const std::string& key) const {
    if (type_ != Type::Object) {
        return false;
    }
    return object_value_->find(key) != object_value_->end();
}

// ==================== 比较运算符 ====================

bool Value::operator==(const Value& other) const {
    if (type_ != other.type_) return false;
    switch (type_)
    {
    case Type::Null:
        return true;
    case Type::Boolean:
        return bool_value_ == other.bool_value_;
    case Type::Number:
        return number_value_ == other.number_value_;
    case Type::String:
        return *string_value_ == *(other.string_value_);
    case Type::Array:
        return *array_value_ == *(other.array_value_);
    case Type::Object:
        return *object_value_ == *(other.object_value_);
    }
    return false;
};
bool Value::operator!=(const Value& other) const {
    return !(*this == other);
};

// ==================== 辅助函数 ====================

void Value::clear() {
    switch (type_) {
        case Type::String:
            delete string_value_;
            break;
        case Type::Array:
            delete array_value_;
            break;
        case Type::Object:
            delete object_value_;
            break;
        default:
            break;
    }
    type_ = Type::Null;
};
void Value::copy(const Value& other) {
    type_ = other.type_;
    switch (type_) {
        case Type::Null:
            break;
        case Type::Boolean:
            bool_value_ = other.bool_value_;
            break;
        case Type::Number:
            number_value_ = other.number_value_;
            break;
        case Type::String:
            string_value_ = new std::string(*other.string_value_);
            break;
        case Type::Array:
            array_value_ = new Array(*other.array_value_);
            break;
        case Type::Object:
            object_value_ = new Object(*other.object_value_);
            break;
    }
};

}


