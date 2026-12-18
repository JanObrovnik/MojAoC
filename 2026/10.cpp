/*
	t = 1:10:25 ur
	zelo lahko
	t ~ 20 ur
	precej tezko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <vector>
#include <queue>
#include <set>
#include <unordered_set>
#include <functional>
#include <algorithm>

using Miza = std::vector<std::string>;


class Tocka {
public:
	int x, y;
	int korak;
	std::string pot;
	std::string pot2;

	Tocka() : x(0), y(0), korak(0), pot(""), pot2("") {}
	Tocka(int x, int y) : x(x), y(y), korak(0), pot(""), pot2("") {}
	Tocka(int x, int y, int korak) : x(x), y(y), korak(korak), pot(""), pot2("") {}
	Tocka(int x, int y, int korak, std::string pot) : x(x), y(y), korak(korak), pot(pot), pot2("") {}

	void pomakni(const char& smer) {
		if		(smer == 'S') y--;
		else if (smer == 'V') x++;
		else if (smer == 'J') y++;
		else if (smer == 'Z') x--;
	}
};
Tocka operator+(const Tocka& to1, const Tocka& to2) {
	return Tocka(to1.x + to2.x, to1.y + to2.y, to1.korak + to2.korak, to1.pot + to2.pot);
}
bool operator==(const Tocka& to1, const Tocka& to2) {
	return to1.x == to2.x && to1.y == to2.y;
}
bool operator<(const Tocka& to1, const Tocka& to2) {
	if (to1.x != to2.x) return to1.x < to2.x;
	return to1.y < to2.y;
}

std::array<Tocka, 4> sosede{
	Tocka(1,0,1,"V"),
	Tocka(0,1,1,"J"),
	Tocka(-1,0,1,"Z"),
	Tocka(0,-1,1,"S")
};

char obrniSmer(const char& smer) {
	if		(smer == 'S') return 'J';
	else if (smer == 'V') return 'Z';
	else if (smer == 'J') return 'S';
	else if (smer == 'Z') return 'V';
}


class Koordinate {
public:
	int x, y;
	int korak;

	Koordinate() : x(0), y(0), korak(0) {}
	Koordinate(int x, int y) : x(x), y(y), korak(0) {}
	Koordinate(int x, int y, int korak) : x(x), y(y), korak(korak) {}

	bool operator==(const Koordinate&) const = default;
};
Koordinate operator+(const Koordinate& to1, const Koordinate& to2) {
	return Koordinate(to1.x + to2.x, to1.y + to2.y, to1.korak + to2.korak);
}
std::ostream& operator<<(std::ostream& os, const Koordinate& ko) {
	return os << ko.x << ',' << ko.y << ':' << ko.korak;
}
struct VectorHash {

	size_t operator()(const std::vector<Koordinate>& vec) const {

		size_t hash = 0;

		for (const Koordinate& ko : vec) {
			hash ^= std::hash<int>{} (ko.x) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
			hash ^= std::hash<int>{} (ko.y) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
		}

		return hash;
	}
};

std::array<Koordinate, 4> sosedeKo{
	Koordinate(1,0,1),
	Koordinate(0,1,1),
	Koordinate(-1,0,1),
	Koordinate(0,-1,1)
};


class Koordinate2 {
public:
	int x, y;
	std::string pot;

	Koordinate2() : x(0), y(0), pot("") {}
	Koordinate2(int x, int y) : x(x), y(y), pot("") {}
	Koordinate2(int x, int y, std::string pot) : x(x), y(y), pot(pot) {}
};
bool operator==(const Koordinate2& ko1, const Koordinate2& ko2) {
	return ko1.x == ko2.x && ko1.y == ko2.y;
}
Koordinate2 operator+(const Koordinate2& to1, const Koordinate2& to2) {
	return Koordinate2(to1.x + to2.x, to1.y + to2.y, to1.pot + to2.pot);
}
std::ostream& operator<<(std::ostream& os, const Koordinate2& ko) {
	return os << ko.x << ',' << ko.y << '(' << ko.pot.size() << ')';
}
struct VectorHash2 {

	size_t operator()(const std::vector<Koordinate2>& vec) const {

		size_t hash = 0;

		for (const Koordinate2& ko : vec) {
			hash ^= std::hash<int>{} (ko.x) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
			hash ^= std::hash<int>{} (ko.y) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
		}

		return hash;
	}
};

class Zbirka {
public:
	std::vector<Koordinate2> seznamTock;
	std::string pot;

	Zbirka() : seznamTock({}), pot("") {}
	Zbirka(std::vector<Koordinate2> seznamTock) : seznamTock(seznamTock), pot("") {}

	int oddaljenost() const {
		auto it = std::max_element(seznamTock.begin(), seznamTock.end(), [](const Koordinate2& ko1, const Koordinate2& ko2) {
			return ko1.pot.size() < ko2.pot.size();
			});
		return pot.size() + it->pot.size();
	}
	void potuj(const Miza& miza, const char& smer, bool& vseNaKoncu, bool& premik) {

		pot.push_back(smer);

		vseNaKoncu = true;
		premik = false;

		for (Koordinate2& tocka : seznamTock) {

			if		(smer == 'S') tocka.y--;
			else if (smer == 'V') tocka.x++;
			else if (smer == 'J') tocka.y++;
			else if (smer == 'Z') tocka.x--;

			if (miza[tocka.y][tocka.x] == '#') {
				if		(smer == 'S') tocka.y++;
				else if (smer == 'V') tocka.x--;
				else if (smer == 'J') tocka.y--;
				else if (smer == 'Z') tocka.x++;
			}
			else {
				premik = true;
				if (tocka.pot.empty()) {
					tocka.pot.push_back(obrniSmer(smer));
				}
				else if (smer == tocka.pot.back()) {
					tocka.pot.pop_back();
				}
				else {
					tocka.pot.push_back(obrniSmer(smer));
				}
			}

			if (miza[tocka.y][tocka.x] != 'S') {
				vseNaKoncu = false;
			}
		}
	}
};
bool operator==(const Zbirka& zb1, const Zbirka& zb2) {
	if (zb1.seznamTock.size() != zb2.seznamTock.size()) return false;
	for (int i = 0; i < zb1.seznamTock.size(); i++)
		if (zb1.seznamTock[i] != zb2.seznamTock[i])
			return false;
	return true;
}
struct ZbirkaHash {

	size_t operator()(const Zbirka& zbirka) const {

		size_t hash = 0;

		for (const Koordinate2& ko : zbirka.seznamTock) {
			hash ^= std::hash<int>{} (ko.x) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
			hash ^= std::hash<int>{} (ko.y) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
		}

		return hash;
	}
};

struct ZbirkaPrimerjava {

	bool operator() (const Zbirka& zb1, const Zbirka& zb2) const {

		return zb1.oddaljenost() > zb2.oddaljenost();
	}
};


std::vector<Miza> preberiPodatke(const std::string& pot) {

	std::vector<Miza> resitev;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	resitev.push_back({});

	std::string vrstica;

	while (podatki.peek() != EOF) {

		std::getline(podatki, vrstica);

		if (vrstica.empty()) {
			resitev.push_back({});
			continue;
		}

		resitev.back().push_back(vrstica);
	}

	podatki.close();

	return resitev;
}


int najdiPotRobota1(const Miza& miza, Tocka robot) {

	std::set<Tocka> obiskaneTocke;
	std::queue<Tocka> prihodnjeTocke;
	prihodnjeTocke.push(robot);
	
	while (!prihodnjeTocke.empty()) {

		robot = prihodnjeTocke.front();

		for (const Tocka& soseda : sosede) {

			Tocka nova = robot + soseda;

			if (miza[nova.y][nova.x] == 'S')
				return nova.korak;
			
			if (miza[nova.y][nova.x] == '.' && !obiskaneTocke.contains(nova)) {
				prihodnjeTocke.push(nova);
				obiskaneTocke.insert(nova);
			}
		}

		prihodnjeTocke.pop();
	}

	return -1;
}

int najdiDolzinoPoti1(const Miza& miza) {

	int resitev = 0;

	for (int y = 0; y < miza.size(); y++)
		for (int x = 0; x < miza.front().size(); x++)
			if (miza[y][x] == '@')
				resitev += najdiPotRobota1(miza, Tocka(x, y));

	return resitev;
}

long long najdiDolzinoVsehPoti1(const std::vector<Miza>& seznamMiz) {

	long long resitev = 1;

	for (int i = 0; i < seznamMiz.size(); i++) {
		int resitevVmesna = najdiDolzinoPoti1(seznamMiz[i]);
		resitev *= resitevVmesna;
		std::cout << "Dolzina poti " << i << ": " << resitevVmesna << '\n';
	}

	return resitev;
}


std::string dolociPotRobota2(const Miza& miza, Tocka robot) {

	std::string resitev;

	std::set<Tocka> obiskaneTocke;
	std::queue<Tocka> prihodnjeTocke;
	prihodnjeTocke.push(robot);

	while (!prihodnjeTocke.empty()) {

		robot = prihodnjeTocke.front();

		for (const Tocka& soseda : sosede) {

			Tocka nova = robot + soseda;

			if (miza[nova.y][nova.x] == 'S')
				return nova.pot;

			if (miza[nova.y][nova.x] == '.' && !obiskaneTocke.contains(nova)) {
				prihodnjeTocke.push(nova);
				obiskaneTocke.insert(nova);
			}
		}

		prihodnjeTocke.pop();
	}

	return "";
}

char potencialniPomik(const Miza& miza, Tocka robot, const char& smer) {

	robot.pomakni(smer);

	return miza[robot.y][robot.x] == '#' ? '#' : '.';
}
void vrniSe(std::vector<std::pair<std::vector<Tocka>, std::string>>& zgodovina, std::vector<Tocka>& seznamRobotov) {

	while (!zgodovina.empty() && zgodovina.back().second.empty()) {
		zgodovina.pop_back();
	}

	if (zgodovina.empty())
		return;

	seznamRobotov = zgodovina.back().first;
}
void pomakni(const Miza& miza, std::vector<Tocka>& seznamRobotov, const char& smer) {

	seznamRobotov[0].pot2.push_back(smer);

	for (Tocka& robot : seznamRobotov) {

		if (potencialniPomik(miza, robot, smer) == '.') {
			if (robot.pot.empty()) {
				robot.pot.push_back(obrniSmer(smer));
			}
			else if (smer == robot.pot.back()) {
				robot.pot.pop_back();
			}
			else {
				robot.pot.push_back(obrniSmer(smer));
			}
			robot.pomakni(smer);
		}
	}
}

int skupnoPotovanje21(const Miza& miza, std::vector<Tocka> seznamRobotov) {

	int maxDolzina = 0;
	for (const Tocka& tocka : seznamRobotov)
		maxDolzina += tocka.pot.size();

	std::string koncnaPot = "";

	std::vector<std::pair<std::vector<Tocka>, std::string>> zgodovina;

	int i = 0;

	while (true) {

		zgodovina.push_back({ seznamRobotov,"" });

		bool vrnitev = false;

		for (const Tocka& robot : seznamRobotov) {
			if (zgodovina.size() + robot.pot.size() > maxDolzina) {
				vrniSe(zgodovina, seznamRobotov);
				vrnitev = true;
				if (zgodovina.empty()) {
					std::cout << " - Konec: " << koncnaPot << '\n';
					return koncnaPot.size();
				}
			}
		}

		if (!vrnitev) {
			for (const char& smer : "ZSVJ") {

				for (Tocka& robot : seznamRobotov) {

					char c = potencialniPomik(miza, robot, smer);

					if (c == '.' && !robot.pot.empty() && smer == robot.pot.back()) {
						zgodovina.back().second.push_back(smer);
						break;
					}
				}
			}
		}

		if (zgodovina.back().second.empty()) {
			koncnaPot = seznamRobotov[0].pot2;
			maxDolzina = koncnaPot.size();
			std::cout << maxDolzina << ": " << koncnaPot << '\n';
			continue;
		}

		pomakni(miza, seznamRobotov, zgodovina.back().second.back());
		zgodovina.back().second.pop_back();
	}

	return maxDolzina;
}
int skupnoPotovanje22(const Miza& miza, const std::vector<Tocka>& seznamRobotov) {

	std::vector<Koordinate> seznamRobotovKo;
	for (const Tocka& to : seznamRobotov)
		seznamRobotovKo.push_back(Koordinate(to.x, to.y));

	std::unordered_set<std::vector<Koordinate>, VectorHash> obiskaneTocke;
	obiskaneTocke.insert(seznamRobotovKo);
	std::queue<std::vector<Koordinate>> prihodnjeTocke;
	prihodnjeTocke.push(seznamRobotovKo);

	while (!prihodnjeTocke.empty()) {

		seznamRobotovKo = prihodnjeTocke.front();

		for (const Koordinate& soseda : sosedeKo) {

			bool vseNaKoncu = true;
			bool premik = false;

			std::vector<Koordinate> seznamNovih;
			seznamNovih.reserve(seznamRobotovKo.size());

			for (const Koordinate& robot : seznamRobotovKo) {

				Koordinate nova = robot + soseda;

				if (miza[nova.y][nova.x] == '#') {
					nova.x = robot.x;
					nova.y = robot.y;
				}
				else {
					premik = true;
				}

				seznamNovih.push_back(nova);

				if (miza[nova.y][nova.x] != 'S')
					vseNaKoncu = false;
			}

			if (vseNaKoncu) {
				return seznamNovih.front().korak;
			}

			if (premik && !obiskaneTocke.contains(seznamNovih)) {
				obiskaneTocke.insert(seznamNovih);
				prihodnjeTocke.push(seznamNovih);
			}
		}

		prihodnjeTocke.pop();
	}

	return -1;
}
int skupnoPotovanje23(const Miza& miza, const std::vector<Tocka>& seznamRobotov) {

	Zbirka zbirka;

	for (const Tocka& to : seznamRobotov) {
		zbirka.seznamTock.push_back(Koordinate2(to.x, to.y, to.pot));
	}

	std::unordered_set<Zbirka, ZbirkaHash> obiskaneTocke;
	obiskaneTocke.insert(zbirka.seznamTock);
	std::priority_queue<Zbirka, std::vector<Zbirka>, ZbirkaPrimerjava> prihodnjeZbirke;
	prihodnjeZbirke.push(zbirka);


	while (!prihodnjeZbirke.empty()) {
		
		zbirka = prihodnjeZbirke.top();
		prihodnjeZbirke.pop();

		for (const char& smer : { 'J','V','Z','S' }) {

			bool vseNaKoncu = true;
			bool premik = false;

			Zbirka novaZbirka = zbirka;

			novaZbirka.potuj(miza, smer, vseNaKoncu, premik);


			if (vseNaKoncu) {
				return novaZbirka.pot.size();
			}

			if (premik) {
				if (obiskaneTocke.contains(novaZbirka)) {
					if (novaZbirka.pot.size() < obiskaneTocke.find(novaZbirka)->pot.size()) {

						obiskaneTocke.erase(novaZbirka);
						obiskaneTocke.insert(novaZbirka);

						prihodnjeZbirke.push(novaZbirka); // Zadnja stvar, ki je manjkala
					}
				}
				else {
					prihodnjeZbirke.push(novaZbirka);
					obiskaneTocke.insert(novaZbirka);
				}
			}
		}
	}

	return -1;
}

int najdiDolzinoPoti2(const Miza& miza) {

	int resitev = 0;

	std::vector<Tocka> seznamRobotov;

	for (int y = 0; y < miza.size(); y++)
		for (int x = 0; x < miza.front().size(); x++)
			if (miza[y][x] == '@')
				seznamRobotov.push_back(Tocka(x, y));

	for (Tocka& tocka : seznamRobotov) {
		tocka.pot = dolociPotRobota2(miza, tocka);
		std::reverse(tocka.pot.begin(), tocka.pot.end());
	}

	//resitev = skupnoPotovanje21(miza, seznamRobotov); // ne dela
	//resitev = skupnoPotovanje22(miza, seznamRobotov); // dela prepocasi
	resitev = skupnoPotovanje23(miza, seznamRobotov);

	return resitev;
}

long long najdiDolzinoVsehPoti2(const std::vector<Miza>& seznamMiz) {

	long long resitev = 1;

	for (int i = 0; i < seznamMiz.size(); i++) {
		int resitevVmesna = najdiDolzinoPoti2(seznamMiz[i]);
		resitev *= resitevVmesna;
		std::cout << "Dolzina poti " << i << ": " << resitevVmesna << '\n';
	}

	return resitev;
}


int main() {

	std::vector<Miza> seznamMiz = preberiPodatke("2026/10.txt");


	long long resitev1 = najdiDolzinoVsehPoti1(seznamMiz);
	std::cout << "Zmnozek vseh dolzin poti je " << resitev1 << ".\n\n";

	long long resitev2 = najdiDolzinoVsehPoti2(seznamMiz);
	std::cout << "Zmnozek vseh hkratnih dolzin poti je " << resitev2 << ".\n\n";


	return 0;
}
