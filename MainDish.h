#pragma once

#include "Recipe.h"

class MainDish : public Recipe {
public:
    using Recipe::Recipe;
    std::string getCategory() const override;
};
