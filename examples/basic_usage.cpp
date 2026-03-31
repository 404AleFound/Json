#include "json/json.h"
#include "json/parser.h"
#include "json/serializer.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "=== SimpleJSON 基本使用示例 ===" << std::endl << std::endl;
    
    // ==================== 示例 1: 解析简单的 JSON ====================
    std::cout << "示例 1: 解析简单的 JSON 对象" << std::endl;
    std::string json_str1 = R"({"name": "Alice", "age": 25, "active": true})";
    std::cout << "输入: " << json_str1 << std::endl;
    
    try {
        json::Parser parser1(json_str1);
        json::Value value1 = parser1.parse();
        
        std::cout << "姓名: " << value1["name"].asString() << std::endl;
        std::cout << "年龄: " << value1["age"].asNumber() << std::endl;
        std::cout << "活跃: " << (value1["active"].asBool() ? "是" : "否") << std::endl;
    } catch (const json::JsonException& e) {
        std::cerr << "错误: " << e.what() << std::endl;
    }
    
    std::cout << std::endl;
    
    // ==================== 示例 2: 解析数组 ====================
    std::cout << "示例 2: 解析 JSON 数组" << std::endl;
    std::string json_str2 = R"([1, 2, 3, 4, 5])";
    std::cout << "输入: " << json_str2 << std::endl;
    
    try {
        json::Parser parser2(json_str2);
        json::Value value2 = parser2.parse();
        
        std::cout << "数组元素: ";
        for (size_t i = 0; i < value2.size(); ++i) {
            std::cout << value2[i].asNumber();
            if (i < value2.size() - 1) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    } catch (const json::JsonException& e) {
        std::cerr << "错误: " << e.what() << std::endl;
    }
    
    std::cout << std::endl;
    
    // ==================== 示例 3: 解析嵌套的 JSON ====================
    std::cout << "示例 3: 解析嵌套的 JSON" << std::endl;
    std::string json_str3 = R"({
        "user": {
            "name": "Bob",
            "email": "bob@example.com"
        },
        "scores": [85, 90, 78]
    })";
    std::cout << "输入: " << json_str3 << std::endl;
    
    try {
        json::Parser parser3(json_str3);
        json::Value value3 = parser3.parse();
        
        std::cout << "用户名: " << value3["user"]["name"].asString() << std::endl;
        std::cout << "邮箱: " << value3["user"]["email"].asString() << std::endl;
        
        std::cout << "分数: ";
        const json::Array& scores = value3["scores"].asArray();
        for (size_t i = 0; i < scores.size(); ++i) {
            std::cout << scores[i].asNumber();
            if (i < scores.size() - 1) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    } catch (const json::JsonException& e) {
        std::cerr << "错误: " << e.what() << std::endl;
    }
    
    std::cout << std::endl;
    
    // ==================== 示例 4: 构造 JSON 并序列化 ====================
    std::cout << "示例 4: 构造 JSON 对象并序列化" << std::endl;
    
    json::Object person;
    person["name"] = json::Value("Charlie");
    person["age"] = json::Value(30);
    person["city"] = json::Value("Beijing");
    
    json::Array hobbies;
    hobbies.push_back(json::Value("reading"));
    hobbies.push_back(json::Value("coding"));
    hobbies.push_back(json::Value("gaming"));
    person["hobbies"] = json::Value(hobbies);
    
    json::Value person_value(person);
    
    // 紧凑格式
    json::Serializer serializer1(false);
    std::cout << "紧凑格式: " << serializer1.serialize(person_value) << std::endl;
    
    // 美化格式
    json::Serializer serializer2(true, 2);
    std::cout << "美化格式:" << std::endl;
    std::cout << serializer2.serialize(person_value) << std::endl;
    
    std::cout << std::endl;
    
    // ==================== 示例 5: 错误处理 ====================
    std::cout << "示例 5: 错误处理" << std::endl;
    std::string invalid_json = R"({"name": "Invalid", "age": })";
    std::cout << "输入: " << invalid_json << std::endl;
    
    try {
        json::Parser parser5(invalid_json);
        json::Value value5 = parser5.parse();
    } catch (const json::JsonException& e) {
        std::cout << "捕获到异常: " << e.what() << std::endl;
    }
    
    std::cout << std::endl;
    std::cout << "=== 示例结束 ===" << std::endl;
    
    return 0;
}