#pragma once

class Card
{
public:

public:
	Card();
	Card(int _id, const char* _name, const char* _type, int _cost, int _rarity);
	~Card();

	// get ÇÔ¼ö
	inline int GetId() const { return id; }
	inline char* GetName() const { return name; }
	inline char* GetType() const { return type; }
	inline int GetCost() const { return cost; }
	inline int GetRarity() const { return rarity; }

private:
	int id = 0;
	char* name = nullptr;
	char* type = nullptr;
	int cost = 0;
	int rarity = 0;
};