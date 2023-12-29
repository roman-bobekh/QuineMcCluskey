#pragma once
#include <array>
#include <vector>
#include <cstdint>
#include <iostream>

#define U16 uint16_t

enum class Literal {
	TRUE,
	FALSE,
	DONT_CARE
};

class Term {
private:
	std::array<Literal, 16> literals;
	int negationCount;
	std::vector<int> indices;

public:
	Term(std::array<Literal, 16> literalsPar, std::vector<int> indicesPar);
	int getNegationCount();
	Literal getLiteral(int i);
	std::array<Literal, 16> getLiterals();
	std::vector<int> getIndices();
	bool contains(Term term);
	std::string toString();
	static Term createMinterm(int minterm);
	static bool combinable(Term term1, Term term2);
	static Term combine(Term term1, Term term2);
};