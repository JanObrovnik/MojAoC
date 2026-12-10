/*
	t = 1:33:46 ur
	lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>


// | takes 2 microseconds to print.
// - takes 3 microseconds to print.
// F takes 5 microseconds to print.
// 7 takes 7 microseconds to print.
// L takes 11 microseconds to print.
// J takes 13 microseconds to print.
enum Cena {
	SJ = 2,
	VZ = 3,
	JV = 5,
	JZ = 7,
	SV = 11,
	SZ = 13,
	size = 0
};
inline Cena cenaPovezave(const char& c) {
	if (c == '|') return SJ;
	if (c == '-') return VZ;
	if (c == 'F') return JV;
	if (c == '7') return JZ;
	if (c == 'L') return SV;
	if (c == 'J') return SZ;
	return size;
}
inline char charPovezave(const Cena& c) {
	if (c == SJ) return '|';
	if (c == VZ) return '-';
	if (c == JV) return 'F';
	if (c == JZ) return '7';
	if (c == SV) return 'L';
	if (c == SZ) return 'J';
	return 'x';
}

enum Smer {
	S,
	V,
	J,
	Z
};

enum PovezavaObstoj {
	OBSTAJA,
	NEOBSTAJA,
	NEZNANO
};


std::vector<std::string> preberiPodatke(const std::string& pot) {

	std::vector<std::string> resitev;
	
	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::string vrstica;

	while (podatki.peek() != EOF) {
		std::getline(podatki, vrstica);
		resitev.push_back(vrstica);
	}

	podatki.close();

	return resitev;
}


unsigned long long ovrednotiCas(std::vector<std::string> mikrocip) {

	unsigned long long resitev = 0;

	for (int y = 0; y < mikrocip.size(); y++)
		for (int x = 0; x < mikrocip[y].size(); x++)
			resitev += cenaPovezave(mikrocip[y][x]) * (1 + y + x * 1000) ;

	return resitev;
}

PovezavaObstoj preveriSosedo(const std::vector<std::string>& mikrocip, int x, int y, Smer smer) {

	if		(smer == S) y--;
	else if (smer == V) x++;
	else if (smer == J) y++;
	else if (smer == Z) x--;

	if (x < 0 || y < 0 || x >= mikrocip.front().size() || y >= mikrocip.size())
		return NEOBSTAJA;

	if (mikrocip[y][x] == '#')
		return NEOBSTAJA;

	if (mikrocip[y][x] == '.')
		return NEZNANO;

	if (smer == S) {
		if (cenaPovezave(mikrocip[y][x]) == SJ || cenaPovezave(mikrocip[y][x]) == JV || cenaPovezave(mikrocip[y][x]) == JZ)
			return OBSTAJA;
		else
			return NEOBSTAJA;
	}
	if (smer == V) {
		if (cenaPovezave(mikrocip[y][x]) == SZ || cenaPovezave(mikrocip[y][x]) == JZ || cenaPovezave(mikrocip[y][x]) == VZ)
			return OBSTAJA;
		else
			return NEOBSTAJA;
	}
	if (smer == J) {
		if (cenaPovezave(mikrocip[y][x]) == SJ || cenaPovezave(mikrocip[y][x]) == SV || cenaPovezave(mikrocip[y][x]) == SZ)
			return OBSTAJA;
		else
			return NEOBSTAJA;
	}
	if (smer == Z) {
		if (cenaPovezave(mikrocip[y][x]) == SV || cenaPovezave(mikrocip[y][x]) == JV || cenaPovezave(mikrocip[y][x]) == VZ)
			return OBSTAJA;
		else
			return NEOBSTAJA;
	}

	return NEZNANO;
}
char ovrednostiSeznamPovezav(const std::vector<std::pair<Smer, PovezavaObstoj>>& seznamPovezav) {

	std::set<Smer> seznamObstojajocih;
	std::set<Smer> seznamNeobstojajocih;
	
	for (const std::pair<Smer, PovezavaObstoj>& par : seznamPovezav) {
		if (par.second == OBSTAJA)
			seznamObstojajocih.insert(par.first);
		else if (par.second == NEOBSTAJA)
			seznamNeobstojajocih.insert(par.first);
	}

	if (seznamObstojajocih.size() == 2) {
		if (seznamObstojajocih.contains(S) && seznamObstojajocih.contains(J)) return charPovezave(SJ);
		if (seznamObstojajocih.contains(S) && seznamObstojajocih.contains(V)) return charPovezave(SV);
		if (seznamObstojajocih.contains(S) && seznamObstojajocih.contains(Z)) return charPovezave(SZ);
		if (seznamObstojajocih.contains(J) && seznamObstojajocih.contains(V)) return charPovezave(JV);
		if (seznamObstojajocih.contains(J) && seznamObstojajocih.contains(Z)) return charPovezave(JZ);
		if (seznamObstojajocih.contains(V) && seznamObstojajocih.contains(Z)) return charPovezave(VZ);
		std::cout << "NAPAKA - ovrednostiSeznamPovezav - 1\n";
	}
	if (seznamNeobstojajocih.size() == 2) {
		if (seznamNeobstojajocih.contains(S) && seznamNeobstojajocih.contains(J)) return charPovezave(VZ);
		if (seznamNeobstojajocih.contains(S) && seznamNeobstojajocih.contains(V)) return charPovezave(JZ);
		if (seznamNeobstojajocih.contains(S) && seznamNeobstojajocih.contains(Z)) return charPovezave(JV);
		if (seznamNeobstojajocih.contains(J) && seznamNeobstojajocih.contains(V)) return charPovezave(SZ);
		if (seznamNeobstojajocih.contains(J) && seznamNeobstojajocih.contains(Z)) return charPovezave(SV);
		if (seznamNeobstojajocih.contains(V) && seznamNeobstojajocih.contains(Z)) return charPovezave(SJ);
		std::cout << "NAPAKA - ovrednostiSeznamPovezav - 2\n";
	}

	return '.';
}

std::vector<std::string> popraviMikrocip(std::vector<std::string> mikrocip) {

	while (true) {

		bool spremembe = false;

		for (int y = 0; y < mikrocip.size(); y++)
			for (int x = 0; x < mikrocip[y].size(); x++) {

				if (mikrocip[y][x] != '.')
					continue;

				std::vector<std::pair<Smer, PovezavaObstoj>> seznamPovezav;

				for (const Smer& smer : { S,V,J,Z }) {
					seznamPovezav.push_back({ smer,preveriSosedo(mikrocip, x, y, smer) });
				}

				char zamenjava = ovrednostiSeznamPovezav(seznamPovezav);

				if (zamenjava != '.') {
					mikrocip[y][x] = zamenjava;
					spremembe = true;
				}
			}

		if (!spremembe)
			break;
	}

	//for (const std::string str : mikrocip) std::cout << str << '\n';

	return mikrocip;
}


int main() {

	std::vector<std::string> mikrocip = preberiPodatke("2026/9.txt");
	//for (const std::string str : mikrocip) std::cout << str << '\n';


	unsigned long long resitev1 = ovrednotiCas(popraviMikrocip(mikrocip));
	std::cout << "Proizvodnja mikrochipa bo trajala " << resitev1 << " mikrosekund.\n";


	return 0;
}
