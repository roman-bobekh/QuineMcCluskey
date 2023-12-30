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
class Function {
private:
	static const long power2 = power(2, N);
	static const long power3 = power(3, N);
	std::bitset<power3>* bits = new std::bitset<power3>();
	std::array<bool, power2>* table;

public:
	// creates a new boolean function based on the DNF, given in form of a truth table (the binary representation of the inputs as index)
	Function(std::array<bool, power2> table) {
		bits->reset();
		this->table = &table;

		for (long i = 0; i < power2; i++) {
			(*bits)[binaryToTernary(i)] = table[i];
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

	// converts a binary number into a ternary number with the same digits (digit 2 is impossible)
	long binaryToTernary(long n) {
		long power = 1;
		long ternary = 0;

		for (int i = 0; i < N; i++) {
			ternary += (n % 2) * power;

			n /= 2;
			power *= 3;
		}

		return ternary;
	}

	// changes digit index to newDigit in the ternary representation of n
	long ternaryChange(long n, int index, int newDigit) {
		long power = 1;
		long newN = n;

		for (int i = 0; i < index; i++) {
			power *= 3;
			newN /= 3;
		}

		return n - (newN % 3) * power + newDigit * power;
	}

	// simplifies a function using the Quine-McCluskey algorithm
	void simplify() {
		bool resolutionPossible = true;

		for (int it = 0; resolutionPossible; it++) {
			std::bitset<power3>* newBits = new std::bitset<power3>();
			resolutionPossible = false;

			// for every possibly created term, check if any two terms that could create this term are contained in the function
			for (long i = 0; i < power3; i++) {
				if (!(*bits)[i]) {
					// count amount of don't cares
					int count = 0;
					long m = i;
					for (int j = 0; j < N; j++) {
						int ternaryDigit = m % 3;
						m /= 3;

						if (ternaryDigit == DONT_CARE) {
							count++;
						}
					}

					// only consider functions to be created if "don't care count" == "iteration + 1", since every iteration only one variable can be removed
					if (count == it + 1) {
						long n = i;
						for (int j = 0; j < N; j++) {
							int ternaryDigit = n % 3;
							n /= 3;

							if (ternaryDigit == DONT_CARE) {
								if ((*bits)[ternaryChange(i, j, TRUE)] && (*bits)[ternaryChange(i, j, FALSE)]) {
									(*newBits)[i] = true;
									resolutionPossible = true;
								}
							}
						}
					}
					
				}
			}

			for (long i = 0; i < power3; i++) {
				if ((*newBits)[i]) {
					(*bits)[i] = true; // include newly created terms

					// delete old terms that created the newly created terms, since they're not prime indicators
					long n = i;
					for (int j = 0; j < N; j++) {
						int ternaryDigit = n % 3;
						n /= 3;

						if (ternaryDigit == DONT_CARE) {
							(*bits)[ternaryChange(i, j, TRUE)] = false;
							(*bits)[ternaryChange(i, j, FALSE)] = false;
						}
					}
				}
			}

			delete newBits;
			std::cout << "Iteration complete\n";
		}

		std::vector<long>* terms = new std::vector<long>();
		for (long i = 0; i < power3; i++) {
			if ((*bits)[i]) {
				(*terms).push_back(i);
			}
		}

		std::vector<std::bitset<power2>*> indicatorTable;
		for (long term : (*terms)) {
			std::bitset<power2>* indices = new std::bitset<power2>();
			for (int i = 0; i < power2; i++) {
				long m = term;
				int n = i;
				bool isContained = true;
				for (int j = 0; j < N; j++) {
					if (m % 3 == TRUE && n % 2 == FALSE || m % 3 == FALSE && n % 2 == TRUE) {
						isContained = false;
					}

					m /= 3;
					n /= 2;
				}

				if (isContained) {
					(*indices)[i] = true;
				}
			}

			indicatorTable.push_back(indices);
		}

		std::unordered_set<long> necessaryTerms;
		std::unordered_set<int> mintermsRemaining;
		for (int i = 0; i < power2; i++) {
			if ((*table)[i]) {
				mintermsRemaining.insert(i);
			}
		}

		for (int i = 0; i < power2; i++) {
			if ((*table)[i]) {
				long termIndex = -1;
				for (long j = 0; j < (*terms).size(); j++) {
					if ((*indicatorTable[j])[i]) {
						if (termIndex == -1) {
							termIndex = j;
						}
						else {
							termIndex = -1;
							break;
						}
					}
				}

				if (termIndex != -1) {
					necessaryTerms.insert((*terms)[termIndex]);

					for (int j = 0; j < power2; j++) {
						if ((*indicatorTable[termIndex])[j]) {
							mintermsRemaining.erase(j);
						}
					}
				}
			}
		}

		while (mintermsRemaining.size() > 0) {
			int minterm = *(mintermsRemaining.begin());
			for (long i = 0; i < (*terms).size(); i++) {
				if ((*indicatorTable[i])[minterm]) {
					necessaryTerms.insert((*terms)[i]);

					for (int j = 0; j < power2; j++) {
						if ((*indicatorTable[i])[j]) {
							mintermsRemaining.erase(j);
						}
					}

					break;
				}
			}
		}

		std::cout << "Complete\n";

		std::cout << necessaryTerms.size() << "\n";
		for (long term : necessaryTerms) {
			std::cout << termToString(term) << "\n";
		}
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

	void print() {
		for (long i = 0; i < power3; i++) {
			if ((*bits)[i]) {
				std::cout << termToString(i) << "\n";
			}
		}
	}
};