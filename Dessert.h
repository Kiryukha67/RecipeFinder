#pragma once

#include "Recipe.h"

class Dessert : public Recipe {
public:
    using Recipe::Recipe;
    std::string getCategory() const override;
};
