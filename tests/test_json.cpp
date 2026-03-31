#include "json/json.h"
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

TEST(test_null_value) {
    json::Value v1;
    ASSERT_TRUE(v1.isNull());
    ASSERT_EQ(v1.type(), json::Type::Null);
    
    json::Value v2(nullptr);
    ASSERT_TRUE(v2.isNull());
}

TEST(test_bool_value) {
    json::Value v1(true);
    ASSERT_TRUE(v1.isBool());
    ASSERT_EQ(v1.asBool(), true);
    
    json::Value v2(false);
    ASSERT_EQ(v2.asBool(), false);
}

TEST(test_number_value) {
    json::Value v1(42);
    ASSERT_TRUE(v1.isNumber());
    ASSERT_EQ(v1.asNumber(), 42.0);
    
    json::Value v2(3.14);
    ASSERT_EQ(v2.asNumber(), 3.14);
}

TEST(test_string_value) {
    json::Value v1("hello");
    ASSERT_TRUE(v1.isString());
    ASSERT_EQ(v1.asString(), "hello");
    
    std::string str = "world";
    json::Value v2(str);
    ASSERT_EQ(v2.asString(), "world");
}

TEST(test_array_value) {
    json::Array arr;
    arr.push_back(json::Value(1));
    arr.push_back(json::Value(2));
    arr.push_back(json::Value(3));
    
    json::Value v(arr);
    ASSERT_TRUE(v.isArray());
    ASSERT_EQ(v.size(), 3);
    ASSERT_EQ(v[0].asNumber(), 1.0);
    ASSERT_EQ(v[1].asNumber(), 2.0);
    ASSERT_EQ(v[2].asNumber(), 3.0);
}

TEST(test_object_value) {
    json::Object obj;
    obj["name"] = json::Value("Alice"); // 这里调用了移动构造函数
    obj["age"] = json::Value(25); // 这里调用了移动构造函数
    
    json::Value v(obj);
    ASSERT_TRUE(v.isObject());
    ASSERT_EQ(v.size(), 2);
    ASSERT_TRUE(v.has("name"));
    ASSERT_TRUE(v.has("age"));
    ASSERT_FALSE(v.has("email"));
    ASSERT_EQ(v["name"].asString(), "Alice");
    ASSERT_EQ(v["age"].asNumber(), 25.0);
}

TEST(test_copy_constructor) {
    json::Value v1("test");
    json::Value v2(v1);
    
    ASSERT_EQ(v1.asString(), v2.asString());
    ASSERT_EQ(v1, v2);
}

TEST(test_move_constructor) {
    json::Value v1("test");
    json::Value v2(std::move(v1));
    
    ASSERT_TRUE(v1.isNull());  // v1 应该被移动后变为 null
    ASSERT_EQ(v2.asString(), "test");
}

TEST(test_assignment) {
    json::Value v1("hello");
    json::Value v2;
    v2 = v1;
    
    ASSERT_EQ(v1.asString(), v2.asString());
}

TEST(test_type_error) {
    json::Value v(42);
    ASSERT_THROW(v.asString(), json::JsonException);
    ASSERT_THROW(v.asBool(), json::JsonException);
}

TEST(test_array_bounds) {
    json::Array arr;
    arr.push_back(json::Value(1));
    json::Value v(arr);
    
    ASSERT_THROW(v[10], json::JsonException);
}

TEST(test_object_key_not_found) {
    json::Object obj;
    obj["name"] = json::Value("Alice");
    const json::Value v(obj);  // 使用 const 版本
    
    ASSERT_THROW(v["age"], json::JsonException);
}

TEST(test_equality) {
    json::Value v1(42);
    json::Value v2(42);
    json::Value v3(43);
    
    ASSERT_TRUE(v1 == v2);
    ASSERT_FALSE(v1 == v3);
    ASSERT_TRUE(v1 != v3);
}

// ==================== 主函数 ====================

int main() {
    std::cout << "=== JSON 值测试 ===" << std::endl << std::endl;
    
    RUN_TEST(test_null_value);
    RUN_TEST(test_bool_value);
    RUN_TEST(test_number_value);
    RUN_TEST(test_string_value);
    RUN_TEST(test_array_value);
    RUN_TEST(test_object_value);
    RUN_TEST(test_copy_constructor);
    RUN_TEST(test_move_constructor);
    RUN_TEST(test_assignment);
    RUN_TEST(test_type_error);
    RUN_TEST(test_array_bounds);
    RUN_TEST(test_object_key_not_found);
    RUN_TEST(test_equality);
    
    std::cout << std::endl << "所有测试通过！" << std::endl;
    
    return 0;
}
