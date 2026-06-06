#ifndef CAPPUCCINO
#define CAPPUCCINO

#include"espresso_based.h"
#include<utility>

class Cappuccino :public EspressoBased
{
public:
	Cappuccino();
	Cappuccino(const Cappuccino& cap);
	~Cappuccino();
	void operator=(const Cappuccino& cap);

	virtual std::string get_name() override;
	virtual double price();

	void add_side_item(Ingredient* side);
	std::vector<Ingredient*>& get_side_items();

private:
	std::vector<Ingredient*> side_items;
};

#endif // CAPPUCCINO