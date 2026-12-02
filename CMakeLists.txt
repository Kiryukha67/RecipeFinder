cmake_minimum_required(VERSION 3.16)
project(RecipeFinderLogic LANGUAGES CXX)

# Windows Forms: відкрийте RecipeFinder.sln. CMake перевіряє лише логіку.
add_executable(RecipeFinderLogicTests
    tests/RecipeLogicTests.cpp SampleRecipes.cpp SampleRecipes.h
    Recipe.cpp Recipe.h
    Soup.cpp Soup.h
    MainDish.cpp MainDish.h
    Dessert.cpp Dessert.h
    RecipeBook.cpp RecipeBook.h
)
target_include_directories(RecipeFinderLogicTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
set_target_properties(RecipeFinderLogicTests PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
if(MSVC)
    target_compile_options(RecipeFinderLogicTests PRIVATE /utf-8 /W4 /permissive-)
else()
    target_compile_options(RecipeFinderLogicTests PRIVATE -Wall -Wextra -Wpedantic)
endif()
enable_testing()
add_test(NAME RecipeLogic COMMAND RecipeFinderLogicTests)
