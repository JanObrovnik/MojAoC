/*
	t = 53:54 min
	zelo lahko
	t + 4:54:19 + 5:43:19 + 4:25:47 ur
	zelo tezko
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <set>
#include <map>
#include <algorithm>


std::ostream& operator<<(std::ostream& os, const std::pair<int, int>& pa) {
	return os << pa.first << ',' << pa.second;
}


enum Vrsta {
	DEKLERACIJA,
	PRIMERJAVA,
	VMESNA,
	ZUNANJA,
	ENAKA,
	PRISTRANSKA,
	size
};

struct Ukaz {
	std::string naziv;
	Vrsta vrsta;
	int val1, val2;
	std::string navezava1, navezava2;

	Ukaz() : naziv(""), vrsta(size), val1(0), val2(0), navezava1(""), navezava2("") {}

	void print() const {
		std::cout << naziv << " (" << vrsta << ')' << ": ";
		std::cout << val1 << ',' << val2 << " | ";
		std::cout << navezava1 << ',' << navezava2 << '\n';
	}
	void print2(const std::map<std::string, std::pair<int, int>> tabelaVrednosti) const {
		std::cout << naziv << " (" << vrsta << ')' << ":  \t";
		std::cout << tabelaVrednosti.contains(naziv) << ',';
		std::cout << tabelaVrednosti.contains(navezava1) << ',';
		std::cout << tabelaVrednosti.contains(navezava2) << '\n';
	}
};

bool operator==(const Ukaz& uk1, const Ukaz& uk2) {
	return ((uk1.navezava1 == uk2.navezava1 && uk1.navezava2 == uk2.navezava2) || 
		   (uk1.navezava1 == uk2.navezava2 && uk1.navezava2 == uk2.navezava1)) &&
		   uk1.vrsta == uk2.vrsta &&
		   uk1.val1 == uk2.val1 &&
		   uk1.val2 == uk2.val2;
}


std::vector<Ukaz> preberiPodatke(const std::string& pot) {

	std::vector<Ukaz> resitev;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::string vrstica;
	char c;

	while (podatki.peek() != EOF) {

		std::getline(podatki, vrstica);
		std::stringstream ss(vrstica);

		resitev.push_back(Ukaz());

		ss >> resitev.back().naziv;
		ss.ignore(4);

		ss >> c;

		if (c == 'a') {
			resitev.back().vrsta = Vrsta::DEKLERACIJA;

			ss.ignore(2);
			ss >> resitev.back().val1;

			ss.ignore(1);
			ss >> resitev.back().val2;
		}
		else if (c == 'b') {
			resitev.back().vrsta = Vrsta::VMESNA;

			ss.ignore(7);
			ss >> resitev.back().navezava1;

			ss.ignore(5);
			ss >> resitev.back().navezava2;
		}
		else {
			resitev.back().vrsta = Vrsta::PRIMERJAVA;

			ss >> resitev.back().val1;
			if (c == '-')
				resitev.back().val1 *= -1;

			ss.ignore(1);
			ss >> c;
			ss >> resitev.back().val2;
			if (c == '-')
				resitev.back().val2 *= -1;

			ss.ignore(6);
			ss >> resitev.back().navezava1;
		}
	}

	podatki.close();

	std::sort(resitev.begin(), resitev.end(), [](const Ukaz& uk1, const Ukaz& uk2) { return uk1.naziv < uk2.naziv; });

	return resitev;
}


bool lahkoDolocimo(const Ukaz& ukaz, const std::map<std::string, std::pair<int, int>>& tabelaVrednosti) {

	if (ukaz.vrsta == Vrsta::DEKLERACIJA)
		return true;

	if (ukaz.vrsta == Vrsta::PRIMERJAVA)
		return (tabelaVrednosti.contains(ukaz.navezava1));

	if (ukaz.vrsta == Vrsta::VMESNA)
		return (tabelaVrednosti.contains(ukaz.navezava1) && tabelaVrednosti.contains(ukaz.navezava2));

	return false;
}

void dolociDekleracija(const Ukaz& ukaz, std::map<std::string, std::pair<int, int>>& tabelaVrednosti) {
	if (tabelaVrednosti.contains(ukaz.naziv))
		std::cout << "NAPAKA - dolociDekleracija\n";
	tabelaVrednosti[ukaz.naziv] = { ukaz.val1, ukaz.val2 };
}
void dolociPrimerjava(const Ukaz& ukaz, std::map<std::string, std::pair<int, int>>& tabelaVrednosti) {
	if (tabelaVrednosti.contains(ukaz.naziv))
		std::cout << "NAPAKA - dolociPrimerjava\n";
	const int val1 = tabelaVrednosti.at(ukaz.navezava1).first + ukaz.val1;
	const int val2 = tabelaVrednosti.at(ukaz.navezava1).second + ukaz.val2;
	tabelaVrednosti[ukaz.naziv] = { val1,val2 };
}
void dolociVmesna(const Ukaz& ukaz, std::map<std::string, std::pair<int, int>>& tabelaVrednosti) {
	if (tabelaVrednosti.contains(ukaz.naziv)) {
		std::cout << "NAPAKA - dolociVmesna - DELA\n";
		std::cout << ukaz.naziv << '\n';
		return;
	}
	const int val1 = (tabelaVrednosti.at(ukaz.navezava1).first  + tabelaVrednosti.at(ukaz.navezava2).first)  / 2;
	const int val2 = (tabelaVrednosti.at(ukaz.navezava1).second + tabelaVrednosti.at(ukaz.navezava2).second) / 2;
	if (tabelaVrednosti.contains(ukaz.naziv))
		std::cout << tabelaVrednosti[ukaz.naziv] << " | " << std::pair<int,int>{ val1, val2 };
	tabelaVrednosti[ukaz.naziv] = { val1,val2 };
}

void doloci(const Ukaz& ukaz, std::map<std::string, std::pair<int, int>>& tabelaVrednosti) {

		if (ukaz.vrsta == Vrsta::DEKLERACIJA)
			dolociDekleracija(ukaz, tabelaVrednosti);

		else if (ukaz.vrsta == Vrsta::PRIMERJAVA)
			dolociPrimerjava(ukaz, tabelaVrednosti);
		
		else if (ukaz.vrsta == Vrsta::VMESNA)
			dolociVmesna(ukaz, tabelaVrednosti);
}

std::pair<int, int> poisciIskanoVrednost1(std::vector<Ukaz> seznamUkazov, const std::string& iskana) {

	std::map<std::string, std::pair<int, int>> tabelaVrednosti;

	while (!tabelaVrednosti.contains(iskana)) {

		std::vector<int> seznamBrisanja;

		for (int i = seznamUkazov.size() - 1; i >= 0; i--) {

			if (lahkoDolocimo(seznamUkazov[i], tabelaVrednosti)) {

				seznamBrisanja.push_back(i);
				doloci(seznamUkazov[i], tabelaVrednosti);
			}
		}

		for (const int& mestoBrisanja : seznamBrisanja)
			seznamUkazov.erase(seznamUkazov.begin() + mestoBrisanja);
	}

	return tabelaVrednosti[iskana];
}


std::map<std::string, std::vector<Ukaz>> preurediSeznamUkazov(const std::vector<Ukaz>& seznamUkazov) {

	std::map<std::string, std::vector<Ukaz>> novMapUkazov;
	//std::set<std::string> novSetUkazov;

	for (const Ukaz& ukaz : seznamUkazov) {
		
		novMapUkazov[ukaz.naziv].push_back(ukaz);
		//novSetUkazov.insert(ukaz.naziv);
		
		if (ukaz.vrsta == Vrsta::PRIMERJAVA) {
			Ukaz novUkaz = ukaz;

			novUkaz.navezava1 = ukaz.naziv;
			novUkaz.naziv = ukaz.navezava1;
			novUkaz.val1 *= -1;
			novUkaz.val2 *= -1;
			novMapUkazov[novUkaz.naziv].push_back(novUkaz);
			//novSetUkazov.insert(novUkaz.naziv);
		}
		else if (ukaz.vrsta == Vrsta::VMESNA) {
			Ukaz novUkaz;
			novUkaz.vrsta = Vrsta::ZUNANJA;

			novUkaz.naziv = ukaz.navezava1;
			novUkaz.navezava1 = ukaz.naziv;
			novUkaz.navezava2 = ukaz.navezava2;
			novMapUkazov[novUkaz.naziv].push_back(novUkaz);
			//novSetUkazov.insert(novUkaz.naziv);

			novUkaz.naziv = ukaz.navezava2;
			novUkaz.navezava1 = ukaz.naziv;
			novUkaz.navezava2 = ukaz.navezava1;
			novMapUkazov[novUkaz.naziv].push_back(novUkaz);
			//novSetUkazov.insert(novUkaz.naziv);
		}
	}

	//int st = 0;
	//for (auto it1 = novMapUkazov.begin(); it1 != novMapUkazov.end(); it1++)
	//	st += it1->second.size();
	//std::cout << "st: " << st << '\n';

	{
		std::vector<Ukaz> seznamEnakihUkazov;

		for (auto it1 = novMapUkazov.begin(); it1 != novMapUkazov.end(); it1++) {
			for (const Ukaz& ukaz1 : it1->second) {

				for (auto it2 = it1; it2 != novMapUkazov.end(); it2++) {
					if (it1 == it2) continue;
					for (const Ukaz& ukaz2 : it2->second) {

						if (ukaz1 == ukaz2 && ukaz1.vrsta == Vrsta::VMESNA) {
							Ukaz novUkaz;
							novUkaz.vrsta = Vrsta::ENAKA;

							novUkaz.naziv = ukaz1.naziv;
							novUkaz.navezava1 = ukaz2.naziv;
							seznamEnakihUkazov.push_back(novUkaz);

							novUkaz.naziv = ukaz2.naziv;
							novUkaz.navezava1 = ukaz1.naziv;
							seznamEnakihUkazov.push_back(novUkaz);

							//preskoceni.insert(ukaz1.navezava1);
							//preskoceni.insert(ukaz1.navezava2);
						}
					}
				}
			}
		}

		for (const Ukaz& ukaz : seznamEnakihUkazov)
			novMapUkazov[ukaz.naziv].push_back(ukaz);
	}

	{
		std::vector<Ukaz> seznamUkazovZaDodat;

		for (int i = 0; i < seznamUkazov.size(); i++) {
			for (int j = i + 1; j < seznamUkazov.size(); j++) {

				if (seznamUkazov[i].vrsta == Vrsta::PRIMERJAVA && seznamUkazov[j].vrsta == Vrsta::PRIMERJAVA) {
					if (abs(seznamUkazov[i].val1) == abs(seznamUkazov[j].val1) && abs(seznamUkazov[i].val2) == abs(seznamUkazov[j].val2)) {

						std::vector<Ukaz> seznamUkazovPovezav;

						for (const Ukaz& ukaz : seznamUkazov) {

							if (ukaz.vrsta == Vrsta::VMESNA) {
								if (ukaz.navezava1 == seznamUkazov[i].naziv && ukaz.navezava2 == seznamUkazov[j].naziv ||
									ukaz.navezava1 == seznamUkazov[i].navezava1 && ukaz.navezava2 == seznamUkazov[j].naziv ||
									ukaz.navezava1 == seznamUkazov[i].naziv && ukaz.navezava2 == seznamUkazov[j].navezava1 ||
									ukaz.navezava1 == seznamUkazov[i].navezava1 && ukaz.navezava2 == seznamUkazov[j].navezava1 ||
									ukaz.navezava1 == seznamUkazov[j].naziv && ukaz.navezava2 == seznamUkazov[i].naziv ||
									ukaz.navezava1 == seznamUkazov[j].navezava1 && ukaz.navezava2 == seznamUkazov[i].naziv ||
									ukaz.navezava1 == seznamUkazov[j].naziv && ukaz.navezava2 == seznamUkazov[i].navezava1 ||
									ukaz.navezava1 == seznamUkazov[j].navezava1 && ukaz.navezava2 == seznamUkazov[i].navezava1) {

									//std::cout << ukaz.naziv << ": " << ukaz.navezava1 << ',' << ukaz.navezava2 << '\n';
									seznamUkazovPovezav.push_back(ukaz);
								}
							}
						}

						if (seznamUkazovPovezav.size() == 2) {

							for (const Ukaz& novUkaz : novMapUkazov.at(seznamUkazovPovezav.front().navezava1)) {
								if (novUkaz.vrsta == Vrsta::PRIMERJAVA) {
									if (novUkaz.navezava1 == seznamUkazov[i].naziv ||
										novUkaz.navezava1 == seznamUkazov[i].navezava1 ||
										novUkaz.navezava1 == seznamUkazov[j].naziv ||
										novUkaz.navezava1 == seznamUkazov[j].navezava1) {

										for (const Ukaz& novNovUkaz : novMapUkazov.at(seznamUkazovPovezav.front().navezava2)) {
											if (novNovUkaz.vrsta == Vrsta::PRIMERJAVA) {
												if (novNovUkaz.navezava1 == seznamUkazov[i].naziv ||
													novNovUkaz.navezava1 == seznamUkazov[i].navezava1 ||
													novNovUkaz.navezava1 == seznamUkazov[j].naziv ||
													novNovUkaz.navezava1 == seznamUkazov[j].navezava1) {

													//std::cout << "-------------------------------------\n";
													//novUkaz.print();
													//novNovUkaz.print();

													Ukaz dodanUkaz;
													dodanUkaz.vrsta = Vrsta::PRIMERJAVA;

													dodanUkaz.naziv = seznamUkazovPovezav.front().naziv;
													dodanUkaz.navezava1 = seznamUkazovPovezav.back().naziv;
													dodanUkaz.val1 = novUkaz.val1;
													dodanUkaz.val2 = novUkaz.val2;
													seznamUkazovZaDodat.push_back(dodanUkaz);

													dodanUkaz.naziv = seznamUkazovPovezav.back().naziv;
													dodanUkaz.navezava1 = seznamUkazovPovezav.front().naziv;
													dodanUkaz.val1 = - novUkaz.val1;
													dodanUkaz.val2 = - novUkaz.val2;
													seznamUkazovZaDodat.push_back(dodanUkaz);

													//preskoceni.insert(seznamUkazov[i].naziv);
													//preskoceni.insert(seznamUkazov[i].navezava1);
													//preskoceni.insert(seznamUkazov[j].naziv);
													//preskoceni.insert(seznamUkazov[j].navezava1);
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}

		for (const Ukaz& ukaz : seznamUkazovZaDodat) {
			novMapUkazov[ukaz.naziv].push_back(ukaz);
			//ukaz.print();
		}
	}

	{
		std::vector<Ukaz> seznamUkazovZaDodat;

		for (int i = 0; i < seznamUkazov.size(); i++) {
			if (seznamUkazov[i].vrsta != Vrsta::VMESNA)
				continue;

			for (int j = i + 1; j < seznamUkazov.size(); j++) {
				if (seznamUkazov[j].vrsta != Vrsta::VMESNA)
					continue;

				if (seznamUkazov[i].naziv == seznamUkazov[j].naziv) {
					if (seznamUkazov[i].navezava1 == seznamUkazov[j].navezava1) {
						Ukaz ukaz;
						ukaz.vrsta = Vrsta::ENAKA;

						ukaz.naziv = seznamUkazov[i].navezava2;
						ukaz.navezava1 = seznamUkazov[j].navezava2;
						seznamUkazovZaDodat.push_back(ukaz);

						ukaz.naziv = seznamUkazov[j].navezava2;
						ukaz.navezava1 = seznamUkazov[i].navezava2;
						seznamUkazovZaDodat.push_back(ukaz);

						//preskoceni.insert(seznamUkazov[i].naziv);
						//preskoceni.insert(seznamUkazov[i].navezava1);
					}
					else if (seznamUkazov[i].navezava1 == seznamUkazov[j].navezava2) {
						Ukaz ukaz;
						ukaz.vrsta = Vrsta::ENAKA;

						ukaz.naziv = seznamUkazov[i].navezava2;
						ukaz.navezava1 = seznamUkazov[j].navezava1;
						seznamUkazovZaDodat.push_back(ukaz);

						ukaz.naziv = seznamUkazov[j].navezava1;
						ukaz.navezava1 = seznamUkazov[i].navezava2;
						seznamUkazovZaDodat.push_back(ukaz);

						//preskoceni.insert(seznamUkazov[i].naziv);
						//preskoceni.insert(seznamUkazov[i].navezava1);
					}
					else if (seznamUkazov[i].navezava2 == seznamUkazov[j].navezava1) {
						Ukaz ukaz;
						ukaz.vrsta = Vrsta::ENAKA;

						ukaz.naziv = seznamUkazov[i].navezava1;
						ukaz.navezava1 = seznamUkazov[j].navezava2;
						seznamUkazovZaDodat.push_back(ukaz);

						ukaz.naziv = seznamUkazov[j].navezava2;
						ukaz.navezava1 = seznamUkazov[i].navezava1;
						seznamUkazovZaDodat.push_back(ukaz);

						//preskoceni.insert(seznamUkazov[i].naziv);
						//preskoceni.insert(seznamUkazov[i].navezava2);
					}
					else if (seznamUkazov[i].navezava2 == seznamUkazov[j].navezava2) {
						Ukaz ukaz;
						ukaz.vrsta = Vrsta::ENAKA;

						ukaz.naziv = seznamUkazov[i].navezava1;
						ukaz.navezava1 = seznamUkazov[j].navezava1;
						seznamUkazovZaDodat.push_back(ukaz);

						ukaz.naziv = seznamUkazov[j].navezava1;
						ukaz.navezava1 = seznamUkazov[i].navezava1;
						seznamUkazovZaDodat.push_back(ukaz);

						//preskoceni.insert(seznamUkazov[i].naziv);
						//preskoceni.insert(seznamUkazov[i].navezava2);
					}
				}
			}
		}

		for (const Ukaz& ukaz : seznamUkazovZaDodat) {
			novMapUkazov[ukaz.naziv].push_back(ukaz);
			//ukaz.print();
		}
	}


	//std::cout << seznamEnakihUkazov.size() << '\n';
	//
	//st = 0;
	//for (auto it1 = novMapUkazov.begin(); it1 != novMapUkazov.end(); it1++) {
	//	std::cout << it1->second.size() << '\t' << it1->first << '\n';
	//}
	//std::cout << "st: " << st << '\n';

	//std::cout << novMapUkazov.size() << " | " << seznamUkazov.size() << '\n';

	//std::cout << "DFMKFS: \n";
	//for (Ukaz ukaz : novMapUkazov["DFMKFS"])
	//	ukaz.print();
	//std::cout << "GTCF: \n";
	//for (Ukaz ukaz : novMapUkazov["GTCF"])
	//	ukaz.print();

	//for (auto it1 = novMapUkazov.begin(); it1 != novMapUkazov.end(); it1++) {
	//	for (const Ukaz& ukaz1 : it1->second) {
	//		if (ukaz1.vrsta == ENAKA)
	//			std::cout << "-- dela: " << ukaz1.naziv << " | " << ukaz1.navezava1 << '\n';
	//	}
	//}


	return novMapUkazov;
}

bool lahkoDolocimo2(const Ukaz& ukaz, const std::map<std::string, std::pair<int, int>>& tabelaVrednosti) {

	if (ukaz.vrsta == Vrsta::DEKLERACIJA)
		return true;

	if (ukaz.vrsta == Vrsta::PRIMERJAVA || ukaz.vrsta == Vrsta::ENAKA)
		return (tabelaVrednosti.contains(ukaz.navezava1));

	if (ukaz.vrsta == Vrsta::VMESNA || ukaz.vrsta == Vrsta::ZUNANJA)
		return (tabelaVrednosti.contains(ukaz.navezava1) && tabelaVrednosti.contains(ukaz.navezava2));

	return false;
}

void dolociZunanja(const Ukaz& ukaz, std::map<std::string, std::pair<int, int>>& tabelaVrednosti) {
	const int& c1 = tabelaVrednosti[ukaz.navezava1].first;
	const int& c2 = tabelaVrednosti[ukaz.navezava1].second;

	const int& a1 = tabelaVrednosti[ukaz.navezava2].first;
	const int& a2 = tabelaVrednosti[ukaz.navezava2].second;
	
	const int b1 = 2 * c1 - a1;
	const int b2 = 2 * c2 - a2;

	tabelaVrednosti[ukaz.naziv] = { b1,b2 };
}
void dolociEnaka(const Ukaz& ukaz, std::map<std::string, std::pair<int, int>>& tabelaVrednosti) {
	tabelaVrednosti[ukaz.naziv] = tabelaVrednosti[ukaz.navezava1];
}

void doloci2(const Ukaz& ukaz, std::map<std::string, std::pair<int, int>>& tabelaVrednosti) {

	if (ukaz.vrsta == Vrsta::DEKLERACIJA)
		dolociDekleracija(ukaz, tabelaVrednosti);

	else if (ukaz.vrsta == Vrsta::PRIMERJAVA)
		dolociPrimerjava(ukaz, tabelaVrednosti);

	else if (ukaz.vrsta == Vrsta::VMESNA)
		dolociVmesna(ukaz, tabelaVrednosti);

	else if (ukaz.vrsta == Vrsta::ZUNANJA)
		dolociZunanja(ukaz, tabelaVrednosti);

	else if (ukaz.vrsta == Vrsta::ENAKA)
		dolociEnaka(ukaz, tabelaVrednosti);
}

std::pair<int, int> poisciIskanoVrednost2(const std::vector<Ukaz>& seznamUkazov, const std::string& iskana) {

	const std::map<std::string, std::vector<Ukaz>> urejeniUkazi = preurediSeznamUkazov(seznamUkazov);

	std::map<std::string, std::pair<int, int>> tabelaVrednosti;

	while (!tabelaVrednosti.contains(iskana)) {

		for (auto it = urejeniUkazi.begin(); it != urejeniUkazi.end(); it++) {

			if (tabelaVrednosti.contains(it->first))
				continue;

			for (const Ukaz& ukaz : it->second) {
				if (lahkoDolocimo2(ukaz, tabelaVrednosti)) {

					doloci2(ukaz, tabelaVrednosti);

					break;
				}
			}
		}
	}

	return tabelaVrednosti[iskana];
}


int main() {

	const std::string iskanaVrednost1 = "SHOVEL";
	const std::string iskanaVrednost2 = "X";

	std::vector<Ukaz> seznamUkazov = preberiPodatke("2026/7.txt");


	std::pair<int, int> resitev1 = poisciIskanoVrednost1(seznamUkazov, iskanaVrednost1);
	std::cout << iskanaVrednost1 << " je na lokaciji " << resitev1 << ".\n";
	
	std::pair<int, int> resitev2 = poisciIskanoVrednost2(seznamUkazov, iskanaVrednost2);
	std::cout << iskanaVrednost2 << " je na lokaciji " << resitev2 << ".\n";


	return 0;
}
