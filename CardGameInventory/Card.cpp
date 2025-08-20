#include "Card.h"

#include <iostream>

Card::Card()
	: id(0), name(nullptr), type(nullptr), cost(0), rarity(0)
{
}

Card::Card(int _id, const char* _name, const char* _type, int _cost, int _rarity)
	: id(_id), cost(_cost), rarity(_rarity)
{
	size_t length = strlen(_name) + 1;
	name = new char[length];
	strcpy_s(name, length, _name);

	length = strlen(_type) + 1;
	type = new char[length];
	strcpy_s(type, length, _type);
}

Card::~Card()
{
	if (nullptr != name)
	{
		delete[] name;
		name = nullptr;
	}

	if (nullptr != type)
	{
		delete[] type;
		type = nullptr;
	}
}
