/*
	t = 25:43 min
	neverjetno lahko
	t = 15:00 min
	neverjetno lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>


std::string preberiPodatke(const std::string& pot) {

	std::string resitev;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	podatki >> resitev;

	podatki.close();

	return resitev;
}


char ovrednoti(const std::string& predhodnja) {

	if (predhodnja[0] == '^' && predhodnja[1] == '^' && predhodnja[2] == '.') return '^';
	if (predhodnja[0] == '.' && predhodnja[1] == '^' && predhodnja[2] == '^') return '^';
	if (predhodnja[0] == '^' && predhodnja[1] == '.' && predhodnja[2] == '.') return '^';
	if (predhodnja[0] == '.' && predhodnja[1] == '.' && predhodnja[2] == '^') return '^';
	return '.';
}

std::vector<std::string> razsiriPasti(const std::string& prvaVrstica, const int& stRazresitve) {

	std::vector<std::string> resitev;
	resitev.push_back(prvaVrstica);

	for (int i = 0; i < stRazresitve - 1; i++) {

		resitev.push_back("");

		for (int i = 0; i < prvaVrstica.size(); i++) {

			std::string predhodnja = "";

			for (int di : { -1, 0, 1 }) {

				di += i;

				if (di == -1 || di == prvaVrstica.size()) {
					predhodnja.push_back('.');
				}
				else {
					predhodnja.push_back(resitev[resitev.size() - 2][di]);
				}
			}

			resitev.back().push_back(ovrednoti(predhodnja));
		}
	}

	return resitev;
}

int prestejProstih(const std::vector<std::string>& tabelaPasti) {

	int resitev = 0;

	for (const std::string& vrstica : tabelaPasti)
		for (const char& c : vrstica)
			resitev += c == '.';

	return resitev;
}


int prestejProstih(const std::string& vrsticaPasti) {

	int resitev = 0;

	for (const char& c : vrsticaPasti)
		resitev += c == '.';

	return resitev;
}

int sprotnoStetje(const std::string& prvaVrstica, const int& stRazresitve) {

	int resitev = 0;

	resitev += prestejProstih(prvaVrstica);

	std::string vrstica1 = prvaVrstica;
	std::string vrstica2 = "";

	for (int i = 0; i < stRazresitve - 1; i++) {

		//if (i % 10000 == 0) std::cout << i << '/' << stRazresitve << '\n';

		for (int i = 0; i < prvaVrstica.size(); i++) {

			std::string predhodnja = "";

			for (int di : { -1, 0, 1 }) {

				di += i;

				if (di == -1 || di == prvaVrstica.size()) {
					predhodnja.push_back('.');
				}
				else {
					predhodnja.push_back(vrstica1[di]);
				}
			}

			vrstica2.push_back(ovrednoti(predhodnja));
		}

		resitev += prestejProstih(vrstica2);

		vrstica1 = vrstica2;
		vrstica2.clear();
	}

	return resitev;
}


void printPasti(const std::vector<std::string>& tabelaPasti) {
	for (const std::string& vrstica : tabelaPasti)
		std::cout << vrstica << '\n';
}

int main() {

	std::string prvaVrsticaPasti = preberiPodatke("2016/18.txt");


	int steviloVrstic1 = 40;
	int resitev1 = prestejProstih(razsiriPasti(prvaVrsticaPasti, steviloVrstic1));
	std::cout << "Prostih plosc je " << resitev1 << " v " << steviloVrstic1 << " vrsticah.\n";

	int steviloVrstic2 = 400000;
	int resitev2 = sprotnoStetje(prvaVrsticaPasti, steviloVrstic2);
	std::cout << "Prostih plosc je " << resitev2 << " v " << steviloVrstic2 << " vrsticah.\n";


	return 0;
}
