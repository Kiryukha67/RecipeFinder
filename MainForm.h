#pragma once

#include "RecipeBook.h"

namespace RecipeFinder {
    public ref class MainForm : public System::Windows::Forms::Form {
    public:
        MainForm();
        ~MainForm();

    protected:
        !MainForm();

    private:
        RecipeBook* book;
        std::vector<const Recipe*>* visibleRecipes;
        System::Windows::Forms::CheckedListBox^ productsList;
        System::Windows::Forms::ListBox^ recipesList;
        System::Windows::Forms::ComboBox^ categoryBox;
        System::Windows::Forms::TextBox^ detailsBox;
        System::Windows::Forms::Label^ statusLabel;
        bool availableOnly;

        void initializeControls();
        std::vector<std::string> getSelectedProducts();
        void refreshRecipes();
        const Recipe* getSelectedRecipe();
        void showAll(System::Object^ sender, System::EventArgs^ args);
        void findRecipes(System::Object^ sender, System::EventArgs^ args);
        void showMissing(System::Object^ sender, System::EventArgs^ args);
        void showDetails(System::Object^ sender, System::EventArgs^ args);
        void changeCategory(System::Object^ sender, System::EventArgs^ args);
        void changeProducts(System::Object^ sender, System::Windows::Forms::ItemCheckEventArgs^ args);
        void exitApplication(System::Object^ sender, System::EventArgs^ args);
    };
}
