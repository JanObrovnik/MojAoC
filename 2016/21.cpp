/*
	t = 1:16:20 ur
	zelo lahko
	t = 37:27 min
	precej lahko
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>


void swapPosition(std::string& geslo, const int& i1, const int& i2) {
	std::iter_swap(geslo.begin() + i1, geslo.begin() + i2);
}
void swapLetter(std::string& geslo, const char& c1, const char& c2) {
	std::string novoGeslo = "";
	for (const char& c : geslo) {
		if		(c == c1) novoGeslo.push_back(c2);
		else if (c == c2) novoGeslo.push_back(c1);
		else			  novoGeslo.push_back(c);
	}
	geslo = novoGeslo;
}
void rotateLeftRight(std::string& geslo,const std::string& smer, const int& di) {
	std::string novoGeslo = geslo;
	for (int i = 0; i < geslo.size(); i++) {
		int ii = i;
		if (smer == "left") {
			ii -= di;
			while (ii < 0)
				ii += geslo.size();
		}
		else if (smer == "right") {
			ii += di;
			while (ii >= geslo.size())
				ii -= geslo.size();
		}
		novoGeslo[ii] = geslo[i];
	}
	geslo = novoGeslo;
}
void rotateBased(std::string& geslo, const char& c) {
	int di = 1;
	for (int i = 0; i < geslo.size(); i++)
		if (c == geslo[i]) {
			di += i;
			di += (i >= 4);
			break;
		}
	rotateLeftRight(geslo, "right", di);
}
void reversePositions(std::string& geslo, const int& i1, const int& i2) {
	std::reverse(geslo.begin() + i1, geslo.begin() + i2 + 1);
}
void movePosition(std::string& geslo, const int& i1, const int& i2) {
	const char c = geslo[i1];
	geslo.erase(geslo.begin() + i1);
	geslo.insert(geslo.begin() + i2, c);
}

void rSwapPosition(std::string& geslo, const int& i1, const int& i2) {
	swapPosition(geslo, i1, i2);
}
void rSwapLetter(std::string& geslo, const char& c1, const char& c2) {
	swapLetter(geslo, c1, c2);
}
void rRotateLeftRight(std::string& geslo, const std::string& smer, const int& di) {
	if		(smer == "left") rotateLeftRight(geslo, "right", di);
	else if (smer == "right") rotateLeftRight(geslo, "left", di);
}
void rRotateBased(std::string& geslo, const char& c) {
	for (int di = 0; di < geslo.size(); di++) {
		std::string novoGeslo = geslo;
		rotateLeftRight(novoGeslo, "left", di);
		std::string novoNovoGeslo = novoGeslo;
		rotateBased(novoNovoGeslo, c);
		if (novoNovoGeslo == geslo) {
			geslo = novoGeslo;
			return;
		}
	}
}
void rReversePositions(std::string& geslo, const int& i1, const int& i2) {
	reversePositions(geslo, i1, i2);
}
void rMovePosition(std::string& geslo, const int& i1, const int& i2) {
	movePosition(geslo, i2, i1);
}

void prepoznajUkaz(std::string& geslo, const std::string& vrstica, int del = 1) {

	std::stringstream ss(vrstica);

	std::string ukaz;

	ss >> ukaz;
	
	if (ukaz == "swap") {
		
		ss >> ukaz;
	
		if (ukaz == "position") {
			int i1, i2;
			ss >> i1;
			ss.ignore(15);
			ss >> i2;
			if		(del == 1) swapPosition(geslo, i1, i2);
			else if (del == 2) rSwapPosition(geslo, i1, i2);
		}
		else if (ukaz == "letter") {
			char c1, c2;
			ss >> c1;
			ss.ignore(13);
			ss >> c2;
			if		(del == 1) swapLetter(geslo, c1, c2);
			else if (del == 2) rSwapLetter(geslo, c1, c2);
		}
		else std::cout << "NAPAKA 2\n";
	}
	else if (ukaz == "rotate") {
		
		ss >> ukaz;
		
		if (ukaz == "left" || ukaz == "right") {
			int di;
			ss >> di;
			if		(del == 1) rotateLeftRight(geslo, ukaz, di);
			else if (del == 2) rRotateLeftRight(geslo, ukaz, di);
		}
		else if (ukaz == "based") {
			char c;
			ss.ignore(23);
			ss >> c;
			if		(del == 1) rotateBased(geslo, c);
			else if (del == 2) rRotateBased(geslo, c);
		}
		else std::cout << "NAPAKA 3\n";
	}
	else if (ukaz == "reverse") {
		int i1, i2;
		ss.ignore(11);
		ss >> i1;
		ss.ignore(9);
		ss >> i2;
		if		(del == 1) reversePositions(geslo, i1, i2);
		else if (del == 2) rReversePositions(geslo, i1, i2);
	}
	else if (ukaz == "move") {
		int i1, i2;
		ss.ignore(10);
		ss >> i1;
		ss.ignore(13);
		ss >> i2;
		if		(del == 1) movePosition(geslo, i1, i2);
		else if (del == 2) rMovePosition(geslo, i1, i2);
	}
	else std::cout << "NAPAKA 1\n";
}


void preberiPodatke1(const std::string& pot, std::string& geslo) {

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return;
	}

	std::string vrstica;

	while (podatki.peek() != EOF) {
		//std::cout << geslo << '\n';
		std::getline(podatki, vrstica);
		prepoznajUkaz(geslo, vrstica, 1);
	}

	podatki.close();

	return;
}

void preberiPodatke2(const std::string& pot, std::string& geslo) {

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return;
	}

	std::vector<std::string> seznamUkazov;
	std::string vrstica;

	while (podatki.peek() != EOF) {
		std::getline(podatki, vrstica);
		seznamUkazov.push_back(vrstica);
	}

	podatki.close();

	for (int i = seznamUkazov.size() - 1; i >= 0; i--) {
		//std::cout << geslo << '\n';
		prepoznajUkaz(geslo, seznamUkazov[i], 2);
	}

	return;
}


int main() {

	std::string geslo1 = "abcdefgh";
	preberiPodatke1("2016/21.txt", geslo1);
	
	std::cout << "Novo geslo je " << geslo1 << ".\n";


	std::string geslo2 = "fbgdceah";
	preberiPodatke2("2016/21.txt", geslo2);
	
	std::cout << "Prvotno geslo je " << geslo2 << ".\n";


	return 0;
}
