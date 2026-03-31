#include "json/serializer.h"
#include <iomanip>
#include <json/json.h>
namespace json
{

Serializer::Serializer(bool pretty, int indent) : 
    pretty_(pretty), indent_(indent), current_indent_(0) {};

std::string Serializer::serialize(const Value& value) {
    std::ostringstream oss;
    current_indent_ = 0;
    serializeValue(value, oss);
    return oss.str();
};


void Serializer::serializeValue(const Value& value, std::ostringstream& oss) {
    switch (value.type()) {
        case Type::Null:
            oss << "null";
            break;
        case Type::Boolean:
            oss << (value.asBool() ? "true" : "false");
            break;
        case Type::Number: {
            double num = value.asNumber();
            if (num == static_cast<int>(num)) {
                oss << static_cast<int>(num);
            } else {
                oss << num;
            }
            break;
        }
        case Type::String:
            serializeString(value.asString(), oss);
            break;
        case Type::Array:
            serializeArray(value.asArray(), oss);
            break;
        case Type::Object:
            serializeObject(value.asObject(), oss);
            break;
    }
};


void Serializer::serializeString(const std::string& str, std::ostringstream& oss) {
    oss << '"';
    for (char c : str) {
        switch (c) {
        case '"':   oss << "\\\""; break;
        case '\\':  oss << "\\\\"; break;
        case '\b':  oss << "\\\b"; break;
        case '\f':  oss << "\\\f"; break;
        case '\n':  oss << "\\\n"; break;
        case '\r':  oss << "\\\r"; break;
        case '\t':  oss << "\\\t"; break;
        default:
            if (c < 0x20) {
                oss << "\\u" << std::hex << std::setw(4) 
                    << std::setfill('0') << static_cast<int>(c);
            } else {
                oss << c;
            }
            break;
        }
    }
    oss << '"';
};
void Serializer::serializeArray(const Array& arr, std::ostringstream& oss) {
    oss << "[";
    if (!arr.empty()) {
        if (pretty_) {
            current_indent_ += indent_;
            writeNewline(oss);
        }

        for (size_t i = 0; i < arr.size();i++) {
            if (pretty_) {
                writeIndent(oss);
            }

            serializeValue(arr[i], oss);

            if (i < arr.size() - 1) {
                oss << ',';
                if (pretty_) {
                    writeNewline(oss);
                }
            }
        }   
        if (pretty_) {
            current_indent_ -= indent_;
            writeNewline(oss);
            writeIndent(oss);
        }
    }
    oss << "]";
};
void Serializer::serializeObject(const Object& obj, std::ostringstream& oss) {
    oss << '{';
    if (!obj.empty()) {
        if (pretty_) {
            current_indent_ += indent_;
            writeNewline(oss);
        }

        size_t count = 0;
        for (const auto& pair: obj) {
            if (pretty_) {
                writeIndent(oss);
            }

            serializeString(pair.first, oss);
            oss << ':';

            if (pretty_) {
                oss << ' ';
            }

            serializeValue(pair.second, oss);

            if (++count < obj.size()) {
                oss << ',';
                if (pretty_) {
                    writeNewline(oss);
                }
            }
        }

        if (pretty_) {
            current_indent_ -= indent_;
            writeNewline(oss);
            writeIndent(oss);
        }
    }
    oss << '}';
}

void Serializer::writeIndent(std::ostringstream& oss) {
    if (pretty_) {
        for (int i = 0; i < current_indent_; i++) {
            oss << ' ';
        }
    }
}
void Serializer::writeNewline(std::ostringstream& oss) {
    if (pretty_) {
        oss << '\n';
    }
};

} // namespace json
