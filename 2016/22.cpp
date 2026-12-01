/*
	t = 44:07 min
	zelo lahko
	t = 3:35:48 ur
	relativno lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <vector>


class Vozlisce {
public:
	int x, y;
	int size, used, avail, useProc;
	bool iskana;

	Vozlisce() : x(0), y(0), size(0), used(0), avail(0), useProc(0), iskana(false) {}
	Vozlisce(int x, int y) : x(x), y(y), size(0), used(0), avail(0), useProc(0), iskana(false) {}

	void print() const {
		std::cout << '(' << x << ',' << y << ")\t";
		std::cout << size << '\t' << used << '\t' << avail << '\t' << useProc;
		std::cout << '\n';
	}
};
void printSeznamVozlisc(const std::vector<Vozlisce>& seznamVozlisc) {

	int velX = seznamVozlisc.back().x + 1;
	int velY = seznamVozlisc.back().y + 1;
	std::vector<std::string> tabela = std::vector<std::string>(velY, std::string(velX, '.'));

	unsigned int sizeMax = 0;
	unsigned int sizeMin = -1;
	unsigned int usedMax = 0;
	unsigned int usedMin = -1;

	for (const Vozlisce& voz : seznamVozlisc) {
		if (voz.iskana) {
			tabela[voz.y][voz.x] = 'G';
			std::cout << "G: " << voz.x << ',' << voz.y << '\n';
		}
		else if (voz.used == 0) {
			tabela[voz.y][voz.x] = '_';
			std::cout << "_: " << voz.x << ',' << voz.y << '\n';
		}
		else if (voz.used > 100) {
			tabela[voz.y][voz.x] = '#';
		}

		if (voz.size > sizeMax && voz.size < 100) sizeMax = voz.size;
		if (voz.size < sizeMin) sizeMin = voz.size;

		if (voz.used > usedMax && voz.used < 100) usedMax = voz.used;
		if (voz.used < usedMin && voz.used > 0) usedMin = voz.used;
	}

	//std::cout << "Size: " << sizeMin << " - " << sizeMax << '\n';
	//std::cout << "Used: " << usedMin << " - " << usedMax << '\n';

	for (const std::string& str : tabela)
		std::cout << str << '\n';
}
bool operator==(const Vozlisce& voz1, const Vozlisce& voz2) {
	return voz1.x == voz2.x && voz1.y == voz2.y;
}

class Koordinate {
public:
	int x, y;

	constexpr Koordinate() : x(0), y(0) {}
	constexpr Koordinate(int x, int y) : x(x), y(y) {}

	void print() const {
		std::cout << '(' << x << ',' << y << ')' << '\n';
	}
};
void operator++(Koordinate& ko) {
	ko.x++;
	ko.y++;
}
Koordinate operator+(const Koordinate& ko1, const Koordinate& ko2) {
	return Koordinate(ko1.x + ko2.x, ko1.y + ko2.y);
}
bool operator==(const Koordinate& ko1, const Koordinate& ko2) {
	return ko1.x == ko2.x && ko1.y == ko2.y;
}
bool operator!=(const Koordinate& ko1, const Koordinate& ko2) {
	return !(ko1 == ko2);
}

class Tocka {
public:
	unsigned int vrednost;
	bool dovoljeno;
	bool prosta;
	bool iskana;
	bool obiskana;
	Koordinate predhodnja;

	Tocka() : vrednost(-1), dovoljeno(true), prosta(false), iskana(false), obiskana(false), predhodnja(Koordinate(-1, -1)) {}
	Tocka(bool dovoljeno) : vrednost(-1), dovoljeno(dovoljeno), prosta(false), iskana(false), obiskana(false), predhodnja(Koordinate(-1,-1)) {}
};
void printSeznamTock(const std::vector<std::vector<Tocka>>& seznamTock) {

	for (const std::vector<Tocka>& vrstica : seznamTock) {
		for (const Tocka& tocka : vrstica)
			std::cout << tocka.dovoljeno;
		std::cout << '\n';
	}
}


std::vector<Vozlisce> preberiPodatke(const std::string& pot) {

	std::vector<Vozlisce> resitev;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::string str;
	std::getline(podatki, str);
	std::getline(podatki, str);

	while (podatki.peek() != EOF) {
		resitev.push_back(Vozlisce());
		podatki.ignore(16);
		podatki >> resitev.back().x;
		podatki.ignore(2);
		podatki >> resitev.back().y;
		podatki >> resitev.back().size;
		podatki.ignore(1);
		podatki >> resitev.back().used;
		podatki.ignore(1);
		podatki >> resitev.back().avail;
		podatki.ignore(1);
		podatki >> resitev.back().useProc;
		podatki.ignore(2);

		//resitev.back().print();
	}

	podatki.close();

	return resitev;
}


int pregeljProstor(const std::vector<Vozlisce>& seznamVozlisc) {

	int resitev = 0;

	for (int i = 0; i < seznamVozlisc.size(); i++) {
		for (int j = 0; j < seznamVozlisc.size(); j++) { 
			
			if (i == j) 
				continue;
			if (seznamVozlisc[i].used == 0)
				continue;

			resitev += seznamVozlisc[i].used <= seznamVozlisc[j].avail;
		}
	}

	return resitev;
}


void pripisiIskano(std::vector<Vozlisce>& seznamVozlisc, Vozlisce iskano) {
	for (Vozlisce& voz : seznamVozlisc)
		if (voz == iskano) {
			voz.iskana = true;
			return;
		}
}

std::vector<std::vector<Tocka>> poenostavi(const std::vector<Vozlisce>& seznamVozlisc) {

	int velX = seznamVozlisc.back().x + 1;
	int velY = seznamVozlisc.back().y + 1;
	std::vector<std::vector<Tocka>> resitev = std::vector<std::vector<Tocka>>(velY, std::vector<Tocka>(velX));

	for (const Vozlisce& voz : seznamVozlisc) {
		if (voz.used > 100)
			resitev[voz.y][voz.x].dovoljeno = false;
		if (voz.iskana)
			resitev[voz.y][voz.x].iskana = true;
		if (voz.used == 0)
			resitev[voz.y][voz.x].prosta = true;
	}
	//printSeznamTock(resitev);

	for (std::vector<Tocka>& vrstica : resitev) {
		vrstica.insert(vrstica.begin(), Tocka(false));
		vrstica.push_back(Tocka(false));
	}
	resitev.insert(resitev.begin(), std::vector<Tocka>(velX + 2, Tocka(false)));
	resitev.push_back(std::vector<Tocka>(velX + 2, Tocka(false)));
	//printSeznamTock(resitev);

	return resitev;
}
void identificirajKljucneTocke(const std::vector<std::vector<Tocka>>& seznamTock, Koordinate& iskana, Koordinate& prosta) {

	for (int y = 0; y < seznamTock.size(); y++)
		for (int x = 0; x < seznamTock[y].size(); x++) {
			if (seznamTock[y][x].iskana) {
				iskana.x = x;
				iskana.y = y;
			}
			if (seznamTock[y][x].prosta) {
				prosta.x = x;
				prosta.y = y;
			}
		}
}

std::vector<Koordinate> najdiPot(std::vector<std::vector<Tocka>> seznamTock, Koordinate zacetek, Koordinate konec) {

	std::vector<Koordinate> resitev;

	std::vector<Koordinate> seznamPrihodnjih{};
	Koordinate tekoca = zacetek;

	constexpr std::array<Koordinate, 4> sosede{ Koordinate(1,0),Koordinate(0,1),Koordinate(-1,0),Koordinate(0,-1) };

	while (tekoca != konec) {

		for (const Koordinate& soseda : sosede) {

			Koordinate nova = tekoca + soseda;

			if (!seznamTock[nova.y][nova.x].dovoljeno)
				continue;
			if (seznamTock[nova.y][nova.x].obiskana)
				continue;
			if (seznamTock[nova.y][nova.x].iskana)
				continue;

			seznamTock[nova.y][nova.x].obiskana = true;
			seznamTock[nova.y][nova.x].predhodnja = tekoca;

			seznamPrihodnjih.push_back(nova);
		}

		tekoca = seznamPrihodnjih.front();
		seznamPrihodnjih.erase(seznamPrihodnjih.begin());
	}

	while (tekoca != zacetek) {
		resitev.push_back(tekoca);
		tekoca = seznamTock[tekoca.y][tekoca.x].predhodnja;
	}

	return resitev;
}

int potujPoPoti(std::vector<std::vector<Tocka>> seznamTock, std::vector<Koordinate> pot, Koordinate zacetek, Koordinate iskana) {

	int resitev = 0;

	constexpr std::array<Koordinate, 4> sosede{ Koordinate(1,0),Koordinate(0,1),Koordinate(-1,0),Koordinate(0,-1) };

	while (!pot.empty()) {

		Koordinate tekoca = pot.back();
		pot.pop_back();

		resitev += najdiPot(seznamTock, zacetek, tekoca).size();

		for (Koordinate soseda : sosede) {

			soseda = tekoca + soseda;

			if (seznamTock[soseda.y][soseda.x].iskana) {

				seznamTock[soseda.y][soseda.x].iskana = false;
				seznamTock[tekoca.y][tekoca.x].iskana = true;

				zacetek = soseda;

				resitev++;

				break;
			}
		}
	}

	return resitev;
}


int premikaj(const std::vector<Vozlisce>& seznamVozlisc) {

	std::vector<std::vector<Tocka>> seznamTock = poenostavi(seznamVozlisc);
	//printSeznamTock(seznamTock);

	Koordinate konec(1,1);
	Koordinate iskana;
	Koordinate prosta;
	identificirajKljucneTocke(seznamTock, iskana, prosta);
	//konec.print();
	//iskana.print();
	//prosta.print();

	std::vector<Koordinate> pot = najdiPot(seznamTock, iskana, konec);
	//for (const Koordinate& ko : pot) ko.print();

	return potujPoPoti(seznamTock, pot, prosta, iskana);
}


int main() {

	std::vector<Vozlisce> seznamVozlisc = preberiPodatke("2016/22.txt");
	
	pripisiIskano(seznamVozlisc, Vozlisce(seznamVozlisc.back().x, 0));
	//printSeznamVozlisc(seznamVozlisc);


	int resitev1 = pregeljProstor(seznamVozlisc);
	std::cout << "Stevilo prostih parov je " << resitev1 << ".\n";

	int resitev2 = premikaj(seznamVozlisc);
	std::cout << "Stevilo potrebnih korakov je " << resitev2 << ".\n";


	return 0;
}
