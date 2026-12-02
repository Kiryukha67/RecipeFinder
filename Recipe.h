#pragma once

#include <string>
#include <vector>

class Recipe {
private:
    std::string name;
    std::vector<std::string> ingredients;
    std::vector<std::string> steps;
    int cookingTime;

public:
    Recipe(const std::string& name,
           const std::vector<std::string>& ingredients,
           const std::vector<std::string>& steps, int cookingTime);
    virtual ~Recipe() = default;

    const std::string& getName() const;
    const std::vector<std::string>& getIngredients() const;
    std::string showRecipe() const;
    bool canCook(const std::vector<std::string>& availableProducts) const;
    std::vector<std::string> getMissingIngredients(
        const std::vector<std::string>& availableProducts) const;
    virtual std::string getCategory() const = 0;
};
