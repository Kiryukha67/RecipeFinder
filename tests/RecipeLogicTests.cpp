#include "SampleRecipes.h"

#include <iostream>
#include <stdexcept>
#include <type_traits>

void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

int main() {
    static_assert(std::is_abstract<Recipe>::value, "Recipe must be abstract");
    static_assert(std::has_virtual_destructor<Recipe>::value, "Virtual destructor required");
    try {
        RecipeBook book;
        addDefaultRecipes(book);
        check(book.getRecipes().size() == 9, "Expected nine recipes");
        check(book.getProducts().size() == 17, "Expected 17 unique products");
        for (const auto& category : {"Супи", "Основні страви", "Десерти"}) {
            const auto recipes = book.filterByCategory(category);
            check(recipes.size() == 3, "Expected three recipes per category");
            for (const Recipe* recipe : recipes) {
                check(recipe->getCategory() == category, "Polymorphic category mismatch");
            }
        }
        check(book.filterByCategory("").empty(), "Unknown category must be empty");
        check(book.findAvailableRecipes(book.getProducts()).size() == 9, "All recipes must be available");
        check(book.findAvailableRecipes({}).empty(), "No products must give no recipes");
        for (const auto& recipe : book.getRecipes()) {
            auto products = recipe->getIngredients();
            check(recipe->canCook(products), "Complete set must work");
            check(recipe->getMissingIngredients(products).empty(), "Nothing should be missing");
            const auto removed = products.back();
            products.pop_back();
            check(!recipe->canCook(products), "Incomplete set must fail");
            check(recipe->getMissingIngredients(products) == std::vector<std::string>{removed},
                  "Exactly the removed ingredient must be missing");
            products.push_back(removed);
            products.push_back(removed);
            products.push_back("зайвий продукт");
            check(recipe->canCook(products), "Duplicates and extras must be allowed");
            const auto description = recipe->showRecipe();
            check(description.find(recipe->getName()) != std::string::npos, "Missing name");
            check(description.find(recipe->getCategory()) != std::string::npos, "Missing category");
            check(description.find("Час приготування:") != std::string::npos, "Missing time");
            check(description.find("Кроки приготування:") != std::string::npos, "Missing steps");
            for (const auto& ingredient : recipe->getIngredients()) {
                check(description.find(ingredient) != std::string::npos, "Missing ingredient");
            }
        }
        std::cout << "All recipe logic checks passed.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
