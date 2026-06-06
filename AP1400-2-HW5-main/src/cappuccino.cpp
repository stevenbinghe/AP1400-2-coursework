#include "cappuccino.h"

Cappuccino::Cappuccino()
{ 
	name = "Cappuccino";
	ingredients.emplace_back(new Espresso(2));
	ingredients.emplace_back(new Milk(2));
	ingredients.emplace_back(new MilkFoam(1));
}
Cappuccino::Cappuccino(const Cappuccino& cap)
	:EspressoBased(cap){ 
	
	this->side_items.reserve(cap.side_items.size());
	for (auto& i : cap.side_items)
	{
		this->side_items.emplace_back(i->clone());
	}
}
Cappuccino::~Cappuccino() {
	for (auto& i : side_items)
	{
		delete i;
	}
	side_items.clear();
}

void Cappuccino::operator=(const Cappuccino& cap)
{ 
	Cappuccino newcapin(cap);
	std::swap(this->side_items, newcapin.side_items);
	std::swap(this->name, newcapin.name);
	std::swap(this->ingredients, newcapin.ingredients);
}

std::string Cappuccino::get_name() 
{
	return name;
}

double Cappuccino::price()
{
	double price = 0;
	for (auto& i : ingredients)
	{
		price += i->price();
	}
	for (auto& i : side_items)
	{
		price += i->price();
	}
	return price;
}

void Cappuccino::add_side_item(Ingredient* side)
{
	side_items.emplace_back(side);
}

std::vector<Ingredient*>& Cappuccino::get_side_items()
{
	return side_items;
}