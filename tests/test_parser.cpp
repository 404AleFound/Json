#include "json/parser.h"
#include <iostream>
#include <cassert>

// 简单的测试框架宏
#define TEST(name) void name()
#define ASSERT_TRUE(expr) assert(expr)
#define ASSERT_FALSE(expr) assert(!(expr))
#define ASSERT_EQ(a, b) assert((a) == (b))
#define ASSERT_THROW(expr, exception) \
    do { \
        bool caught = false; \
        try { expr; } \
        catch (const exception&) { caught = true; } \
        assert(caught); \
    } while(0)

#define RUN_TEST(test) \
    do { \
        std::cout << "运行测试: " << #test << "..."; \
        test(); \
        std::cout << " 通过" << std::endl; \
    } while(0)

// ==================== 测试用例 ====================

TEST(test_parse_null) {
    json::Parser parser("null");
    json::Value v = parser.parse();
    ASSERT_TRUE(v.isNull());
}

TEST(test_parse_bool) {
    json::Parser parser1("true");
    json::Value v1 = parser1.parse();
    ASSERT_TRUE(v1.isBool());
    ASSERT_EQ(v1.asBool(), true);
    
    json::Parser parser2("false");
    json::Value v2 = parser2.parse();
    ASSERT_EQ(v2.asBool(), false);
}

TEST(test_parse_number) {
    json::Parser parser1("42");
    json::Value v1 = parser1.parse();
    ASSERT_TRUE(v1.isNumber());
    ASSERT_EQ(v1.asNumber(), 42.0);
    
    json::Parser parser2("3.14");
    json::Value v2 = parser2.parse();
    ASSERT_EQ(v2.asNumber(), 3.14);
    
    json::Parser parser3("-10");
    json::Value v3 = parser3.parse();
    ASSERT_EQ(v3.asNumber(), -10.0);
    
    json::Parser parser4("1.5e2");
    json::Value v4 = parser4.parse();
    ASSERT_EQ(v4.asNumber(), 150.0);
}

TEST(test_parse_string) {
    json::Parser parser1(R"("hello")");
    json::Value v1 = parser1.parse();
    ASSERT_TRUE(v1.isString());
    ASSERT_EQ(v1.asString(), "hello");
    
    json::Parser parser2(R"("hello\nworld")");
    json::Value v2 = parser2.parse();
    ASSERT_EQ(v2.asString(), "hello\nworld");
    
    json::Parser parser3(R"("quote: \"test\"")");
    json::Value v3 = parser3.parse();
    ASSERT_EQ(v3.asString(), "quote: \"test\"");
}

TEST(test_parse_array) {
    json::Parser parser1("[]");
    json::Value v1 = parser1.parse();
    ASSERT_TRUE(v1.isArray());
    ASSERT_EQ(v1.size(), 0);
    
    json::Parser parser2("[1, 2, 3]");
    json::Value v2 = parser2.parse();
    ASSERT_EQ(v2.size(), 3);
    ASSERT_EQ(v2[0].asNumber(), 1.0);
    ASSERT_EQ(v2[1].asNumber(), 2.0);
    ASSERT_EQ(v2[2].asNumber(), 3.0);
    
    json::Parser parser3(R"(["a", "b", "c"])");
    json::Value v3 = parser3.parse();
    ASSERT_EQ(v3[0].asString(), "a");
    ASSERT_EQ(v3[1].asString(), "b");
    ASSERT_EQ(v3[2].asString(), "c");
}

TEST(test_parse_object) {
    // std::cout << 1 << std::endl;
    json::Parser parser1("{}");
    json::Value v1 = parser1.parse();
    ASSERT_TRUE(v1.isObject());
    ASSERT_EQ(v1.size(), 0);
    // std::cout << 2 << std::endl;
    json::Parser parser2(R"({"name": "Alice", "age": 25})");
    json::Value v2 = parser2.parse();
    ASSERT_EQ(v2.size(), 2);
    ASSERT_EQ(v2["name"].asString(), "Alice");
    ASSERT_EQ(v2["age"].asNumber(), 25.0);
}

TEST(test_parse_nested) {
    std::string json_str = R"({
        "user": {
            "name": "Bob",
            "age": 30
        },
        "scores": [85, 90, 78],
        "active": true
    })";
    
    json::Parser parser(json_str);
    json::Value v = parser.parse();
    
    ASSERT_TRUE(v.isObject());
    ASSERT_EQ(v["user"]["name"].asString(), "Bob");
    ASSERT_EQ(v["user"]["age"].asNumber(), 30.0);
    ASSERT_EQ(v["scores"].size(), 3);
    ASSERT_EQ(v["scores"][0].asNumber(), 85.0);
    ASSERT_EQ(v["active"].asBool(), true);
}

TEST(test_parse_whitespace) {
    json::Parser parser("  \n\t  42  \n  ");
    json::Value v = parser.parse();
    ASSERT_EQ(v.asNumber(), 42.0);
}

TEST(test_parse_error_invalid_value) {
    json::Parser parser("invalid");
    ASSERT_THROW(parser.parse(), json::JsonException);
}

TEST(test_parse_error_unterminated_string) {
    json::Parser parser(R"("unterminated)");
    ASSERT_THROW(parser.parse(), json::JsonException);
}

TEST(test_parse_error_invalid_array) {
    json::Parser parser("[1, 2,]");
    ASSERT_THROW(parser.parse(), json::JsonException);
}

TEST(test_parse_error_invalid_object) {
    json::Parser parser(R"({"key": })");
    ASSERT_THROW(parser.parse(), json::JsonException);
}

TEST(test_parse_error_extra_characters) {
    json::Parser parser("42 extra");
    ASSERT_THROW(parser.parse(), json::JsonException);
}

// ==================== 主函数 ====================

int main() {
    std::cout << "=== JSON 解析器测试 ===" << std::endl << std::endl;
    
    RUN_TEST(test_parse_null);
    RUN_TEST(test_parse_bool);
    RUN_TEST(test_parse_number);
    RUN_TEST(test_parse_string);
    RUN_TEST(test_parse_array);
    RUN_TEST(test_parse_object);
    RUN_TEST(test_parse_nested);
    RUN_TEST(test_parse_whitespace);
    RUN_TEST(test_parse_error_invalid_value);
    RUN_TEST(test_parse_error_unterminated_string);
    RUN_TEST(test_parse_error_invalid_array);
    RUN_TEST(test_parse_error_invalid_object);
    RUN_TEST(test_parse_error_extra_characters);
    
    std::cout << std::endl << "所有测试通过！" << std::endl;
    
    return 0;
}
