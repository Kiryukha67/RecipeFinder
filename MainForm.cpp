#include "MainForm.h"
#include "SampleRecipes.h"

#include <algorithm>

using namespace System;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;

namespace {
    String^ toManagedString(const std::string& text) {
        auto bytes = gcnew array<Byte>(static_cast<int>(text.size()));
        for (int i = 0; i < bytes->Length; ++i) {
            bytes[i] = static_cast<Byte>(text[i]);
        }
        return Encoding::UTF8->GetString(bytes);
    }

    Button^ makeButton(String^ text, EventHandler^ handler) {
        Button^ button = gcnew Button();
        button->Text = text;
        button->AutoSize = true;
        button->Padding = System::Windows::Forms::Padding(8, 5, 8, 5);
        button->Margin = System::Windows::Forms::Padding(4);
        button->Click += handler;
        return button;
    }

    Label^ makeLabel(String^ text) {
        Label^ label = gcnew Label();
        label->Text = text;
        label->AutoSize = true;
        label->Margin = System::Windows::Forms::Padding(4, 8, 4, 8);
        return label;
    }
}

namespace RecipeFinder {
    MainForm::MainForm() : book(nullptr), visibleRecipes(nullptr), availableOnly(false) {
        initializeControls();
        book = new RecipeBook();
        visibleRecipes = new std::vector<const Recipe*>();
        addDefaultRecipes(*book);
        for (const auto& product : book->getProducts()) {
            productsList->Items->Add(toManagedString(product));
        }
        refreshRecipes();
    }

    MainForm::~MainForm() {
        this->!MainForm();
    }

    MainForm::!MainForm() {
        delete visibleRecipes;
        visibleRecipes = nullptr;
        delete book;
        book = nullptr;
    }

