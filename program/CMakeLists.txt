# CMakeList.txt: проект CMake для program; включите исходный код и определения,
# укажите здесь логику для конкретного проекта.
#

# Добавьте источник в исполняемый файл этого проекта.
add_executable (program "program.cpp" "program.h" )

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET program PROPERTY CXX_STANDARD 20)
endif()

# TODO: Добавьте тесты и целевые объекты, если это необходимо.
