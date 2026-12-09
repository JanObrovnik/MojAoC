/*
	t = 44:09 min
	neverjetno lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <string_view>


void preberiPodatke(const std::string& pot, std::string& seed, int& zacetek, int& dolzina) {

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


void razsiriGeslo(std::string& geslo, int koncnaDolzina) {

	int i = 1;

	while (geslo.size() < koncnaDolzina) {

		std::string_view sv = std::string_view(geslo).substr(i - 1, i);

		geslo += std::string(sv.rbegin(), sv.rend());

		i++;
	}
}

std::string odcitajGeslo(const std::string& seed, const int& zacetek, const int& dolzina) {

	std::string geslo = seed;

	razsiriGeslo(geslo, zacetek + dolzina);

	return geslo.substr(zacetek - 1, dolzina);
}


int main() {

	std::string seed;
	int zacetek, dolzina;

	preberiPodatke("2026/8.txt", seed, zacetek, dolzina);
	//std::cout << seed << " | " << zacetek << " | " << dolzina << '\n';


	std::string resitev1 = odcitajGeslo(seed, zacetek, dolzina);
	std::cout << "Geslo je " << resitev1 << ".\n";


	return 0;
}