    void MainForm::initializeControls() {
        Text = L"RecipeFinder — Підбір рецептів";
        ClientSize = System::Drawing::Size(1100, 650);
        MinimumSize = System::Drawing::Size(1000, 600);
        StartPosition = FormStartPosition::CenterScreen;
        Font = gcnew System::Drawing::Font(L"Segoe UI", 10.0f);
        AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;

        auto layout = gcnew TableLayoutPanel();
        layout->Dock = DockStyle::Fill;
        layout->Padding = System::Windows::Forms::Padding(12);
        layout->ColumnCount = 3;
        layout->RowCount = 4;
        layout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 24.0f));
        layout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 30.0f));
        layout->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 46.0f));
        layout->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));
        layout->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
        layout->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));
        layout->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));
        Controls->Add(layout);

        layout->Controls->Add(makeLabel(L"Наявні продукти"), 0, 0);
        layout->Controls->Add(makeLabel(L"Рецепти"), 1, 0);
        layout->Controls->Add(makeLabel(L"Інгредієнти та приготування"), 2, 0);

        productsList = gcnew CheckedListBox();
        productsList->Dock = DockStyle::Fill;
        productsList->CheckOnClick = true;
        productsList->IntegralHeight = false;
        productsList->ItemCheck += gcnew ItemCheckEventHandler(this, &MainForm::changeProducts);
        layout->Controls->Add(productsList, 0, 1);

        auto recipePanel = gcnew TableLayoutPanel();
        recipePanel->Dock = DockStyle::Fill;
        recipePanel->ColumnCount = 1;
        recipePanel->RowCount = 2;
        recipePanel->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 100.0f));
        recipePanel->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));
        recipePanel->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
        categoryBox = gcnew ComboBox();
        categoryBox->Dock = DockStyle::Fill;
        categoryBox->DropDownStyle = ComboBoxStyle::DropDownList;
        categoryBox->Items->Add(L"Усі категорії");
        categoryBox->Items->Add(L"Супи");
        categoryBox->Items->Add(L"Основні страви");
        categoryBox->Items->Add(L"Десерти");
        categoryBox->SelectedIndex = 0;
        categoryBox->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::changeCategory);
        recipePanel->Controls->Add(categoryBox, 0, 0);
        recipesList = gcnew ListBox();
        recipesList->Dock = DockStyle::Fill;
        recipesList->IntegralHeight = false;
        recipesList->HorizontalScrollbar = true;
        recipesList->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::showDetails);
        recipePanel->Controls->Add(recipesList, 0, 1);
        layout->Controls->Add(recipePanel, 1, 1);

        detailsBox = gcnew TextBox();
        detailsBox->Dock = DockStyle::Fill;
        detailsBox->Multiline = true;
        detailsBox->ReadOnly = true;
        detailsBox->ScrollBars = ScrollBars::Vertical;
        detailsBox->BackColor = SystemColors::Window;
        layout->Controls->Add(detailsBox, 2, 1);

        auto buttons = gcnew FlowLayoutPanel();
        buttons->Dock = DockStyle::Fill;
        buttons->AutoSize = true;
        buttons->WrapContents = true;
        buttons->Controls->Add(makeButton(L"Усі рецепти", gcnew EventHandler(this, &MainForm::showAll)));
        buttons->Controls->Add(makeButton(L"Підібрати страви", gcnew EventHandler(this, &MainForm::findRecipes)));
        buttons->Controls->Add(makeButton(L"Чого бракує?", gcnew EventHandler(this, &MainForm::showMissing)));
        buttons->Controls->Add(makeButton(L"Показати рецепт", gcnew EventHandler(this, &MainForm::showDetails)));
        buttons->Controls->Add(makeButton(L"Вийти", gcnew EventHandler(this, &MainForm::exitApplication)));
        layout->Controls->Add(buttons, 0, 2);
        layout->SetColumnSpan(buttons, 3);

        statusLabel = makeLabel(L"Позначте продукти, включно з водою та сіллю, і натисніть «Підібрати страви».");
        layout->Controls->Add(statusLabel, 0, 3);
        layout->SetColumnSpan(statusLabel, 3);
    }

    std::vector<std::string> MainForm::getSelectedProducts() {
        const auto products = book->getProducts();
        std::vector<std::string> selected;
        for (int i = 0; i < productsList->Items->Count; ++i) {
            if (productsList->GetItemChecked(i)) {
                selected.push_back(products[i]);
            }
        }
        return selected;
    }

    void MainForm::refreshRecipes() {
        recipesList->Items->Clear();
        visibleRecipes->clear();
        detailsBox->Clear();
        const std::vector<std::string> categories = {"Супи", "Основні страви", "Десерти"};
        std::vector<const Recipe*> candidates;
        const int categoryIndex = categoryBox->SelectedIndex;
        if (categoryIndex > 0 && categoryIndex <= static_cast<int>(categories.size())) {
            candidates = book->filterByCategory(categories[categoryIndex - 1]);
        } else {
            for (const auto& recipe : book->getRecipes()) {
                candidates.push_back(recipe.get());
            }
        }
        const auto available = book->findAvailableRecipes(getSelectedProducts());
        for (const Recipe* recipe : candidates) {
            if (!availableOnly || std::find(available.begin(), available.end(), recipe) != available.end()) {
                visibleRecipes->push_back(recipe);
                recipesList->Items->Add(toManagedString(recipe->getName()));
            }
        }
        if (visibleRecipes->empty()) {
            detailsBox->Text = L"Рецептів не знайдено. Змініть продукти або категорію.";
        } else {
            recipesList->SelectedIndex = 0;
        }
        statusLabel->Text = availableOnly
            ? L"Показано страви з наявних продуктів у вибраній категорії."
            : L"Показано всі рецепти вибраної категорії. Продукти позначайте галочками.";
    }

    const Recipe* MainForm::getSelectedRecipe() {
        const int index = recipesList->SelectedIndex;
        if (index < 0 || index >= static_cast<int>(visibleRecipes->size())) {
            return nullptr;
        }
        return (*visibleRecipes)[index];
    }

    void MainForm::showAll(Object^, EventArgs^) {
        availableOnly = false;
        categoryBox->SelectedIndex = 0;
        refreshRecipes();
    }

    void MainForm::findRecipes(Object^, EventArgs^) {
        availableOnly = true;
        refreshRecipes();
    }

    void MainForm::showMissing(Object^, EventArgs^) {
        const Recipe* recipe = getSelectedRecipe();
        if (!recipe) {
            MessageBox::Show(this, L"Спочатку виберіть рецепт зі списку.", L"Вибір рецепта");
            return;
        }
        const auto missing = recipe->getMissingIngredients(getSelectedProducts());
        if (missing.empty()) {
            detailsBox->Text = toManagedString(recipe->getName()) + L"\r\n\r\nУсі необхідні продукти є. Можна готувати!";
        } else {
            std::string text = recipe->getName() + "\n\nВідсутні продукти:\n";
            for (const auto& ingredient : missing) {
                text += "- " + ingredient + "\n";
            }
            detailsBox->Text = toManagedString(text)->Replace(L"\n", L"\r\n");
        }
    }

    void MainForm::showDetails(Object^ sender, EventArgs^) {
        const Recipe* recipe = getSelectedRecipe();
        if (recipe) {
            detailsBox->Text = toManagedString(recipe->showRecipe())->Replace(L"\n", L"\r\n");
        } else if (dynamic_cast<Button^>(sender) != nullptr) {
            MessageBox::Show(this, L"Спочатку виберіть рецепт зі списку.", L"Вибір рецепта");
        }
    }

    void MainForm::changeCategory(Object^, EventArgs^) {
        refreshRecipes();
    }

    void MainForm::changeProducts(Object^, ItemCheckEventArgs^) {
        availableOnly = false;
        refreshRecipes();
        statusLabel->Text = L"Продукти змінено. Натисніть «Підібрати страви» для нового пошуку.";
    }

    void MainForm::exitApplication(Object^, EventArgs^) {
        Close();
    }
}
