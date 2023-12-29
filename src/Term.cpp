#include "Term.h"

Term::Term(std::array<Literal, 16> literalsPar, std::vector<int> indicesPar) {
	literals = literalsPar;
	indices = indicesPar;
	negationCount = 0;

	for (int i = 0; i < 16; i++) {
		if (literals[i] == Literal::FALSE) {
			negationCount++;
		}
	}
}

int Term::getNegationCount() {
	return negationCount;
}

Literal Term::getLiteral(int i) {
	return literals[i];
}

std::vector<int> Term::getIndices() {
	return indices;
}

std::array<Literal, 16> Term::getLiterals() {
	return literals;
}

bool Term::contains(Term term) {
	std::vector<int> termIndices = term.indices;
	int i = 0;
	for (int index : termIndices) {
		if (i == indices.size()) {
			return false;
		}

		while (indices[i] < index) {
			i++;

			if (i == indices.size()) {
				return false;
			}
		}

		if (indices[i] > index) {
			return false;
		}

		i++;
	}

	return true;
}

std::string Term::toString() {
	std::string str = "";
	for (Literal l : literals) {
		switch (l) {
		case Literal::TRUE:
			str += "1";
			break;
		case Literal::FALSE:
			str += "0";
			break;
		case Literal::DONT_CARE:
			str += "*";
			break;
		}
	}
	std::reverse(str.begin(), str.end());

	return str;
}

Term Term::createMinterm(int minterm) {
	std::array<Literal, 16> newLiterals;
	std::vector<int> newIndices = { minterm };
	for (int i = 0; i < 16; i++) {
		bool index = (minterm & (U16(1) << i)) != 0;
		newLiterals[i] = index ? Literal::TRUE : Literal::FALSE;
	}

	Term newTerm(newLiterals, newIndices);
	return newTerm;
}

bool Term::combinable(Term term1, Term term2) {
	bool differenceFound = false;

	for (int i = 0; i < 16; i++) {
		Literal literal1 = term1.getLiteral(i);
		Literal literal2 = term2.getLiteral(i);

		if (literal1 == Literal::DONT_CARE) {
			if (literal2 != Literal::DONT_CARE) {
				return false;
			}
		}
		else {
			if (literal2 == Literal::DONT_CARE) {
				return false;
			}

			if (literal1 != literal2) {
				if (differenceFound) {
					return false;
				}
				else {
					differenceFound = true;
				}
			}
		}
	}

	if (!differenceFound) {
		return false;
	}

	return true;
}

Term Term::combine(Term term1, Term term2) {
	std::array<Literal, 16> newLiterals;

	for (int i = 0; i < 16; i++) {
		Literal literal1 = term1.getLiteral(i);
		Literal literal2 = term2.getLiteral(i);

		if (literal1 == Literal::DONT_CARE) {
			newLiterals[i] = Literal::DONT_CARE;
		}
		else {
			if (literal1 != literal2) {
				newLiterals[i] = Literal::DONT_CARE;
			}
			else {
				newLiterals[i] = literal1;
			}
		}
	}

	std::vector<int> newIndices;
	std::vector<int> indices1 = term1.getIndices();
	std::vector<int> indices2 = term2.getIndices();

	int i = 0, j = 0;
	while (i < indices1.size() || j < indices2.size()) {
		if (i == indices1.size()) {
			newIndices.push_back(indices2[j]);
			j++;
			continue;
		}

		if (j == indices2.size()) {
			newIndices.push_back(indices1[i]);
			i++;
			continue;
		}

		if (indices1[i] == indices2[j]) {
			newIndices.push_back(indices1[i]);
			i++;
			j++;
			continue;
		}

		if (indices1[i] < indices2[j]) {
			newIndices.push_back(indices1[i]);
			i++;
		}
		else {
			newIndices.push_back(indices2[j]);
			j++;
		}
	}

	Term newTerm(newLiterals, newIndices);
	return newTerm;
}