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
	
	std::array<bool, power2>* valueTable;
	std::array<bool, power2>* dontCareTable;

public:
	Function() {
		valueTable = new std::array<bool, power2>();
		dontCareTable = new std::array<bool, power2>();
		setToConstant(false);
	}

	void setToConstant(bool constant) {
		valueTable->fill(constant);
		dontCareTable->fill(false);
	}

	// don't care represented as true in value table and true in don't care table
	void setToDontCare() {
		valueTable->fill(true);
		dontCareTable->fill(true);
	}

	void setIndexValue(int index, bool value) {
		(*valueTable)[index] = value;
		(*dontCareTable)[index] = false;
	}

	void setIndexDontCare(int index) {
		(*valueTable)[index] = true;
		(*dontCareTable)[index] = true;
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

	bool evaluate(std::array<bool, N> inputs) {
		int sum = 0;
		int value = 1;
		for (int i = 17; i >= 0; i--) {
			if (inputs[i]) sum += value;
			value *= 2;
		}

		return (*valueTable)[sum];
	}

	// minimizes a function using the Quine-McCluskey algorithm
	std::unordered_set<long> minimize() {
		std::bitset<power3>* bits = new std::bitset<power3>();
		bits->reset();

		for (long i = 0; i < power2; i++) {
			(*bits)[binaryToTernary(i)] = (*valueTable)[i];
		}

		int termsCount = 0;
		for (int i = 0; i < power2; i++) {
			if ((*valueTable)[i] && !((*dontCareTable)[i])) {
				termsCount++;
			}
		}

		std::cout << "Terms before minimization: " << termsCount << "\n";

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

		std::unordered_set<long> necessaryTerms;
		std::unordered_set<int> mintermsRemaining;
		std::array<bool, power2> bitsRemaining; // minterms remaining but as an array
		for (int i = 0; i < power2; i++) {
			if ((*valueTable)[i] && !((*dontCareTable)[i])) {
				mintermsRemaining.insert(i);
				bitsRemaining[i] = true;
			}
			else {
				bitsRemaining[i] = false;
			}
		}
		std::cout << "Finding core indicators\n";
		for (int i = 0; i < power2; i++) {
			if (bitsRemaining[i]) {
				long termIndex = -1;
				for (long j = 0; j < (*terms).size(); j++) {
					if (contains(j, i)) {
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
						if (contains((*terms)[termIndex], j)) {
							mintermsRemaining.erase(j);
							bitsRemaining[j] = false;
						}
					}
				}
			}
		}
		std::cout << "Choosing prime indicators\n";
		while (mintermsRemaining.size() > 0) {
			int minterm = *(mintermsRemaining.begin());
			for (long i = 0; i < (*terms).size(); i++) {
				if (contains((*terms)[i], minterm)) {
					necessaryTerms.insert((*terms)[i]);

					for (int j = 0; j < power2; j++) {
						if (contains((*terms)[i], j)) {
							mintermsRemaining.erase(j);
						}
					}

					break;
				}
			}
		}

		std::cout << "Complete\n";
		std::cout << "Terms after minimization: " << necessaryTerms.size() << "\n";

		return necessaryTerms;
	}

	void printMinimized(std::unordered_set<long> indices) {
		std::cout << indices.size() << "\n";
		for (long term : indices) {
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
};