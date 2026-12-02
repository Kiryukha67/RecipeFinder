#include "Recipe.h"

#include <algorithm>
#include <sstream>

Recipe::Recipe(const std::string& name,
               const std::vector<std::string>& ingredients,
               const std::vector<std::string>& steps, int cookingTime)
    : name(name), ingredients(ingredients), steps(steps), cookingTime(cookingTime) {}

const std::string& Recipe::getName() const {
    return name;
}

const std::vector<std::string>& Recipe::getIngredients() const {
    return ingredients;
}

std::string Recipe::showRecipe() const {
    std::ostringstream output;
    output << name << "\nКатегорія: " << getCategory()
              << "\nЧас приготування: " << cookingTime << " хв\nІнгредієнти:\n";
    for (const auto& ingredient : ingredients) {
        output << "- " << ingredient << '\n';
    }
    output << "Кроки приготування:\n";
    for (std::size_t i = 0; i < steps.size(); ++i) {
        output << i + 1 << ". " << steps[i] << '\n';
    }
    return output.str();
}

bool Recipe::canCook(const std::vector<std::string>& availableProducts) const {
    return getMissingIngredients(availableProducts).empty();
}

std::vector<std::string> Recipe::getMissingIngredients(
    const std::vector<std::string>& availableProducts) const {
    std::vector<std::string> missingIngredients;
    for (const auto& ingredient : ingredients) {
        if (std::find(availableProducts.begin(), availableProducts.end(), ingredient)
            == availableProducts.end()) {
            missingIngredients.push_back(ingredient);
        }
    }
    return missingIngredients;
}
