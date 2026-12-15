/*
	t = 1:33:46 ur
	lahko
	t ~ 10 ur
	nekoliko tezko (vsem mi je)
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <queue>
#include <deque>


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
std::ostream& operator<<(std::ostream& os, const Smer& sm) {
	if		(sm == S) os << "S";
	else if (sm == V) os << "V";
	else if (sm == J) os << "J";
	else if (sm == Z) os << "Z";
	return os;
}

enum PovezavaObstoj {
	OBSTAJA,
	NEOBSTAJA,
	NEZNANO
};
std::ostream& operator<<(std::ostream& os, const PovezavaObstoj& po) {
	if		(po == OBSTAJA) os << "OBSTAJA";
	else if (po == NEOBSTAJA) os << "NEOBSTAJA";
	else if (po == NEZNANO) os << "NEZNANO";
	return os;
}

Cena smer_cena(Smer smer1, Smer smer2) {
	if (smer1 == S) {
		if (smer2 == V) return SV;
		if (smer2 == J) return SJ;
		if (smer2 == Z) return SZ;
	}
	if (smer1 == V) {
		if (smer2 == S) return SV;
		if (smer2 == J) return JV;
		if (smer2 == Z) return VZ;
	}
	if (smer1 == J) {
		if (smer2 == V) return JV;
		if (smer2 == S) return SJ;
		if (smer2 == Z) return JZ;
	}
	if (smer1 == Z) {
		if (smer2 == V) return VZ;
		if (smer2 == J) return JZ;
		if (smer2 == S) return SZ;
	}

	std::cout << "NAPAKA - smer_cena: " << smer1 << ',' << smer2 << '\n';
	return size;
}
Smer obratnaSmer(const Smer& smer) {
	if (smer == S || smer == V) return Smer(smer + 2);
	if (smer == J || smer == Z) return Smer(smer - 2);
}

class Elektron {
public:
	Smer usmeritev;
	int x, y;

	Elektron() : x(0), y(0), usmeritev(V) {}
	Elektron(int x, int y) : x(x), y(y), usmeritev(V) {}

	void potuj() {
		if (usmeritev == S) y--;
		else if (usmeritev == V) x++;
		else if (usmeritev == J) y++;
		else if (usmeritev == Z) x--;
	}
	void obrni(const char& c) {
		Cena povezava = cenaPovezave(c);
		if (usmeritev == S) {
			if (povezava == SJ) usmeritev = S;
			else if (povezava == JV) usmeritev = V;
			else if (povezava == JZ) usmeritev = Z;
		}
		else if (usmeritev == V) {
			if (povezava == VZ) usmeritev = V;
			else if (povezava == SZ) usmeritev = S;
			else if (povezava == JZ) usmeritev = J;
		}
		else if (usmeritev == J) {
			if (povezava == SJ) usmeritev = J;
			else if (povezava == SV) usmeritev = V;
			else if (povezava == SZ) usmeritev = Z;
		}
		else if (usmeritev == Z) {
			if (povezava == VZ) usmeritev = Z;
			else if (povezava == SV) usmeritev = S;
			else if (povezava == JV) usmeritev = J;
		}
	}
};
bool operator==(const Elektron& el1, const Elektron& el2) {
	return el1.x == el2.x && el1.y == el2.y;
}
bool operator<(const Elektron& el1, const Elektron& el2) {
	if (el1.x != el2.x) return el1.x < el2.x;
	return el1.y < el2.y;
}
std::ostream& operator<<(std::ostream& os, const Elektron& el) {
	return os << el.x << ',' << el.y << '(' << el.usmeritev << ')';
}

class SeznamElektronov {
public:
	std::vector<Elektron> izhod;
	std::set<Elektron> seznam;

	SeznamElektronov() : izhod({}), seznam({}) {}

	void dodaj(const Elektron& key) {
		seznam.insert(key);
	}
	bool vsebuje(const Elektron& key) const {
		return seznam.contains(key);
	}
};


void printBold(const std::vector<std::string>& mikrocip, const std::vector<SeznamElektronov>& seznamEl, int index) {

	int steviloNeznanih = 0;

	for (int y = 0; y < mikrocip.size(); y++) {
		for (int x = 0; x < mikrocip[y].size(); x++) {

			steviloNeznanih += (mikrocip[y][x] == '.');

			if (seznamEl[index].vsebuje(Elektron(x, y))) {
				std::cout << "\033[1m" << mikrocip[y][x] << "\033[0m";
			}
			else {
				std::cout << mikrocip[y][x];
			}
		}
		std::cout << '\n';
	}
	std::cout << "steviloNeznanih: " << steviloNeznanih << '\n';
}
void printBold(const std::vector<std::string>& mikrocip) {

	for (const std::string str : mikrocip)
		std::cout << str << '\n';
}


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
char ovrednostiSeznamPovezav1(const std::vector<std::pair<Smer, PovezavaObstoj>>& seznamPovezav) {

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

				char zamenjava = ovrednostiSeznamPovezav1(seznamPovezav);

				if (zamenjava != '.') {
					mikrocip[y][x] = zamenjava;
					spremembe = true;
				}
			}

		if (!spremembe)
			break;
	}

	//printBold(mikrocip);

	return mikrocip;
}


std::vector<char> ovrednostiSeznamPovezav2(const std::vector<std::string>& mikrocip, const Elektron& elektron) {

	std::vector<char> resitev = {};

	for (const Smer& smer : { S,V,J,Z }) {
		
		if (smer == obratnaSmer(elektron.usmeritev))
			continue;

		const PovezavaObstoj povezava = preveriSosedo(mikrocip, elektron.x, elektron.y, smer);

		if (povezava == OBSTAJA)
			return { charPovezave(smer_cena(obratnaSmer(elektron.usmeritev), smer)) };

		if (povezava == NEZNANO)
			resitev.push_back(charPovezave(smer_cena(obratnaSmer(elektron.usmeritev), smer)));
	}

	return resitev;
}


void vrniSe(Elektron& elektron, std::vector<std::pair<Elektron, std::vector<char>>>& zgodovinaPotovanja, int& steviloObiskanih, std::vector<std::string>& mikrocip, const std::vector<std::string>& kopija) {

	while (zgodovinaPotovanja.back().second.empty()) {
		const int& x = zgodovinaPotovanja.back().first.x;
		const int& y = zgodovinaPotovanja.back().first.y;
		mikrocip[y][x] = kopija[y][x];
		zgodovinaPotovanja.pop_back();
		steviloObiskanih--;
	}

	elektron = zgodovinaPotovanja.back().first;

	mikrocip[elektron.y][elektron.x] = zgodovinaPotovanja.back().second.back();
	zgodovinaPotovanja.back().second.pop_back();

	elektron.obrni(mikrocip[elektron.y][elektron.x]);

	steviloObiskanih--;
}

std::vector<std::string> dodatnoPopraviMikrocip1(std::vector<std::string> mikrocip) {
	
	//printBold(mikrocip);

	std::vector<std::string> kopija = mikrocip;

	int steviloPotrebnihPovezav = 0;
	for (const std::string str : mikrocip)
		for (const char& c : str)
			if (c != '#')
				steviloPotrebnihPovezav++;

	std::vector<std::pair<Elektron, std::vector<char>>> zgodovinaPotovanja;
	int steviloObiskanih = 0;
	
	Elektron zacetek;
	while (mikrocip[zacetek.y][zacetek.x] == '#')
		zacetek.x++;

	Elektron elektron = zacetek;


	while (true) {

		if (steviloObiskanih > steviloPotrebnihPovezav*2) {
			for (const std::pair<Elektron, std::vector<char>>& par : zgodovinaPotovanja)
				std::cout << par.first << '\n';
			break;
		}

		steviloObiskanih++;

		elektron.potuj();
		if (elektron == zacetek) {
			if (steviloObiskanih == steviloPotrebnihPovezav) {
				break;
			}
			else {
				vrniSe(elektron, zgodovinaPotovanja, steviloObiskanih, mikrocip, kopija);
				continue;
			}
		}


		if (mikrocip[elektron.y][elektron.x] == '.') {

			std::vector<char> seznamPovezav = ovrednostiSeznamPovezav2(mikrocip, elektron);
			if (seznamPovezav.empty()) {
				vrniSe(elektron, zgodovinaPotovanja, steviloObiskanih, mikrocip, kopija);
				continue;
			}
			else {
				mikrocip[elektron.y][elektron.x] = seznamPovezav.back();
				seznamPovezav.pop_back();
			}

			zgodovinaPotovanja.push_back({ elektron, seznamPovezav });
			elektron.obrni(mikrocip[elektron.y][elektron.x]);
		}
		else {

			zgodovinaPotovanja.push_back({ elektron, {} });
			elektron.obrni(mikrocip[elektron.y][elektron.x]);
		}
	}

	//printBold(mikrocip);

	return mikrocip;
}


void zdruziNeznane(const std::vector<std::string>& mikrocip, int x, int y, std::vector<SeznamElektronov>& seznamNeznanih) {

	seznamNeznanih.push_back(SeznamElektronov());
	SeznamElektronov& ref = seznamNeznanih.back();
	
	std::queue<Elektron> seznamPrihodnjih;
	seznamPrihodnjih.push(Elektron(x, y));
		
	ref.dodaj(seznamPrihodnjih.back());
	
	while (!seznamPrihodnjih.empty()) {
	
		const Elektron& tekoca = seznamPrihodnjih.front();
	
		for (const Smer& smer : { S,V,J,Z }) {
	
			Elektron nova = tekoca;
	
			if		(smer == S) nova.y--;
			else if (smer == V) nova.x++;
			else if (smer == J) nova.y++;
			else if (smer == Z) nova.x--;
	
			if (!ref.vsebuje(nova) && nova.y >= 0 && nova.y < mikrocip.size() && nova.x >= 0 && nova.x < mikrocip[y].size() && mikrocip[nova.y][nova.x] == '.') {
				seznamPrihodnjih.push(nova);
				ref.dodaj(nova);
			}
		}
	
		seznamPrihodnjih.pop();
	}
}
void zdruziZnane(const std::vector<std::string>& mikrocip, int x, int y, std::vector<SeznamElektronov>& seznamZnanih) {

	seznamZnanih.push_back(SeznamElektronov());
	SeznamElektronov& ref = seznamZnanih.back();
	
	std::queue<Elektron> seznamPrihodnjih;
	seznamPrihodnjih.push(Elektron(x, y));
	
	while (!seznamPrihodnjih.empty()) {
	
		const Elektron& tekoca = seznamPrihodnjih.front();
		
		ref.dodaj(tekoca);
	
		std::pair<Elektron, Elektron> sosedi;
	
		if (mikrocip[tekoca.y][tekoca.x] == '|') {
			sosedi.first = Elektron(tekoca.x, tekoca.y - 1);
			sosedi.second = Elektron(tekoca.x, tekoca.y + 1);
		}
		else if (mikrocip[tekoca.y][tekoca.x] == '-') {
			sosedi.first = Elektron(tekoca.x - 1, tekoca.y);
			sosedi.second = Elektron(tekoca.x + 1, tekoca.y);
		}
		else if (mikrocip[tekoca.y][tekoca.x] == 'J') {
			sosedi.first = Elektron(tekoca.x - 1, tekoca.y);
			sosedi.second = Elektron(tekoca.x, tekoca.y - 1);
		}
		else if (mikrocip[tekoca.y][tekoca.x] == 'L') {
			sosedi.first = Elektron(tekoca.x + 1, tekoca.y);
			sosedi.second = Elektron(tekoca.x, tekoca.y - 1);
		}
		else if (mikrocip[tekoca.y][tekoca.x] == 'F') {
			sosedi.first = Elektron(tekoca.x + 1, tekoca.y);
			sosedi.second = Elektron(tekoca.x, tekoca.y + 1);
		}
		else if (mikrocip[tekoca.y][tekoca.x] == '7') {
			sosedi.first = Elektron(tekoca.x - 1, tekoca.y);
			sosedi.second = Elektron(tekoca.x, tekoca.y + 1);
		}
		
		if (mikrocip[sosedi.first.y][sosedi.first.x] == '.') {
			ref.izhod.push_back(sosedi.first);
		}
		else if (!ref.vsebuje(sosedi.first)) {
			seznamPrihodnjih.push(sosedi.first);
		}
		if (mikrocip[sosedi.second.y][sosedi.second.x] == '.') {
			ref.izhod.push_back(sosedi.second);
		}
		else if (!ref.vsebuje(sosedi.second)) {
			seznamPrihodnjih.push(sosedi.second);
		}
	
		seznamPrihodnjih.pop();
	}
}

PovezavaObstoj preveriSosedo3(const std::vector<std::string>& mikrocip, Elektron el, Smer smer, const Elektron& soseda) {

	int& x = el.x;
	int& y = el.y;
	
	if		(smer == S) y--;
	else if (smer == V) x++;
	else if (smer == J) y++;
	else if (smer == Z) x--;

	if (x < 0 || y < 0 || x >= mikrocip.front().size() || y >= mikrocip.size())
		return NEOBSTAJA;

	if (mikrocip[y][x] == '#')
		return NEOBSTAJA;

	if (el == soseda)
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

std::vector<std::string> dodatnoPopraviMikrocip2(std::vector<std::string> mikrocip) {
	
	std::vector<SeznamElektronov> seznamNeznanih;
	std::vector<SeznamElektronov> seznamZnanih;
	
	for (int y = 0; y < mikrocip.size(); y++)
		for (int x = 0; x < mikrocip[y].size(); x++) {
			
			if (mikrocip[y][x] == '.') {
				bool obstaja = false;
				for (const SeznamElektronov& sez : seznamNeznanih)
					if (sez.vsebuje(Elektron(x, y))) {
						obstaja = true;
						break;
					}
				if (!obstaja)
					zdruziNeznane(mikrocip, x, y, seznamNeznanih);
			}
			else if (mikrocip[y][x] != '#') {
				bool obstaja = false;
				for (const SeznamElektronov& sez : seznamZnanih)
					if (sez.vsebuje(Elektron(x, y))) {
						obstaja = true;
						break;
					}
				if (!obstaja)
					zdruziZnane(mikrocip, x, y, seznamZnanih);
			}
		}


	for (const SeznamElektronov& se : seznamZnanih) {

		std::vector<std::pair<Smer, PovezavaObstoj>> seznamPovezav;

		for (const Smer& smer : { S,V,J,Z })
			seznamPovezav.push_back({ smer,preveriSosedo3(mikrocip, se.izhod.front(), smer, se.izhod.back())});
		mikrocip[se.izhod.front().y][se.izhod.front().x] = ovrednostiSeznamPovezav1(seznamPovezav);

		seznamPovezav.clear();

		for (const Smer& smer : { S,V,J,Z })
			seznamPovezav.push_back({ smer,preveriSosedo3(mikrocip, se.izhod.back(), smer, se.izhod.front()) });
		mikrocip[se.izhod.back().y][se.izhod.back().x] = ovrednostiSeznamPovezav1(seznamPovezav);
	}

	return mikrocip;
}


int prestejNeznane(const std::vector<std::string>& mikrocip) {
	int resitev = 0;
	for (const std::string& str : mikrocip)
		for (const char& c : str)
			resitev += (c == '.');
	return resitev;
}
unsigned long long simuliraj(std::vector<std::string> mikrocip) {

	//printBold(mikrocip);

	int steviloNeznanih = prestejNeznane(mikrocip);

	while (true) {

		mikrocip = popraviMikrocip(mikrocip);

		int novoSteviloNeznanih = prestejNeznane(mikrocip);
		if (novoSteviloNeznanih == steviloNeznanih)
			break;
		steviloNeznanih = novoSteviloNeznanih;

		mikrocip = dodatnoPopraviMikrocip2(mikrocip);

		novoSteviloNeznanih = prestejNeznane(mikrocip);
		if (novoSteviloNeznanih == steviloNeznanih)
			break;
		steviloNeznanih = novoSteviloNeznanih;
	}

	mikrocip = dodatnoPopraviMikrocip1(mikrocip);

	//printBold(mikrocip);

	return ovrednotiCas(mikrocip);
}


int main() {

	std::vector<std::string> mikrocip = preberiPodatke("2026/9.txt");
	//printBold(mikrocip);


	unsigned long long resitev1 = ovrednotiCas(popraviMikrocip(mikrocip));
	std::cout << "Proizvodnja mikrochipa bo trajala " << resitev1 << " mikrosekund.\n";

	unsigned long long resitev2 = simuliraj(mikrocip);
	std::cout << "Proizvodnja mikrochipa bo trajala " << resitev2 << " mikrosekund.\n";


	return 0;
}
