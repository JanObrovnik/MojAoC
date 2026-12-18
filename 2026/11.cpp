/*
	t = 45:44 min
	neverjetno lahko
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>


enum class MojOperator {
	PLUS,
	MINUS,
	VECJE,
	MANJSE
};


bool operacijaPogojan(const long long& reg, const long long& vred3, const MojOperator& op2) {
	if (op2 == MojOperator::MANJSE) return reg < vred3;
	if (op2 == MojOperator::VECJE) return reg > vred3;
}
long long operacijaAlgebra(const long long& vred1, const long long& vred2, const MojOperator& op1) {
	if (op1 == MojOperator::PLUS) return vred1 + vred2;
	if (op1 == MojOperator::MINUS) return vred1 - vred2;
}

long long preberiPodatke(const std::string& pot, long long reg) {

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return reg;
	}


	std::string vrstica;

	while (podatki.peek() != EOF) {

		std::getline(podatki, vrstica);

		bool registerZacetek = (vrstica[6] == 'a');
		bool vsebujeIf = (vrstica.find('i') != size_t(-1));


		long long vred1, vred2, vred3;
		MojOperator op1, op2;

		char c;

		std::stringstream ss(vrstica);

		if (registerZacetek) {
			op1 = MojOperator::PLUS;
			vred1 = reg;
			ss.ignore(12);
			ss >> vred2;
		}
		else {
			op1 = MojOperator::MINUS;
			vred2 = reg;
			ss.ignore(6);
			ss >> vred1;
			ss.ignore(6);
		}

		if (vsebujeIf) {
			ss.ignore(8);
			ss >> c;
			if (c == '<') op2 = MojOperator::MANJSE;
			else op2 = MojOperator::VECJE;
			ss >> vred3;
		}


		if (vsebujeIf && !operacijaPogojan(reg, vred3, op2))
			continue;

		reg = operacijaAlgebra(vred1, vred2, op1);
	}


	podatki.close();

	return reg;
}


int main() {

	long long resitev1 = preberiPodatke("2026/11.txt", 2026);
	std::cout << "Pi je na lokaciji " << resitev1 << ".\n";


	return 0;
}
