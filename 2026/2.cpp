/*
	t = 16:59 min
	zelo lahko
	t = 30:13 min
	zelo lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <map>


int preberiPodatke1(const std::string& pot) {

	int resitev = 0;
	
	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	static std::map<char, int> mestoBarve;
	mestoBarve['r'] = 0;
	mestoBarve['o'] = 1;
	mestoBarve['y'] = 2;
	mestoBarve['g'] = 3;
	mestoBarve['b'] = 4;
	mestoBarve['v'] = 5;

	char trenutna = 'r';
	char nova;

	int steviloCiklov = 0;

	while (podatki.peek() != EOF) {

		podatki >> nova;

		if (mestoBarve[nova] <= mestoBarve[trenutna])
			steviloCiklov++;

		trenutna = nova;
	}

	podatki.close();

	resitev = steviloCiklov * mestoBarve.size() + mestoBarve[trenutna];

	return resitev;
}


int najdiDolzino(const char& barva1, const char& barva2) {
	
	static std::map<char, int> mestoBarve;
	mestoBarve['r'] = 0;
	mestoBarve['o'] = 1;
	mestoBarve['y'] = 2;
	mestoBarve['g'] = 3;
	mestoBarve['b'] = 4;
	mestoBarve['v'] = 5;

	if (barva1 == barva2)
		return mestoBarve.size();
	if (mestoBarve[barva2] > mestoBarve[barva1])
		return mestoBarve[barva2] - mestoBarve[barva1];
	if (mestoBarve[barva2] < mestoBarve[barva1])
		return mestoBarve.size() - (mestoBarve[barva1] - mestoBarve[barva2]);
}

int preberiPodatke2(const std::string& pot) {

	int resitev = 0;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::string vrstniRed = "roygbv";

	std::map<char, int> steviloBarv;

	char trenutna = 'r';
	char c;

	int steviloCiklov = 0;

	while (podatki.peek() != EOF) {
		podatki >> c;
		steviloBarv[c]++;
	}

	podatki.close();

	while (!steviloBarv.empty()) {
		resitev += steviloBarv[trenutna] * 6;
		steviloBarv.erase(trenutna);
		for (auto itr = vrstniRed.rbegin(); itr != vrstniRed.rend(); itr++)
			if (steviloBarv.contains(*itr)) {
				resitev += najdiDolzino(trenutna, *itr);
				trenutna = *itr;
				steviloBarv[trenutna]--;
				break;
			}
	}

	return resitev;
}


int main() {

	int resitev1 = preberiPodatke1("2026/2.txt");
	std::cout << "Potujemo " << resitev1 << " korakov dalec.\n";

	int resitev2 = preberiPodatke2("2026/2.txt");
	std::cout << "Najdalsa pot je " << resitev2 << " korakov.\n";


	return 0;
}
