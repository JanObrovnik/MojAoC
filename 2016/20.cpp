/*
	t = 49:03 min
	zelo lahko
	t = 4:49 min
	zelo lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>


std::vector<std::pair<unsigned int, unsigned int>> preberiPodatke(const std::string& pot) {

	std::vector<std::pair<unsigned int, unsigned int>> resitev;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::pair<unsigned int, unsigned int> par;

	while (podatki.peek() != EOF) {
		
		podatki >> par.first;
		podatki.ignore(1);
		podatki >> par.second;

		resitev.push_back(par);
	}

	podatki.close();

	return resitev;
}


void sestavi(std::vector<std::pair<unsigned int, unsigned int>>& seznamObmocji) {

	std::sort(seznamObmocji.begin(), seznamObmocji.end(), [](const std::pair<unsigned int, unsigned int>& par1, const std::pair<unsigned int, unsigned int>& par2) {
		if (par1.first != par2.first) return par1.first < par2.first;
		return par1.second < par2.second;
		});

	for (int i = 0; i < seznamObmocji.size() - 1; i++) {
		if (seznamObmocji[i + 1].first >= seznamObmocji[i].first && seznamObmocji[i + 1].first <= seznamObmocji[i].second) {
			std::pair<unsigned int, unsigned int> novPar{ std::min(seznamObmocji[i].first, seznamObmocji[i + 1].first),std::max(seznamObmocji[i].second, seznamObmocji[i + 1].second) };
			seznamObmocji.erase(seznamObmocji.begin() + i);
			seznamObmocji.erase(seznamObmocji.begin() + i);
			seznamObmocji.insert(seznamObmocji.begin() + i, novPar);
			i--;
		}
		else if (seznamObmocji[i].second + 1 == seznamObmocji[i + 1].first) {
			std::pair<unsigned int, unsigned int> novPar{ seznamObmocji[i].first,seznamObmocji[i + 1].second };
			seznamObmocji.erase(seznamObmocji.begin() + i);
			seznamObmocji.erase(seznamObmocji.begin() + i);
			seznamObmocji.insert(seznamObmocji.begin() + i, novPar);
			i--;
		}
	}

	//for (const std::pair<unsigned int, unsigned int>& par : seznamObmocji) {
	//	std::cout << par.first << " - " << par.second << '\n';
	//}
}

std::pair<unsigned int, unsigned int> razrezi(std::vector<std::pair<unsigned int, unsigned int>>& seznamBlackList, const unsigned int& maxVal) {

	sestavi(seznamBlackList);

	std::vector<std::pair<unsigned int, unsigned int>> seznamWhiteList;
	
	if (0 != seznamBlackList.front().first)
		seznamWhiteList.push_back({ 0,seznamBlackList.front().first - 1 });

	std::pair<unsigned int, unsigned int> parBlackListPredhodnji = seznamBlackList[0];

	for (int i = 1; i < seznamBlackList.size(); i++) {
		const std::pair<unsigned int, unsigned int>& parBlackListTrenutni = seznamBlackList[i];

		seznamWhiteList.push_back({ parBlackListPredhodnji.second + 1,parBlackListTrenutni.first - 1 });

		parBlackListPredhodnji = parBlackListTrenutni;
	}

	if (seznamBlackList.back().second != unsigned int(-1))
		seznamWhiteList.push_back({ seznamBlackList.back().second + 1,unsigned int(-1) });

	unsigned int resitev1 = seznamWhiteList.front().first;
	unsigned int resitev2 = 0;

	for (const std::pair<unsigned int, unsigned int>& parWhiteList : seznamWhiteList)
		resitev2 += parWhiteList.second - parWhiteList.first + 1;

	return { resitev1,resitev2 };
}


int main() {

	unsigned int maxVal = -1;
	std::vector<std::pair<unsigned int, unsigned int>> seznamBlackList = preberiPodatke("2016/20.txt");


	std::pair<unsigned int, unsigned int> resitev = razrezi(seznamBlackList, maxVal);

	std::cout << "Prvi pravilni IP je " << resitev.first << ".\n";
	std::cout << "Vseh pravilnih IP-jev je " << resitev.second << ".\n";


	return 0;
}
