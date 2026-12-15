/*
	t = 1:10:25 ur
	zelo lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <vector>
#include <queue>
#include <set>

using Miza = std::vector<std::string>;


class Tocka {
public:
	int x, y;
	int korak;

	constexpr Tocka() : x(0), y(0), korak(0) {}
	constexpr Tocka(int x, int y) : x(x), y(y), korak(0) {}
	constexpr Tocka(int x, int y, int korak) : x(x), y(y), korak(korak) {}
};
Tocka operator+(const Tocka& to1, const Tocka& to2) {
	return Tocka(to1.x + to2.x, to1.y + to2.y, to1.korak + to2.korak);
}
bool operator==(const Tocka& to1, const Tocka& to2) {
	return to1.x == to2.x && to1.y == to2.y;
}
bool operator<(const Tocka& to1, const Tocka& to2) {
	if (to1.x != to2.x) return to1.x < to2.x;
	return to1.y < to2.y;
}

constexpr std::array<Tocka, 4> sosede{
	Tocka(1,0,1),
	Tocka(0,1,1),
	Tocka(-1,0,1),
	Tocka(0,-1,1)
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


int najdiPotRobota(const Miza& miza, Tocka robot) {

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

int najdiDolzinoPoti(const Miza& miza) {

	int resitev = 0;

	std::vector<Tocka> seznamRobotov;

	for (int y = 0; y < miza.size(); y++)
		for (int x = 0; x < miza.front().size(); x++)
			if (miza[y][x] == '@')
				resitev += najdiPotRobota(miza, Tocka(x, y));

	return resitev;
}

long long najdiDolzinoVsehPoti(const std::vector<Miza>& seznamMiz) {

	long long resitev = 1;

	for (const Miza& miza : seznamMiz)
		resitev *= najdiDolzinoPoti(miza);

	return resitev;
}


int main() {

	std::vector<Miza> seznamMiz = preberiPodatke("2026/10.txt");


	long long resitev1 = najdiDolzinoVsehPoti(seznamMiz);
	std::cout << "Zmnozek vseh dolzil poti je " << resitev1 << ".\n";


	return 0;
}
