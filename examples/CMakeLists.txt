# 添加示例可执行文件
add_executable(basic_usage basic_usage.cpp)

# 链接 JSON 库
target_link_libraries(basic_usage simplejson)