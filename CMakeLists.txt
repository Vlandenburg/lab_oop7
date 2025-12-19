cmake_minimum_required(VERSION 3.14) # Рекомендуется 3.14 для нормальной работы FetchContent
project(oop_lab7)

# Устанавливаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Находим пакет для работы с многопоточностью
find_package(Threads REQUIRED)

# 1. ОСНОВНОЕ ПРИЛОЖЕНИЕ (lab7)
add_executable(lab7 
    main.cpp
    NPC.h
    Visitor.h
    Factory.h
    Observer.h
)
target_link_libraries(lab7 PRIVATE Threads::Threads)

# 2. ПОДКЛЮЧЕНИЕ GOOGLE TEST
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

# 3. НАСТРОЙКА ТЕСТОВ
enable_testing() # Активируем CTest
include(GoogleTest) # Подключаем модуль интеграции

# Создаем исполняемый файл для тестов
add_executable(runTests 
    tests.cpp
    # Если в тестах нужны реализации методов, убедись, что они видны компилятору
)

# Линкуем библиотеки
target_link_libraries(runTests PRIVATE 
    gtest 
    gtest_main 
    Threads::Threads
)

# Автоматический поиск тестов в скомпилированном файле
gtest_discover_tests(runTests)

# Если используешь математику на Linux
if(UNIX AND NOT APPLE)
    target_link_libraries(lab7 PRIVATE m)
    target_link_libraries(runTests PRIVATE m)
endif()