#pragma once
#include <unordered_set>
#include <bitset>
#include <cmath>
#include <array>
#include <cstdint>
#include <iostream>

template<int A, int B>
struct getPower
{
	static const long value = A * getPower<A, B - 1>::value;
};

template<int A>
struct getPower<A, 0>
{
	static const long value = 1;
};

enum Literal {
	FALSE = 0,
	TRUE = 1,
	DONT_CARE = 2
};

template <int N>
class Function {
private:
	static const long power2 = getPower<2, N>::value;
	static const long power3 = getPower<3, N>::value;
	std::bitset<power3>* bits = new std::bitset<power3>();

public:
	Function(std::array<bool, power2> table) {
		bits->reset();

		for (long i = 0; i < power2; i++) {
			(*bits)[binaryToTernary(i)] = table[i];
		}
	}

	std::array<int, N>& toTernary(long n) {
		std::array<int, N> ternary;

		for (int i = 0; i < N; i++) {
			ternary[i] = n % 3;
			n /= 3;
		}

		return ternary;
	}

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

	long ternaryChange(long n, int index, int newDigit) {
		long power = 1;
		long newN = n;

		for (int i = 0; i < index; i++) {
			power *= 3;
			newN /= 3;
		}

		return n - (newN % 3) * power + newDigit * power;
	}

	void simplify() {
		bool resolutionPossible = true;

		while (resolutionPossible) {
			std::bitset<power3>* newBits = new std::bitset<power3>();

			resolutionPossible = false;
			std::array<bool, power2> indicesContained;
			indicesContained.fill(false);

			for (long i = 0; i < power3; i++) {
				if (!(*bits)[i]) {
					std::array<int, N> ternary = toTernary(i);
					for (int j = 0; j < N; j++) {
						if (ternary[j] == DONT_CARE) {
							if ((*bits)[ternaryChange(i, j, TRUE)] && (*bits)[ternaryChange(i, j, FALSE)]) {
								(*newBits)[i] = true;
								resolutionPossible = true;
							}
						}
					}
				}
			}

			for (long i = 0; i < power3; i++) {
				if ((*newBits)[i]) {
					(*bits)[i] = true;

					std::array<int, N> ternary = toTernary(i);
					for (int j = 0; j < N; j++) {
						if (ternary[j] == DONT_CARE) {
							(*bits)[ternaryChange(i, j, TRUE)] = false;
							(*bits)[ternaryChange(i, j, FALSE)] = false;
						}
					}
				}
			}

			delete newBits;

			std::cout << "Iteration complete\n";
		}

		std::cout << "Complete\n";

	}

};