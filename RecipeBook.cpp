#include "RecipeBook.h"

#include <algorithm>
#include <utility>

void RecipeBook::addRecipe(std::unique_ptr<Recipe> recipe) {
    if (recipe) {
        recipes.push_back(std::move(recipe));
    }
}

const std::vector<std::unique_ptr<Recipe>>& RecipeBook::getRecipes() const {
    return recipes;
}

std::vector<const Recipe*> RecipeBook::findAvailableRecipes(
    const std::vector<std::string>& availableProducts) const {
    std::vector<const Recipe*> result;
    for (const auto& recipe : recipes) {
        if (recipe->canCook(availableProducts)) {
            result.push_back(recipe.get());
        }
    }
    return result;
}

std::vector<const Recipe*> RecipeBook::filterByCategory(const std::string& category) const {
    std::vector<const Recipe*> result;
    for (const auto& recipe : recipes) {
        if (recipe->getCategory() == category) {
            result.push_back(recipe.get());
        }
    }
    return result;
}

std::vector<std::string> RecipeBook::getProducts() const {
    std::vector<std::string> products;
    for (const auto& recipe : recipes) {
        for (const auto& ingredient : recipe->getIngredients()) {
            if (std::find(products.begin(), products.end(), ingredient) == products.end()) {
                products.push_back(ingredient);
            }
        }
    }
    return products;
}
