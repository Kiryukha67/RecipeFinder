#pragma once

#include "Recipe.h"

class Soup : public Recipe {
public:
    using Recipe::Recipe;
    std::string getCategory() const override;
};
