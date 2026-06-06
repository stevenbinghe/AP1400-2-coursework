#ifndef SUB_INGREDIENTS_H
#define SUB_INGREDIENTS_H
#include"ingredient.h"


#define DEFCLASS(classname, price_unit)		\
	class classname:public Ingredient		\
	{										\
		public:								\
			classname(size_t units)\
:Ingredient(price_unit, units)\
{\
	this->name = #classname;\
}\
\
virtual std::string get_name() override { return this->name; }\
virtual classname* clone()\
{\
	classname* c = new classname(this->units);\
	return c;\
}\
};

DEFCLASS(Cinnamon, 5);
DEFCLASS(Chocolate, 5);
DEFCLASS(Sugar, 1);
DEFCLASS(Cookie, 10);
DEFCLASS(Espresso, 15);
DEFCLASS(Milk, 10);
DEFCLASS(MilkFoam, 5);
DEFCLASS(Water, 1);



#endif // SUB_INGREDIENTS_H