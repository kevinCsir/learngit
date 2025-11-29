cmake_minimum_required(VERSION 3.10)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


project(MyProject)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找 OpenCV
find_package(OpenCV REQUIRED)

# 包含头文件目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${OpenCV_INCLUDE_DIRS})

# 添加可执行文件，把 ThreadPool.cpp 加进去
add_executable(MyProject main.cpp ThreadPool.cpp)

# 链接 OpenCV 库
target_link_libraries(MyProject ${OpenCV_LIBS})
