/*
	t = 31:31 min
	precej lahko
	t = 3:02:36 ur
	srednja tezavnost
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <algorithm>


class Tocka {
public:
	int x, y;

	Tocka() : x(0), y(0) {}
	Tocka(int x, int y) : x(x), y(y) {}
};

bool operator==(const Tocka& to1, const Tocka& to2) {
	return to1.x == to2.x && to1.y == to2.y;
}
bool operator!=(const Tocka& to1, const Tocka& to2) {
	return !(to1 == to2);
}
bool operator<(const Tocka& to1, const Tocka& to2) {
	if (to1.x != to2.x) return to1.x < to2.x;
	return to1.y < to2.y;
}
Tocka operator+(const Tocka& to1, const Tocka& to2) {
	return Tocka(to1.x + to2.x, to1.y + to2.y);
}
Tocka operator-(const Tocka& to1, const Tocka& to2) {
	return Tocka(to1.x - to2.x, to1.y - to2.y);
}
std::ostream& operator<<(std::ostream& os, const Tocka& to) {
	return os << to.x << ',' << to.y;
}


std::map<int, std::vector<int>> preberiPodatke(const std::string& pot) {

	std::map<int, std::vector<int>> resitev;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::string vrstica;
	int vred1, vred2;

	while (podatki.peek() != EOF) {

		std::getline(podatki, vrstica);
		std::stringstream ss(vrstica);

		ss >> vred1;
		ss.ignore(1);

		while (ss.peek() != EOF) {

			ss >> vred2;
			ss.ignore(1);

			resitev[vred1].push_back(vred2);
			resitev[vred2].push_back(vred1);
		}
	}

	podatki.close();

	return resitev;
}


void brisiRobove(std::map<int, std::vector<int>>& seznamPovezav) {

	std::vector<int> seznamBrisanja;

	for (const std::pair<int, std::vector<int>>& par : seznamPovezav)
		if (par.second.size() <= 2)
			seznamBrisanja.push_back(par.first);

	for (const int& brisanje : seznamBrisanja) {
		for (const int& vsebuje : seznamPovezav[brisanje]) {

			auto it = std::find(seznamPovezav[vsebuje].begin(), seznamPovezav[vsebuje].end(), brisanje);
			if (it != seznamPovezav[vsebuje].end())
				seznamPovezav[vsebuje].erase(it);
		}

		seznamPovezav.erase(brisanje);
	}
}

int brisiDoSredine(std::map<int, std::vector<int>> seznamPovezav) {

	while (seznamPovezav.size() > 1)
		brisiRobove(seznamPovezav);

	return seznamPovezav.begin()->first;
}


void printMrezo(const std::map<int, Tocka>& seznamTock) {

	const int velikost = sqrt(seznamTock.size());

	std::vector<std::vector<int>> mreza = std::vector<std::vector<int>>(velikost, std::vector<int>(velikost, 0));

	for (const std::pair<int, Tocka>& par : seznamTock) {
		const Tocka& tocka = par.second;
		mreza[tocka.y][tocka.x] = par.first;
	}

	for (const std::vector<int>& vec : mreza) {
		for (const int& i : vec)
			std::cout << i << '\t';
		std::cout << '\n';
	}
}

void postaviPrviRobMreze(const std::map<int, std::vector<int>>& seznamPovezav, std::map<int, Tocka>& seznamTock) {
	
	int tekociID = 0;

	for (const std::pair<int, std::vector<int>>& par : seznamPovezav)
		if (par.second.size() == 2) {
			seznamTock[par.first] = Tocka(0, 0);
			seznamTock[par.second.front()] = Tocka(1, 0);
			tekociID = par.second.front();
			break;
		}

	bool seNaRobu = true;

	while (seNaRobu)
		for (const int& soseda : seznamPovezav.at(tekociID)) {
			if (seznamPovezav.at(soseda).size() == 3 && !seznamTock.contains(soseda)) {
				seznamTock[soseda] = Tocka(seznamTock.size(), 0);
				tekociID = soseda;
				seNaRobu = true;
				break;
			}
			seNaRobu = false;
		}

	for (const int& soseda : seznamPovezav.at(tekociID))
		if (seznamPovezav.at(soseda).size() == 2 && !seznamTock.contains(soseda)) {
			seznamTock[soseda] = Tocka(seznamTock.size(), 0);
			tekociID = soseda;
			break;
		}
}
void zapolniCelotnoMrezo(const std::map<int, std::vector<int>>& seznamPovezav, std::map<int, Tocka>& seznamTock) {

	std::vector<int> mejaID;

	for (const std::pair<int, Tocka>& par : seznamTock)
		mejaID.push_back(par.first);

	while (seznamTock.size() != seznamPovezav.size()) {

		std::vector<int> novaMejaID;

		for (const int& tekociID : mejaID) {
			for (const int& soseda : seznamPovezav.at(tekociID)) {
				if (!seznamTock.contains(soseda)) {
					const Tocka& tekocaTocka = seznamTock.at(tekociID);
					
					seznamTock[soseda] = Tocka(tekocaTocka.x, tekocaTocka.y + 1);
					novaMejaID.push_back(soseda);

					break;
				}
			}
		}

		mejaID = novaMejaID;
	}
}

bool pravilnaRazlikaTock(const std::map<int, Tocka>& seznamTock, const std::map<int, Tocka>& koncneLokacije) {

	std::set<Tocka> setTock;

	for (const std::pair<int, Tocka>& par : koncneLokacije)
		setTock.insert(par.second - seznamTock.at(par.first));

	if (setTock.size() == 1)
		return true;

	return false;
}

void rotacija(std::map<int, Tocka>& seznamTock, const int& velikost) {
	for (auto it = seznamTock.begin(); it != seznamTock.end(); it++) {
		const Tocka kopija = it->second;
		it->second.x = kopija.y;
		it->second.y = -kopija.x + (velikost - 1);
	}
}
void zrcaljenje(std::map<int, Tocka>& seznamTock) {
	for (auto it = seznamTock.begin(); it != seznamTock.end(); it++) {
		const Tocka kopija = it->second;
		it->second.x = kopija.y;
		it->second.y = kopija.x;
	}
}

std::map<int, Tocka> skrajsajSeznam(const std::map<int, Tocka>& seznamTock, const std::map<int, Tocka>& koncneLokacije) {
	std::map<int, Tocka> resitev;
	for (auto it = seznamTock.begin(); it != seznamTock.end(); it++)
		resitev[it->first] = seznamTock.at(it->first);
	return resitev;
}

Tocka zamikTock(const std::map<int, Tocka>& seznamTock, const int& iskanID, const std::map<int, Tocka>& koncneLokacije) {

	int velikost = sqrt(seznamTock.size());

	std::map<int, Tocka> seznamTockSkrajsan = skrajsajSeznam(seznamTock, koncneLokacije);
	seznamTockSkrajsan[iskanID] = seznamTock.at(iskanID);

	for (int i = 0; i < 2; i++) {
		for (int i = 0; i < 4; i++) {

			if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije))
				return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);

			rotacija(seznamTockSkrajsan, velikost);
		}

		zrcaljenje(seznamTockSkrajsan);
	}

	//for (int i = 0; i < 4; i++) {
	//
	//	if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije))
	//		return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);
	//
	//	rotacija(seznamTockSkrajsan, velikost);
	//}
	//
	//zrcaljenje(seznamTockSkrajsan);
	//
	//for (int i = 0; i < 4; i++) {
	//
	//	if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije))
	//		return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);
	//
	//	rotacija(seznamTockSkrajsan, velikost);
	//}

	//if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije)) 
	//	return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);
	//
	//rotacija(seznamTockSkrajsan, velikost);
	//if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije)) 
	//	return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);
	//
	//rotacija(seznamTockSkrajsan, velikost);
	//if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije)) 
	//	return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);
	//
	//rotacija(seznamTockSkrajsan, velikost);
	//if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije)) 
	//	return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);
	//
	//rotacija(seznamTockSkrajsan, velikost);
	//zrcaljenje(seznamTockSkrajsan);
	//if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije)) 
	//	return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);
	//
	//rotacija(seznamTockSkrajsan, velikost);
	//if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije)) 
	//	return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);
	//
	//rotacija(seznamTockSkrajsan, velikost);
	//if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije)) 
	//	return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);
	//
	//rotacija(seznamTockSkrajsan, velikost);
	//if (pravilnaRazlikaTock(seznamTockSkrajsan, koncneLokacije)) 
	//	return seznamTockSkrajsan[iskanID] + Tocka(koncneLokacije.begin()->second - seznamTockSkrajsan[koncneLokacije.begin()->first]);


	return Tocka(-1, -1);
}

Tocka generirajMrezo(const std::map<int, std::vector<int>>& seznamPovezav, const int& iskanID, const std::map<int, Tocka>& koncneLokacije) {

	std::map<int, Tocka> seznamTock;

	postaviPrviRobMreze(seznamPovezav, seznamTock);
	zapolniCelotnoMrezo(seznamPovezav, seznamTock);

	Tocka najdena = zamikTock(seznamTock, iskanID, koncneLokacije);

	return najdena;
}


void printSeznamPovezav(const std::map<int, std::vector<int>>& seznamPovezav) {
	for (const std::pair<int, std::vector<int>>& par : seznamPovezav) {
		std::cout << par.first << ": ";
		for (const int& i : par.second) {
			std::cout << i << ", ";
		}
		std::cout << '\n';
	}
	std::cout << '\n';
}

int main() {

	std::map<int, Tocka> koncneLokacije;
	koncneLokacije[1] = Tocka(47, 30);
	koncneLokacije[2] = Tocka(29, 59);
	koncneLokacije[3] = Tocka(56, 35);

	std::map<int, std::vector<int>> seznamPovezav = preberiPodatke("2026/6.txt");
	//printSeznamPovezav(seznamPovezav);


	int resitev1 = brisiDoSredine(seznamPovezav);
	std::cout << "Srednji ID je " << resitev1 << ".\n";

	Tocka resitev2 = generirajMrezo(seznamPovezav, 2026, koncneLokacije);
	std::cout << "Vrednost 2026 je v tocki " << resitev2 << ".\n";


	return 0;
}
