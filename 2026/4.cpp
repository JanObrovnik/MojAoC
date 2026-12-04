/*
	t = 4:02:11 ur
	nekoliko tezko
	t = 33:48 min
	lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>


inline void okrajsajBarkodo(std::string& barkoda) {
	
	std::string::iterator itZacetek = barkoda.end();
	std::string::iterator itKonec = barkoda.end();

	for (std::string::iterator it = barkoda.begin(); it != barkoda.end(); it++) {
		if (*it != '?') {
			if (itZacetek == barkoda.end())
				itZacetek = it;
			itKonec = it;
		}
	}

	if (itZacetek == barkoda.end()) {
		barkoda = "";
		return;
	}

	itKonec++;

	barkoda = std::string(itZacetek, itKonec);
}
inline std::set<char> narediSetBarkode(const std::string& barkoda) {

	std::set<char> resitev;

	for (const char& c : barkoda)
		if (c >= 'a' && c <= 'z')
			resitev.insert(c);

	return resitev;
}
inline int prestejNeznanke(const std::string& barkoda) {
	
	int resitev = 0;

	for (const char& c : barkoda)
		if (c == '?')
			resitev++;

	return resitev;
}

bool preveriPravilnost(const std::string& barkoda, const std::string& subsect) {

	for (int i = 0; i < barkoda.size(); i++)
		if (barkoda[i] != subsect[i % subsect.size()])
			return false;

	return true;
}
int minimalnaCena(const std::string& barkoda, const std::set<char>& setBarkode, const int& maxVelikost) {

	int dolzinaSubsecta = setBarkode.size();
	std::string subsect(barkoda.begin(), barkoda.begin() + dolzinaSubsecta);

	while (dolzinaSubsecta <= maxVelikost) {

		if (preveriPravilnost(barkoda, subsect))
			return dolzinaSubsecta;

		subsect.push_back(barkoda[dolzinaSubsecta]);
		dolzinaSubsecta++;
	}

	return barkoda.size();
}

void nadaljuj(std::string& neznane, const std::string& vecBarkode) {
	for (int i = 0; i < neznane.size(); i++) {
		char& c = neznane[i];
		int mesto = vecBarkode.find(c);
		if (mesto == vecBarkode.size() - 1) {
			c = vecBarkode.front();
		}
		else {
			c = vecBarkode[mesto + 1];
			return;
		}
	}
}

int preveriVseKombinacije(const std::string& barkoda, const std::set<char>& setBarkode, const int& stNeznank) {

	int resitev = barkoda.size() + 1;

	if (setBarkode.empty())
		return 1;
	if (setBarkode.size() == 1)
		return 1;
	if (barkoda.size() == setBarkode.size())
		return barkoda.size();
	if (stNeznank == 0)
		return minimalnaCena(barkoda, setBarkode, barkoda.size());

	std::string vecBarkode(setBarkode.begin(), setBarkode.end());

	std::string neznane(stNeznank, vecBarkode.front());
	const std::string zadnja(stNeznank, vecBarkode.back());

	std::string novaBarkoda;

	while (neznane != zadnja) {

		novaBarkoda.clear();
		novaBarkoda.reserve(barkoda.size());

		int j = 0;
		for (int i = 0; i < barkoda.size(); i++) {
			novaBarkoda.push_back(barkoda[i] == '?' ? neznane[j++] : barkoda[i]);
		}

		int novaMin = minimalnaCena(novaBarkoda, setBarkode, resitev);
		if (novaMin < resitev)
			resitev = novaMin;

		nadaljuj(neznane, vecBarkode);
	}

	novaBarkoda.clear();
	novaBarkoda.reserve(barkoda.size());

	int j = 0;
	for (int i = 0; i < barkoda.size(); i++) {
		novaBarkoda.push_back(barkoda[i] == '?' ? neznane[j++] : barkoda[i]);
	}

	int novaMin = minimalnaCena(novaBarkoda, setBarkode, resitev);
	if (novaMin < resitev)
		resitev = novaMin;

	return resitev;
}

int preberiPodatke1(const std::string& pot) {

	int resitev = 0;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::string barkoda;

	while (podatki.peek() != EOF) {

		std::getline(podatki, barkoda);
		
		std::set<char> setBarkode = narediSetBarkode(barkoda);
		int stNeznank = prestejNeznanke(barkoda);
		
		resitev += preveriVseKombinacije(barkoda, setBarkode, stNeznank);
	}

	podatki.close();

	return resitev;
}


bool ponavljanje(const std::string& barkoda, const int& cena) {
	
	std::vector<char> porazdelitev(cena);

	for (int i = 0; i < cena; i++) {
		const char& barva = barkoda[i];
		porazdelitev[i] = barva;
	}

	for (int i = cena; i < barkoda.size(); i++) {
		const char& barva = barkoda[i];

		if (barva == '?')
			continue;

		if (porazdelitev[i % cena] == '?') {
			porazdelitev[i % cena] = barva;
			continue;
		}

		if (porazdelitev[i % cena] != barva)
			return false;
	}

	return true;
}

int inkrementalnoGeneriranjeBarkode(const std::string& barkoda) {

	int cena = 1;

	while (!ponavljanje(barkoda, ++cena));

	return cena;
}

int preberiPodatke2(const std::string& pot) {

	int resitev = 0;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::string celotnaBarkoda, barkoda;

	while (podatki.peek() != EOF) {

		std::getline(podatki, barkoda);

		celotnaBarkoda += barkoda;
	}

	podatki.close();

	resitev = inkrementalnoGeneriranjeBarkode(celotnaBarkoda);

	return resitev;
}


int main() {

	int resitev1 = preberiPodatke1("2026/4.txt");
	std::cout << "Cena vseh barkod je " << resitev1 << ".\n";

	int resitev2 = preberiPodatke2("2026/4.txt");
	std::cout << "Cena skupne barkod je " << resitev2 << ".\n";


	return 0;
}
