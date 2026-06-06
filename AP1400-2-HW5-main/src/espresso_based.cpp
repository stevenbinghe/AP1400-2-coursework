#include "espresso_based.h"

EspressoBased::EspressoBased()
{
}
EspressoBased::EspressoBased(const EspressoBased& esp)
{
	this->name = esp.name;
    this->ingredients.reserve(esp.ingredients.size());
    for (auto& i : esp.ingredients)
    {
        this->get_ingredients().emplace_back(i->clone());
    }
}
EspressoBased::~EspressoBased()
{
    for (const auto& i : ingredients)
        delete i;
    ingredients.clear();
}
void EspressoBased::operator=(const EspressoBased& esp)
{
    if (this != &esp)
    {
        for (auto& item : ingredients)
            delete item;
        this->ingredients.clear();
        this->name = esp.name;
        this->ingredients.reserve(esp.ingredients.size());
        for (auto& i : esp.ingredients)
        {
            this->get_ingredients().emplace_back(i->clone());
        }
    }
}

std::vector<Ingredient*>& EspressoBased::get_ingredients()
{
    return ingredients;
}

static void printProgress(float percent, const std::string& task) 
{
    int barWidth = 40;
    std::cout << "\r[";
    int pos = barWidth * percent;
    for (int i = 0; i < barWidth; ++i) {
        if (i < pos) std::cout << "=";
        else if (i == pos) std::cout << ">";
        else std::cout << " ";
    }
    std::cout << "] " << int(percent * 100) << "%  " << task << std::flush;
}

void EspressoBased::brew() const
{
    std::cout << "\033[2J\033[1;1H";
    std::cout << "Brewing " << name << ":\n\n";

    struct Step { std::string name; int duration; };
    std::vector<Step> steps = {
        {"Heating water", 2},
        {"Extracting espresso", 3},
        {"Steaming milk", 2}
    };

    for (const auto& step : steps) {
        for (int i = 0; i <= 20; ++i) {
            float progress = i / 20.0f;
            printProgress(progress, step.name);
            std::this_thread::sleep_for(std::chrono::milliseconds(step.duration * 1000 / 20));
        }
        std::cout << "\n";
    }
    std::cout << "\n✅ Done!\n";
}