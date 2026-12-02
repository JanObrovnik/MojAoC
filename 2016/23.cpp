/*
	t = 1:35:15 ur
	precej lahko
	t ~ 3 ur
	srednja tezavnost
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>


enum class Register {
	A,
	B,
	C,
	D,
	size
};
enum class Ukaz {
	CPY,
	INC,
	DEC,
	JNZ,
	TGL,
	size
};

Register identificirajReg(const char& reg) {
	if (reg == 'a') return Register::A;
	if (reg == 'b') return Register::B;
	if (reg == 'c') return Register::C;
	if (reg == 'd') return Register::D;
	return Register::size;
}
char charReg(const Register& reg) {
	return char(reg) + 'a';
}
Ukaz identificirajUkaz(const std::string& ukaz) {
	if (ukaz == "cpy") return Ukaz::CPY;
	if (ukaz == "inc") return Ukaz::INC;
	if (ukaz == "dec") return Ukaz::DEC;
	if (ukaz == "jnz") return Ukaz::JNZ;
	if (ukaz == "tgl") return Ukaz::TGL;
	return Ukaz::size;
}
std::string strUkaz(const Ukaz& ukaz) {
	if (ukaz == Ukaz::CPY) return "cpy";
	if (ukaz == Ukaz::INC) return "inc";
	if (ukaz == Ukaz::DEC) return "dec";
	if (ukaz == Ukaz::JNZ) return "jnz";
	if (ukaz == Ukaz::TGL) return "tgl";
	return "size";
}

struct Vrstica {

	Ukaz ukaz;
	Register reg1, reg2;
	int val1, val2;

	Vrstica() : ukaz(Ukaz::size), reg1(Register::size), reg2(Register::size), val1(0), val2(0) {}
};
std::ostream& operator<<(std::ostream& os, const Vrstica& vr) {
	return os << strUkaz(vr.ukaz);
}


std::vector<Vrstica> preberiPodatke(const std::string& pot) {

	std::vector<Vrstica> resitev;

	std::fstream podatki;
	podatki.open(pot, std::ios::in);

	if (!podatki.is_open()) {
		std::cout << "Datoteke \"" << pot << "\" ni bilo mogoce odpreti.\n";
		return resitev;
	}

	std::string str;

	while (podatki.peek() != EOF) {

		resitev.push_back(Vrstica());

		podatki >> str;
		resitev.back().ukaz = identificirajUkaz(str);

		podatki >> str;
		if (str == "a" || str == "b" || str == "c" || str == "d") {
			resitev.back().reg1 = identificirajReg(str.front());
		}
		else {
			resitev.back().val1 = std::stoi(str);
		}

		if (resitev.back().ukaz == Ukaz::INC || resitev.back().ukaz == Ukaz::DEC || resitev.back().ukaz == Ukaz::TGL)
			continue;

		podatki >> str;
		if (str == "a" || str == "b" || str == "c" || str == "d") {
			resitev.back().reg2 = identificirajReg(str.front());
		}
		else {
			resitev.back().val2 = std::stoi(str);
		}
	}

	podatki.close();

	return resitev;
}


void toggleUkazCPY(Vrstica& vrstica) {
	vrstica.ukaz = Ukaz::JNZ;
}
void toggleUkazINC(Vrstica& vrstica) {
	vrstica.ukaz = Ukaz::DEC;
}
void toggleUkazDEC(Vrstica& vrstica) {
	vrstica.ukaz = Ukaz::INC;
}
void toggleUkazJNZ(Vrstica& vrstica) {
	vrstica.ukaz = Ukaz::CPY;
}
void toggleUkazTGL(Vrstica& vrstica) {
	vrstica.ukaz = Ukaz::INC;
}

void toggleUkaz(Vrstica& vrstica) {
	if		(vrstica.ukaz == Ukaz::CPY) toggleUkazCPY(vrstica);
	else if (vrstica.ukaz == Ukaz::INC) toggleUkazINC(vrstica);
	else if (vrstica.ukaz == Ukaz::DEC) toggleUkazDEC(vrstica);
	else if (vrstica.ukaz == Ukaz::JNZ) toggleUkazJNZ(vrstica);
	else if (vrstica.ukaz == Ukaz::TGL) toggleUkazTGL(vrstica);
}


void opraviUkazCPY(const Vrstica& vrstica, std::vector<long long>& seznamRegistrov, int& index) {
	if (vrstica.reg2 == Register::size);
	else if (vrstica.reg1 != Register::size)
		seznamRegistrov[static_cast<size_t>(vrstica.reg2)] = seznamRegistrov[static_cast<size_t>(vrstica.reg1)];
	else
		seznamRegistrov[static_cast<size_t>(vrstica.reg2)] = vrstica.val1;
	index++;
}
void opraviUkazINC(const Vrstica& vrstica, std::vector<long long>& seznamRegistrov, int& index) {
	seznamRegistrov[static_cast<size_t>(vrstica.reg1)]++;
	index++;
}
void opraviUkazDEC(const Vrstica& vrstica, std::vector<long long>& seznamRegistrov, int& index) {
	seznamRegistrov[static_cast<size_t>(vrstica.reg1)]--;
	index++;
}
void opraviUkazJNZ(const Vrstica& vrstica, std::vector<long long>& seznamRegistrov, int& index) {
	if (vrstica.reg1 != Register::size && seznamRegistrov[static_cast<size_t>(vrstica.reg1)] != 0) {
		if (vrstica.reg2 == Register::size)
			index += vrstica.val2;
		else
			index += seznamRegistrov[static_cast<size_t>(vrstica.reg2)];
	}
	else if (vrstica.reg1 == Register::size && vrstica.val1 != 0) {
		if (vrstica.reg2 == Register::size)
			index += vrstica.val2;
		else
			index += seznamRegistrov[static_cast<size_t>(vrstica.reg2)];
	}
	else {
		index++;
	}
}
void opraviUkazTGL(const Vrstica& vrstica, std::vector<long long>& seznamRegistrov, int& index, std::vector<Vrstica>& seznamVrstic) {
	if(index + seznamRegistrov[static_cast<size_t>(vrstica.reg1)] >= 0 && index + seznamRegistrov[static_cast<size_t>(vrstica.reg1)] < seznamVrstic.size())
		toggleUkaz(seznamVrstic[index + seznamRegistrov[static_cast<size_t>(vrstica.reg1)]]);
	index++;
}

void opraviUkaz(const Vrstica& vrstica, std::vector<long long>& seznamRegistrov, int& index, std::vector<Vrstica>& seznamVrstic) {
	if		(vrstica.ukaz == Ukaz::CPY) opraviUkazCPY(vrstica, seznamRegistrov, index);
	else if (vrstica.ukaz == Ukaz::INC) opraviUkazINC(vrstica, seznamRegistrov, index);
	else if (vrstica.ukaz == Ukaz::DEC) opraviUkazDEC(vrstica, seznamRegistrov, index);
	else if (vrstica.ukaz == Ukaz::JNZ) opraviUkazJNZ(vrstica, seznamRegistrov, index);
	else if (vrstica.ukaz == Ukaz::TGL) opraviUkazTGL(vrstica, seznamRegistrov, index, seznamVrstic);
}


int izvediUkaze1(std::vector<Vrstica> seznamVrstic, const Register& reg, const Register& ponastavljenReg = Register::size, const int& ponastavljenVal = 0) {

	std::vector<long long> seznamRegistrov(static_cast<size_t>(Register::size), 0);

	if (ponastavljenReg != Register::size)
		seznamRegistrov[static_cast<size_t>(ponastavljenReg)] = ponastavljenVal;

	int index = 0;

	while (index < seznamVrstic.size())
		opraviUkaz(seznamVrstic[index], seznamRegistrov, index, seznamVrstic);

	return seznamRegistrov[static_cast<size_t>(reg)];
}


std::vector<long long> razlikaRegisterjev(const std::vector<long long>& reg1, std::vector<long long>& reg2) {
	std::vector<long long> resitev = reg1;
	for (int i = 0; i < (int)Register::size; i++) {
		resitev[i] -= reg2[i];
	}
	return resitev;
}

void simuliraj(std::vector<Vrstica> ukaziZanke, std::vector<long long>& seznamRegistrov) {

	int index = 0;
	int test = 0;

	while (index >= 0 && index < ukaziZanke.size())
		opraviUkaz(ukaziZanke[index], seznamRegistrov, index, ukaziZanke);

	if (index < 0) std::cout << "NAPAKA SIM\n";
}

bool primernostZankeUkazov(const std::vector<Vrstica>& ukaziZanke) {
	for (const Vrstica& ukaz : ukaziZanke)
		if (ukaz.ukaz == Ukaz::TGL)
			return false;
	return true;
}

void opraviUkazJNZ2(const Vrstica& vrstica, std::vector<long long>& seznamRegistrov, int& index, std::vector<Vrstica>& seznamVrstic) {
	
	int indexNov = index;
	
	if (vrstica.reg1 != Register::size && seznamRegistrov[static_cast<size_t>(vrstica.reg1)] != 0) {
		if (vrstica.reg2 == Register::size)
			indexNov += vrstica.val2;
		else
			indexNov += seznamRegistrov[static_cast<size_t>(vrstica.reg2)];
	}
	else if (vrstica.reg1 == Register::size && vrstica.val1 != 0) {
		if (vrstica.reg2 == Register::size)
			indexNov += vrstica.val2;
		else
			indexNov += seznamRegistrov[static_cast<size_t>(vrstica.reg2)];
	}
	else {
		indexNov++;
	}

	if (indexNov > index) {
		index = indexNov;
		return;
	}

	std::vector<Vrstica> ukaziZanke;
	for (auto it = seznamVrstic.begin() + indexNov; it != seznamVrstic.begin() + index; it++) {
		ukaziZanke.push_back(*it);
	}

	if (!primernostZankeUkazov(ukaziZanke)) {
		index = indexNov;
		return;
	}

	std::vector<long long> seznamRegistrovKopijaPred = seznamRegistrov;
	std::vector<long long> seznamRegistrovKopijaPo = seznamRegistrov;
	simuliraj(ukaziZanke, seznamRegistrovKopijaPo);

	std::vector<long long> seznamRegistrovKopijaRazlika = razlikaRegisterjev(seznamRegistrovKopijaPred, seznamRegistrovKopijaPo);

	long long potrebnaSprezniti = seznamRegistrovKopijaPred[static_cast<size_t>(vrstica.reg1)]; 
	potrebnaSprezniti /= seznamRegistrovKopijaRazlika[static_cast<size_t>(vrstica.reg1)];

	for (int i = 0; i < seznamRegistrov.size(); i++) {
		seznamRegistrov[i] -= seznamRegistrovKopijaRazlika[i] * potrebnaSprezniti;
	}

	index++;
}

void opraviUkaz2(const Vrstica& vrstica, std::vector<long long>& seznamRegistrov, int& index, std::vector<Vrstica>& seznamVrstic) {
	if (vrstica.ukaz == Ukaz::CPY) opraviUkazCPY(vrstica, seznamRegistrov, index);
	else if (vrstica.ukaz == Ukaz::INC) opraviUkazINC(vrstica, seznamRegistrov, index);
	else if (vrstica.ukaz == Ukaz::DEC) opraviUkazDEC(vrstica, seznamRegistrov, index);
	else if (vrstica.ukaz == Ukaz::JNZ) opraviUkazJNZ2(vrstica, seznamRegistrov, index, seznamVrstic);
	else if (vrstica.ukaz == Ukaz::TGL) opraviUkazTGL(vrstica, seznamRegistrov, index, seznamVrstic);
}

int izvediUkaze2(std::vector<Vrstica> seznamVrstic, const Register& reg, const Register& ponastavljenReg = Register::size, const int& ponastavljenVal = 0) {

	std::vector<long long> seznamRegistrov(static_cast<size_t>(Register::size), 0);

	if (ponastavljenReg != Register::size)
		seznamRegistrov[static_cast<size_t>(ponastavljenReg)] = ponastavljenVal;

	int index = 0;
	int test = 0;

	while (index >= 0 && index < seznamVrstic.size())
		opraviUkaz2(seznamVrstic[index], seznamRegistrov, index, seznamVrstic);

	return seznamRegistrov[static_cast<size_t>(reg)];
}


int main() {

	std::vector<Vrstica> seznamVrstic = preberiPodatke("2016/23.txt");


	//int resitev1 = izvediUkaze(seznamVrstic, Register::A);
	int resitev1 = izvediUkaze1(seznamVrstic, Register::A, Register::A, 7);
	std::cout << "Na registerju A je vrednost " << resitev1 << ".\n";

	int resitev2 = izvediUkaze2(seznamVrstic, Register::A, Register::A, 12);
	std::cout << "S popravkom je na registerju A vrednost " << resitev2 << ".\n";


	return 0;
}
