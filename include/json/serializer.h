#ifndef JSON_SERIALIZER_H
#define JSON_SERIALIZER_H

#include "json.h"
#include <string>
#include <sstream>

namespace json
{

class Serializer {
public:
    Serializer(bool pretty = false, int indent = 2);

    std::string serialize(const Value& value);
private:
    bool pretty_;
    int indent_;
    int current_indent_;

    void serializeValue(const Value& value, std::ostringstream& oss);
    void serializeString(const std::string& str, std::ostringstream& oss);
    void serializeArray(const Array& str, std::ostringstream& oss);
    void serializeObject(const Object& obj, std::ostringstream& oss);

    void writeIndent(std::ostringstream& oss);
    void writeNewline(std::ostringstream& oss);
};

} // namespace json

#endif