#include <iostream>
#include <string>
using namespace std;

class Exceptie : public exception {
public:
	Exceptie(const char* mesaj) :exception(mesaj) {};
};

enum Zona { Padure = 1, Desert = 2, Tundra = 3, Vulcan = 4, Castel = 5 };

enum Rol { Razboinic = 1, Vrajitor = 2, Arcas = 3 };

enum Talent { Agil = 1, Indemanat = 2, Oportunist = 3, Academic = 4 };

class jucator {
	const int id;
	string nume;
	float viata;
	int nivel;
	string arma;
	string armura;
	Rol rol;
	Talent talent;
public:
	static int nrSaves;

	jucator() :id(++nrSaves) {
		this->nume = "Erou";
		this->viata = 20;
		this->nivel = 1;
		this->arma = "N/A";
		this->armura = "N/A";
		this->rol = Razboinic;
		this->talent = Agil;
	}
	
	jucator(int id, string nume, float viata, int nivel, string arma, string armura, Rol rol, Talent talent) :id(id) {
		nrSaves++;
		this->nume = nume;
		this->viata = 20;
		this->nivel = 1;
		this->arma = "N/A";
		this->armura = "N/A";
		this->rol = rol;
		this->talent = talent;
	}

	void afisare() {
		cout << endl << "Id: " << id;
		cout << endl << "Nume: " << nume;
		cout << endl << "Viata: " << viata;
		cout << endl << "LVL: " << nivel;
		cout << endl << "Arma: " << arma;
		cout << endl << "Armura: " << armura;
		cout << endl << "Rol: " << rol;
		cout << endl << "Talent: " << talent;
	}
};

const char* afisZona(Zona z) {
	switch (z) {
	case Padure: return "Forest";
	case Desert: return "Desert";
	case Tundra: return "Swamp";
	case Vulcan: return "Vulcan";
	case Castel: return "Castel";
	}
}

const char* afisRol(Rol r) {
	switch (r) {
	case Razboinic: return "Razboinic";
	case Vrajitor: return "Vrajitor";
	case Arcas: return "Arcas";
	}
}

const char* afisTalent(Talent t) {
	switch (t) {
	case Agil: return "Agil";
	case Indemanat: return "Indemanat";
	case Oportunist: return "Oportunist";
	case Academic: return "Academic";
	}
}

class inamic {
	string nume;
	float viata;
	float atac;
};

class Nivel : public inamic {
	int nrNivel, dificultate;
	Zona zona;

public:
	Nivel(int nrNivel, int dificultate){
		this->nrNivel = nrNivel;
		this->dificultate = dificultate;
	}

	void PrezNivel() {
		cout << endl << "[Nivelul " << this->nrNivel<<"]";
		cout << endl << "[Zona:  " << this->zona << "]";
		if (zona == 1) {
			cout << endl << "[Auzi cum vantul trece prin frunzele copacilor pe masura ce batalia se intensifica.]";
		}
		else if (zona == 2) {
			cout << endl << "[De la simturile ascutite de adrenalina, simti cum soarele iti arde pielea.]";
		}else if (zona == 3) {
			cout << endl << "[Sangele din vene care a inceput sa fluxeze mai repede iti aduce adapost in potriva frigului.]";
		}else if (zona == 4) {
			cout << endl << "[Caldura nu te mai afecteaza la fel de mult cand de gandesti cat de aproape esti de final.]";
		}else if (zona == 5) {
			cout << endl << "[Esti doar la un pas departe de a salva lumea!]";
		}

		//cout inamici
	}

	~Nivel() {};
};

void OptiuniLupta() {
	int alegere;
	cout << endl << "[Ce alegi sa faci?]";
	cout << endl << "[1] Atac";
	cout << endl << "[2] Abilitate";
	cout << endl << "[3] Iteme";
	cout << endl << "[4] Pauza";
	cout << endl << "[0] Quit";
	cin >> alegere;
	//switch (alegere) {
	//case 1:
	//	cout << endl << "Alege inamicul!";
	//	cout << endl << "Ataci!";
	//	break;
	//case 2:
	//case 3:
	//case 4:
	//case 0:
	//}
}

void StartJoc() {
	cout << endl << "A inceput jocul!";
	int i, j;
	for (i = 1;i <= 25;i++) {
		j = i * 0.5;
		Nivel nivel(i, j);
		nivel.PrezNivel();
		OptiuniLupta();
	}
}
void CrearePersonaj() {
	string nume;
	int alegere, ident=1;
	cout << "Introdu numele: ";
	getline(cin, nume);
	cout << endl << "Alege rolul: ";
	cout << endl << "[1]Razboinic: foloseste sabii si scuturi";
	cout << endl << "[2]Vrajitor: foloseste magie si mana";
	cout << endl << "[3]Arcas: foloseste arcuri si sageti";
	cout << endl << "Introduce alegerea: ";
	cin >> alegere;
	Rol rolul;
	switch (alegere) {
	case 1:
		rolul = Razboinic;
		break;
	case 2:
		rolul = Vrajitor;
		break;
	case 3:
		rolul = Arcas;
		break;
	default:
		cout << "Alegere invalida";
		break;
	}
	cout << endl << "Alege talentul: ";
	cout << endl << "[1]Agil: sansa de 15% s-a evadezi un atac";
	cout << endl << "[2]Indemanat: sansa de 20% s-a primesti bani in plus";
	cout << endl << "[3]Oportunist: sansa de 10% s-a lovesti un atac critic";
	cout << endl << "[4]Academic: sansa de 40% s-a primesti un mana inapoi in plus la inceput fiecarei runde";
	cout << endl << "Introduce alegerea: ";
	cin >> alegere;
	Talent talentul;
	switch (alegere) {
	case 1:
		talentul = Agil;
		break;
	case 2:
		talentul = Indemanat;
		break;
	case 3:
		talentul = Oportunist;
		break;
	case 4:
		talentul = Academic;
		break;
	default:
		cout << "Alegere invalida";
		break;
	}
	cout << endl << "Confirma alegerile: ";
	cout << endl << "Nume: " << nume;
	cout << endl << "Rol: " << afisRol(rolul);
	cout << endl << "Talent: " << afisTalent(talentul);
	cout << endl << "[1]Da";
	cout << endl << "[2]Nu";
	cout << endl << "Introduce alegerea: ";
	cin >> alegere;
	switch (alegere) {
	case 1: {
		cout << endl << "Alegerea a fost confirmata!";
		ident++;
		jucator Erou(ident, nume, 20, 1, "N/A", "N/A", rolul, talentul);
		StartJoc();
		break;
	}
	case 2:
		cout << endl << "Alegerea a fost anulata!";
		break;
	}
}

void Menu() {
	cout << "--Aventura Orientata pe Obiect!--";
	cout << endl << "[1] Incepe jocul";
	cout << endl << "[2] Continua jocul";
	cout << endl << "[3] Vizualizare Saves";
	cout << endl << "[9] Sterge Saves";
	cout << endl << "[0] Iesire";
	cout << endl << "Introduce alegerea: ";

	int alegere;
	cin >> alegere;
	switch (alegere) {
	case 1: {
		CrearePersonaj();
	}
	case 2:

	case 3:

	case 9:

	case 0:
		cout << "hai pa";
		break;
	default:
		cout << "Alegere invalida";
		break;
	}
}
int jucator::nrSaves = 0;

int main() {
	Menu();
}