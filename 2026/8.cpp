/*
	t = 44:09 min
	neverjetno lahko
	t = 2:57:12 ur
	srednja tezavnost
*/

#include <iostream>
#include <fstream>
#include <string>
#include <string_view>


void preberiPodatke(const std::string& pot, std::string& seed, unsigned long long& zacetek, unsigned long long& dolzina) {

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return;
	}

	podatki.ignore(6);
	podatki >> seed;

	podatki.ignore(17);
	podatki >> zacetek;

	podatki.ignore(18);
	podatki >> dolzina;

	podatki.close();

	return;
}


void razsiriGeslo(std::string& geslo, const unsigned long long koncnaDolzina) {

	int i = 1;

	while (geslo.size() < koncnaDolzina) {

		std::string_view sv = std::string_view(geslo).substr(i - 1, i);

		geslo += std::string(sv.rbegin(), sv.rend());

		i++;
	}
}

std::string odcitajGeslo(const std::string& seed, const unsigned long long& zacetek, const unsigned long long& dolzina) {

	std::string geslo = seed;

	razsiriGeslo(geslo, zacetek + dolzina);

	return geslo.substr(zacetek - 1, dolzina);
}


inline unsigned long long dolzinaZaporedja(const unsigned long long& max) {

	unsigned long long resitev = (1 + max) * max / 2;

	return resitev;
}
inline std::pair<unsigned long long, unsigned long long> mestoVKorakVmesni(const unsigned long long& dolzina) {

	float korak = (-1. + sqrt(1. - 4. * -2. * dolzina)) / 2.;
	
	unsigned long long resitev1 = floorf(korak);
	unsigned long long resitev2 = dolzina - dolzinaZaporedja(resitev1);

	return { resitev1,resitev2 };
}
inline unsigned long long mestoVKorak(const unsigned long long& dolzina) {

	std::pair<unsigned long long, unsigned long long> resitev = mestoVKorakVmesni(dolzina);

	return resitev.first + resitev.first - resitev.second;
}

std::string odcitajGesloOptimizirano(const std::string& seed, const unsigned long long& zacetek, const unsigned long long& dolzina) {

	std::string geslo = "";

	for (int i = 0; i < dolzina; i++) {

		unsigned long long mestoPredhodnje = mestoVKorak(zacetek + i - seed.size() - 1);

		while (mestoPredhodnje >= seed.size())
			mestoPredhodnje = mestoVKorak(mestoPredhodnje - seed.size());

		geslo.push_back(seed[mestoPredhodnje]);
	}

	return geslo;
}


int main() {

	unsigned long long dodatek = 100'000'000'000'000;

	std::string seed;
	unsigned long long zacetek, dolzina;

	preberiPodatke("2026/8.txt", seed, zacetek, dolzina);
	//std::cout << seed << " | " << zacetek << " | " << dolzina << '\n';


	std::string resitev1 = odcitajGeslo(seed, zacetek, dolzina);
	std::cout << "Geslo 1 je " << resitev1 << ".\n";

	std::string resitev2 = odcitajGesloOptimizirano(seed, zacetek + dodatek, dolzina);
	std::cout << "Geslo 2 je " << resitev2 << ".\n";


	return 0;
}
