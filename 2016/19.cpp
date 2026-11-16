/*
	t = 29:54 min
	zelo lahko (The Josephus Problem) (zelo mi je vsec)
	t = 1:19:08 ur
	lahko (zelo mi je vsec)
*/

#include <iostream>
#include <fstream>
#include <string>
#include <bitset>


int preberiPodatke(const std::string& pot) {

	int resitev = -1;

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


int najdiZadnjega1(const int& steviloSkratov) {

	std::bitset<32> steviloSkratovBin = steviloSkratov * 2 + 1;

	for (int i = 31; i >= 0; i--)
		if (steviloSkratovBin[i]) {
			steviloSkratovBin.flip(i);
			return steviloSkratovBin.to_ulong();
		}

	return -1;
}

int najdiZadnjega2(const int& steviloSkratov) {

	int potenca = 1;

	while (pow(3, potenca) < steviloSkratov)
		potenca++;
	potenca--;

	if (steviloSkratov <= 2 * pow(3, potenca))
		return steviloSkratov - pow(3, potenca);
	else
		return pow(3, potenca) + (steviloSkratov - 2 * pow(3, potenca)) * 2;

	return -1;
}


int main() {

	int steviloSkratov = preberiPodatke("2016/19.txt");


	int resitev1 = najdiZadnjega1(steviloSkratov);
	std::cout << "Zadnji skrat po prvem pravilu je " << resitev1 << ".\n";

	int resitev2 = najdiZadnjega2(steviloSkratov);
	std::cout << "Zadnji skrat po drugem pravilu je " << resitev2 << ".\n";


	return 0;
}
