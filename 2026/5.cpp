/*
	t = 1:19:18 ur
	zelo lahko
	t = 56:19 min
	lahko
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <set>
#include <unordered_set>
#include <numeric>


enum Ukaz {
	DODAJ,
	MNOZI,
	DELI,
	ZAMENJAJ,
	OCT,
	BKSP,
	size
};

class Gumb {
public:
	Ukaz ukaz;
	int vred1, vred2;
	int id;

	Gumb() : ukaz(size), vred1(0), vred2(0), id(0) {}
	Gumb(int id) : ukaz(size), vred1(0), vred2(0), id(id) {}

	bool pritisni(int& reg) const {

		const int regKopija = reg;

		if (ukaz == DODAJ) {
			reg *= 10;
			reg += vred1;
		}
		else if (ukaz == MNOZI) {
			reg *= vred1;
		}
		else if (ukaz == DELI) {
			reg /= vred1;
		}
		else if (ukaz == ZAMENJAJ) {
			std::string regStr = std::to_string(reg);
			for (char& c : regStr)
				if (c - '0' == vred1)
					c = vred2 + '0';
			reg = std::stoll(regStr);
		}
		else if (ukaz == OCT) {
			std::stringstream ss;
			ss << std::oct << reg;
			std::string regStr;
			ss >> regStr;
			reg = std::stoll(regStr);
		}
		else if (ukaz == BKSP) {
			reg /= 10;
		}

		if (reg > 9999) {
			reg = regKopija;
			return true;
		}

		return false;
	}
};
std::ostream& operator<<(std::ostream& os, const Gumb& gu) {
	os << gu.ukaz << ": " << gu.vred1;
	if (gu.ukaz == ZAMENJAJ) os << '-' << gu.vred2;
	os << " (" << gu.id << ')';
	return os;
}
bool operator<(const Gumb& gu1, const Gumb& gu2) {
	return gu1.id < gu2.id;
}
bool operator==(const Gumb& gu1, const Gumb& gu2) {
	return gu1.id == gu2.id;
}
bool operator>(const Gumb& gu1, const Gumb& gu2) {
	return gu1.id > gu2.id;
}


Gumb prepoznajGumb(std::string str) {

	static int id = 0;

	Gumb resitev(id++);

	if (str.size() == 1) {
		resitev.ukaz = DODAJ;
		resitev.vred1 = str.front() - '0';
	}
	else if (str[0] == '*') {
		resitev.ukaz = MNOZI;
		resitev.vred1 = str.back() - '0';
	}
	else if (str[0] == '/') {
		resitev.ukaz = DELI;
		resitev.vred1 = str.back() - '0';
	}
	else if (str[0] >= '0' && str[0] <= '9') {
		resitev.ukaz = ZAMENJAJ;
		resitev.vred1 = str.front() - '0';
		resitev.vred2 = str.back() - '0';
	}
	else if (str[0] >= 'o') {
		resitev.ukaz = OCT;
	}
	else if (str[0] >= 'b') {
		resitev.ukaz = BKSP;
	}

	return resitev;
}
std::vector<Gumb> prepoznajVseGumbe(std::string str) {

	std::vector<Gumb> resitev;

	while (!str.empty()) {

		size_t zac = str.find_first_of('[');
		size_t kon = str.find_first_of(']');

		resitev.push_back(prepoznajGumb(str.substr(zac + 1, kon - zac - 1)));

		str.erase(str.begin(), str.begin() + kon + 1);
	}

	return resitev;
}

std::vector<Gumb> preberiPodatke(const std::string& pot) {

	std::vector<Gumb> resitev;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::string vse;
	std::getline(podatki, vse);

	resitev = prepoznajVseGumbe(vse);

	podatki.close();

	return resitev;
}


int izracunajKombinacijo(const std::vector<Gumb>& seznamGumbov, const std::vector<int>& idUkazov) {

	int resitev = 0;

	for (const int& ukaz : idUkazov)
		seznamGumbov[ukaz].pritisni(resitev);

	return resitev;
}
void inkrementiraj(std::vector<int>& seznam, const int& stGumbov) {
	
	for (int i = 0; i < seznam.size(); i++) {
		seznam[i]++;
		if (seznam[i] == stGumbov) {
			seznam[i] = 0;
			continue;
		}
		return;
	}
}

long long preveriVseKombinacije(const std::vector<Gumb>& seznamGumbov, const int& stUkazov = 3) {

	std::set<int> setResitev;

	int stGumbov = (int)seznamGumbov.size();

	std::vector<int> idUkazov(stUkazov, 0);
	const std::vector<int> konec(stUkazov, stGumbov - 1);

	while (idUkazov != konec) {
		setResitev.insert(izracunajKombinacijo(seznamGumbov, idUkazov));
		inkrementiraj(idUkazov, stGumbov);
	}
	setResitev.insert(izracunajKombinacijo(seznamGumbov, idUkazov));

	long long resitev = std::accumulate(setResitev.begin(), setResitev.end(), 0ll);

	return resitev;
}


long long najdiVseVrednosti(const std::vector<Gumb>& seznamGumbov) {

	std::unordered_set<int> setResitev;
	std::queue<int> prihodnjeVrednosti;

	setResitev.insert(0);
	prihodnjeVrednosti.push(0);

	while (!prihodnjeVrednosti.empty()) {
		for (const Gumb& gumb : seznamGumbov) {
			int vrednost = prihodnjeVrednosti.front();

			if (gumb.pritisni(vrednost))
				continue;

			if (!setResitev.contains(vrednost)) {
				setResitev.insert(vrednost);
				prihodnjeVrednosti.push(vrednost);
			}
		}

		prihodnjeVrednosti.pop();
	}

	long long resitev = std::accumulate(setResitev.begin(), setResitev.end(), 0ll);

	return resitev;
}


int main() {

	std::vector<Gumb> seznamGumbov = preberiPodatke("2026/5.txt");
	//for (Gumb gumb : seznamGumbov) std::cout << gumb << '\n';


	long long resitev1 = preveriVseKombinacije(seznamGumbov);
	std::cout << "Obstaja " << resitev1 << " razlicnih kombinacij.\n";

	long long resitev2 = najdiVseVrednosti(seznamGumbov);
	std::cout << "Obstaja " << resitev2 << " razlicnih vrednosti.\n";


	return 0;
}
