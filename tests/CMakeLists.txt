# 添加测试可执行文件
add_executable(test_json test_json.cpp)
target_link_libraries(test_json simplejson)

add_executable(test_parser test_parser.cpp)
target_link_libraries(test_parser simplejson)

add_test(NAME JsonValueTests COMMAND test_json)
add_test(NAME JsonParserTests COMMAND test_parser)