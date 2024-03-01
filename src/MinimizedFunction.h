#pragma once
#include <bitset>
#include <array>
#include <vector>
#include <unordered_set>
#include <cstdint>
#include <iostream>
#include <string>

constexpr int power(int base, unsigned int exp) {
	return (exp == 0) ? 1 : base * power(base, exp - 1);
}

enum Literal {
	FALSE = 0,
	TRUE = 1,
	DONT_CARE = 2
};

template <int N>
class MinimizedFunction {
private:
	std::unordered_set<long> terms;

public:
	MinimizedFunction(std::unordered_set<long> terms) {
		this->terms = terms;
	}

	bool evaluate(std::array<bool, N> inputs) {
		int minterm = 0;
		int value = 1;
		for (int i = 0; i < 18; i++) {
			if (inputs[i]) minterm += value;
			value *= 2;
		}

		for (long term : terms) {
			if (contains(term, minterm)) {
				return true;
			}
		}

		return false;
	}

	bool contains(long term, int minterm) {
		for (int j = 0; j < N; j++) {
			if (term % 3 == TRUE && minterm % 2 == FALSE || term % 3 == FALSE && minterm % 2 == TRUE) {
				return false;
			}

			term /= 3;
			minterm /= 2;
		}

		return true;
	}

	void print() {
		std::cout << terms.size() << "\n";
		for (long term : terms) {
			std::cout << termToString(term) << "\n";
		}
	}

	// converts an integer into a list of ternary digits
	std::array<int, N>& toTernaryList(long n) {
		std::array<int, N> ternary;

		for (int i = 0; i < N; i++) {
			ternary[i] = n % 3;
			n /= 3;
		}

		return ternary;
	}

	std::string termToString(long n) {
		std::string s = "";

		std::array<int, N> ternary = toTernaryList(n);
		for (int i = 0; i < N; i++) {
			switch (ternary[i]) {
			case FALSE:
				s += "-x" + std::to_string(i) + " ";
				break;
			case TRUE:
				s += " x" + std::to_string(i) + " ";
				break;
			case DONT_CARE:
				s += "-- ";
				break;
			}
		}

		return s;
	}

	std::string toCode() {
		std::vector<std::string> termsCode;
		std::string code = "";

		for (long term : terms) {
			termsCode.push_back(termToCode(term));
		}

		for (int i = 0; i < termsCode.size(); i++) {
			code += termsCode[i];
			if (i != termsCode.size() - 1) code += "||";
		}

		return code;
	}

	std::string termToCode(long n) {
		std::vector<std::string> literals;
		std::array<int, N> ternary = toTernaryList(n);

		for (int i = 0; i < N; i++) {
			switch (ternary[i]) {
			case FALSE:
				literals.push_back("!a[" + std::to_string(i) + "]");
				break;
			case TRUE:
				literals.push_back("a[" + std::to_string(i) + "]");
				break;
			case DONT_CARE:
				break;
			}
		}

		if (literals.size() == 0) return "true";

		std::string termCode = "";
		for (int i = 0; i < literals.size(); i++) {
			termCode += literals[i];
			if (i != literals.size() - 1) termCode += "&&";
		}

		return termCode;
	}
};