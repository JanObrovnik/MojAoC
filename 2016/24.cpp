/*
	t = 2:41:03 ur
	nekoliko lahko
	t = 1:14 min
	neverjetno lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <vector>
#include <algorithm>
#include <queue>


class Tocka {
public:
	int x, y;
	
	constexpr Tocka() : x(0), y(0) {}
	constexpr Tocka(int x, int y) : x(x), y(y) {}
};
Tocka operator+(const Tocka& to1, const Tocka& to2) {
	return Tocka(to1.x + to2.x, to1.y + to2.y);
}
void operator+=(Tocka& to1, const Tocka& to2) {
	to1.x += to2.x;
	to1.y += to2.y;
}
bool operator==(const Tocka& to1, const Tocka& to2) {
	return to1.x == to2.x && to1.y == to2.y;
}

constexpr std::array<Tocka, 4> seznamSosed{ Tocka(0,1),Tocka(1,0) ,Tocka(0,-1) ,Tocka(-1,0) };

class Vozlisce {
public:
	bool jePrehodno;
	bool zeObiskano;
	int stKorakov;
	
	Vozlisce(const char& oznaka) {
		if (oznaka == '#') jePrehodno = false;
		else jePrehodno = true;
		zeObiskano = false;
		stKorakov = 0;
	}
};


void preberiPodatke(const std::string& pot, std::vector<std::vector<Vozlisce>>& labirint, std::vector<Tocka>& seznamPotrebnihObiskov) {

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return;
	}

	std::string vrstica;

	int y = 0;

	while (podatki.peek() != EOF) {

		labirint.push_back({});
		
		std::getline(podatki, vrstica);
		
		int x = 0;

		for (const char& c : vrstica) {
			
			labirint.back().push_back(c);

			if (c >= '0' && c <= '9') {
				seznamPotrebnihObiskov.push_back(Tocka(x, y));
				if (c == '0' && seznamPotrebnihObiskov.size() > 1)
					std::swap(seznamPotrebnihObiskov.front(), seznamPotrebnihObiskov.back());
			}

			x++;
		}

		y++;
	}

	podatki.close();

	return;
}


std::vector<int> dolzinaPoti(std::vector<std::vector<Vozlisce>> labirint, const std::vector<Tocka>& seznamPotrebnihObiskov, Tocka zacetek) {

	std::vector<int> resitev(seznamPotrebnihObiskov.size(), 0);

	std::queue<Tocka> seznamPrihodnjihTock;
	seznamPrihodnjihTock.push(zacetek);

	labirint[zacetek.y][zacetek.x].zeObiskano = true;

	int steviloTock = 0;

	while (!seznamPrihodnjihTock.empty()) {
		const Tocka& tekocaTocka = seznamPrihodnjihTock.front();

		for (int i = 0; i < seznamPotrebnihObiskov.size(); i++) {
			if (tekocaTocka == seznamPotrebnihObiskov[i]) {
				resitev[i] = labirint[tekocaTocka.y][tekocaTocka.x].stKorakov;
				break;
			}
		}

		for (const Tocka& soseda : seznamSosed) {

			Tocka novaTocka = tekocaTocka + soseda;
			
			if (labirint[novaTocka.y][novaTocka.x].zeObiskano || !labirint[novaTocka.y][novaTocka.x].jePrehodno)
				continue;

			labirint[novaTocka.y][novaTocka.x].stKorakov = labirint[tekocaTocka.y][tekocaTocka.x].stKorakov + 1;
			labirint[novaTocka.y][novaTocka.x].zeObiskano = true;
			seznamPrihodnjihTock.push(novaTocka);
		}

		seznamPrihodnjihTock.pop();
	}

	return resitev;
}

std::vector<std::vector<int>> vseDolzinePoti(std::vector<std::vector<Vozlisce>> labirint, const std::vector<Tocka>& seznamPotrebnihObiskov) {

	std::vector<std::vector<int>> resitev;

	for (int i = 0; i < seznamPotrebnihObiskov.size(); i++)
		resitev.push_back(dolzinaPoti(labirint, seznamPotrebnihObiskov, seznamPotrebnihObiskov[i]));

	return resitev;
}

int potujPoPoti(const std::vector<std::vector<int>>& vsePoti, const std::vector<int>& vrstiRed) {

	int resitev = 0;

	for (int i = 1; i < vrstiRed.size(); i++)
		resitev += vsePoti[vrstiRed[i - 1]][vrstiRed[i]];

	return resitev;
}

unsigned int preveriVseMoznosti(std::vector<std::vector<Vozlisce>> labirint, const std::vector<Tocka>& seznamPotrebnihObiskov, bool del2 = false) {

	std::vector<std::vector<int>> vsePoti = vseDolzinePoti(labirint, seznamPotrebnihObiskov);
	
	//for (int i = 0; i < vsePoti.size(); i++) {
	//	std::cout << seznamPotrebnihObiskov[i].x << ',' << seznamPotrebnihObiskov[i].y << '\t';
	//	for (int j = 0; j < vsePoti[i].size(); j++) {
	//		std::cout << vsePoti[i][j] << '\t';
	//	}
	//	std::cout << '\n';
	//}

	std::vector<int> vrstiRed;
	for (int i = 1; i < seznamPotrebnihObiskov.size(); i++)
		vrstiRed.push_back(i);

	unsigned int resitev = -1;

	do {
		vrstiRed.insert(vrstiRed.begin(), 0);
		if (del2) vrstiRed.push_back(0);

		//for (int i : vrstiRed)
		//	std::cout << i << ' ';
		//std::cout << '\n';

		int vmesnaResitev = potujPoPoti(vsePoti, vrstiRed);
		if (vmesnaResitev < resitev)
			resitev = vmesnaResitev;

		if (del2) vrstiRed.pop_back();
		vrstiRed.erase(vrstiRed.begin());

	} while (std::next_permutation(vrstiRed.begin(), vrstiRed.end()));

	return resitev;
}


void printLabirint(const std::vector<std::vector<Vozlisce>>& labirint) {
	for (const std::vector<Vozlisce>& vrstica : labirint) {
		for (const Vozlisce& vozlisce : vrstica) {
			std::cout << (vozlisce.jePrehodno ? '.' : '#');
		}
		std::cout << '\n';
	}
}
void printTock(const std::vector<Tocka>& seznamTock) {
	for (const Tocka& tocka : seznamTock) {
		std::cout << tocka.x << ',' << tocka.y << '\n';
	}
}

int main() {

	std::vector<std::vector<Vozlisce>> labirint;
	std::vector<Tocka> seznamPotrebnihObiskov;

	preberiPodatke("2016/24.txt", labirint, seznamPotrebnihObiskov);
	//printLabirint(labirint);
	//printTock(seznamPotrebnihObiskov);


	unsigned int resitev1 = preveriVseMoznosti(labirint, seznamPotrebnihObiskov);
	std::cout << "Najkrajsa pot je " << resitev1 << ".\n";
	
	unsigned int resitev2 = preveriVseMoznosti(labirint, seznamPotrebnihObiskov, true);
	std::cout << "Najkrajsa pot z vrnitvijo je " << resitev2 << ".\n";


	return 0;
}
