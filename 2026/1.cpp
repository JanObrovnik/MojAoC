/*
	t = 9:10 min
	precej lahko
	t ~ 8 min
	precej lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <algorithm>


std::pair<long long, long long> preberiPodatke(const std::string& pot) {

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return { -1,-1 };
	}

	std::map<int, int> seznamID;
	int vrednost;

	while (podatki.peek() != EOF) {
		podatki >> vrednost;
		seznamID[vrednost]++;
	}

	podatki.close();

	unsigned int max0 = 0, max1 = 0, max2 = 0;
	int valMax0 = 0, valMax1 = 0, valMax2 = 0;
	unsigned int min0 = -1, min1 = -1, min2 = -1;
	int valMin0 = 0, valMin1 = 0, valMin2 = 0;

	for (auto par : seznamID) {
		
		if (par.second > max2) {
			max2 = par.second;
			valMax2 = par.first;
			if (max2 > max1) {
				std::swap(max2, max1);
				std::swap(valMax2, valMax1);
				if (max1 > max0) {
					std::swap(max1, max0);
					std::swap(valMax1, valMax0);
				}
			}
		}
		
		if (par.second < min2) {
			min2 = par.second;
			valMin2 = par.first;
			if (min2 < min1) {
				std::swap(min2, min1);
				std::swap(valMin2, valMin1);
				if (min1 < min0) {
					std::swap(min1, min0);
					std::swap(valMin1, valMin0);
				}
			}
		}
	}

	return { valMax0 * valMax1 * valMax2,valMin0 * valMin1 * valMin2 };
}


int main() {

	std::pair<long long, long long> resitev = preberiPodatke("2026/1.txt");
	
	std::cout << "Najpogostejse so " << resitev.first << ".\n";
	std::cout << "Najredkejse so " << resitev.second << ".\n";


	return 0;
}
