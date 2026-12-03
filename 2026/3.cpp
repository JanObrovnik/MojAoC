/*
	t = 27:20 min
	zelo lahko
	t = 29:12 min
	nekoliko lahko
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>


std::vector<std::string> preberiPodatke(const std::string& pot) {
	
	std::vector<std::string> resitev;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	while (podatki.peek() != EOF) {
		resitev.push_back("");
		std::getline(podatki, resitev.back());
	}

	podatki.close();

	return resitev;
}


std::vector<int> isciDesno(const std::vector<std::string>& gozd, const int& x1, const int& y1) {

	std::vector<int> resitev;

	for (int x2 = x1 + 1; x2 < gozd.size(); x2++)
		if (gozd[y1][x2] == '#')
			resitev.push_back(x2 - x1);

	return resitev;
}

bool isciDol(const std::vector<std::string>& gozd, const int& x1, const int& y1, const int& zamik) {
	if (y1 + zamik >= gozd.size())
		return false;
	return gozd[y1 + zamik][x1] == '#' && gozd[y1 + zamik][x1 + zamik] == '#';
}

int isciKvadrateKvadratno(const std::vector<std::string>& gozd) {

	int resitev = 0;

	for (int y1 = 0; y1 < gozd.size() - 1; y1++) {
		for (int x1 = 0; x1 < gozd.size() - 1; x1++) {
			if (gozd[y1][x1] == '#') {
				
				std::vector<int> seznamDesnih = isciDesno(gozd, x1, y1);

				for (const int& zamik : seznamDesnih) {

					resitev += isciDol(gozd, x1, y1, zamik);
				}
			}
		}
	}

	return resitev;
}


std::vector<std::pair<int, int>> isciDesnoSpodaj(const std::vector<std::string>& gozd, const int& x1, const int& y1) {

	std::vector<std::pair<int, int>> resitev;

	for (int y2 = y1 + 1; y2 < gozd.size() - 1; y2++) {
		for (int x2 = x1 + 1; x2 < gozd.size(); x2++) {
			if (gozd[y2][x2] == '#') {
				resitev.push_back({ x2 - x1,y2 - y1 });
			}
		}
	}

	return resitev;
}

bool isciLevoDol(const std::vector<std::string>& gozd, const int& x1, const int& y1, const std::pair<int, int>& zamikXY) {

	int x = x1 - zamikXY.second;
	int y = y1 + zamikXY.first;

	if (x < 0 || y >= gozd.size())
		return false;

	if (gozd[y][x] != '#')
		return false;

	x += zamikXY.first;
	y += zamikXY.second;

	if (x >= gozd.front().size() || y >= gozd.size())
		return false;

	if (gozd[y][x] != '#')
		return false;

	return true;
}

int isciKvadratePosevno(const std::vector<std::string>& gozd) {

	int resitev = 0;

	for (int y1 = 0; y1 < gozd.size() - 2; y1++) {
		for (int x1 = 1; x1 < gozd.size() - 1; x1++) {
			if (gozd[y1][x1] == '#') {

				std::vector<std::pair<int, int>> seznamDesnihSpodaj = isciDesnoSpodaj(gozd, x1, y1);

				for (const std::pair<int, int>& zamikXY : seznamDesnihSpodaj) {

					resitev += isciLevoDol(gozd, x1, y1, zamikXY);
				}
			}
		}
	}

	return resitev;
}


int main() {

	std::vector<std::string> gozd = preberiPodatke("2026/3.txt");

	int resitev = isciKvadrateKvadratno(gozd);
	std::cout << "Imamo " << resitev << " umetnih gozdov\n";

	resitev += isciKvadratePosevno(gozd);
	std::cout << "Imamo " << resitev << " umetnih gozdov\n";

	return 0;
}
