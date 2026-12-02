#pragma once

#include "Recipe.h"

#include <memory>
#include <vector>

class RecipeBook {
private:
    std::vector<std::unique_ptr<Recipe>> recipes;

public:
    void addRecipe(std::unique_ptr<Recipe> recipe);
    const std::vector<std::unique_ptr<Recipe>>& getRecipes() const;
    std::vector<const Recipe*> findAvailableRecipes(
        const std::vector<std::string>& availableProducts) const;
    std::vector<const Recipe*> filterByCategory(const std::string& category) const;
    std::vector<std::string> getProducts() const;
};
