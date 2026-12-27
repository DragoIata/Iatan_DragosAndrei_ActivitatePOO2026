#include <iostream>
#include <string>
#include <vector>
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
	int atk;
	int def;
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
		this->atk = 1;
		this->def = 1;
	}
	
	jucator(string nume, Rol rol, Talent talent, float viata = 20, int nivel = 1, string arma = "N/A", string armura = "N/A", int atk = 1, int def = 1) :id(++nrSaves) {
		this->nume = nume;
		this->viata = viata;
		this->nivel = nivel;
		this->arma = arma;
		this->armura = armura;
		this->rol = rol;
		this->talent = talent;
		this->atk = atk;
		this->def = def;
	}

	void afisare() const{
		cout << endl << "Id: " << id;
		cout << endl << "Nume: " << nume;
		cout << endl << "Viata: " << viata;
		cout << endl << "LVL: " << nivel;
		cout << endl << "Arma: " << arma;
		cout << endl << "Armura: " << armura;
		cout << endl << "Rol: " << rol;
		cout << endl << "Talent: " << talent;
		cout << endl << "Atac: " << atk;
		cout << endl << "Defensiva: " << def;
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
	return 0;
}

const char* afisRol(Rol r) {
	switch (r) {
	case Razboinic: return "Razboinic";
	case Vrajitor: return "Vrajitor";
	case Arcas: return "Arcas";
	}
	return 0;
}

const char* afisTalent(Talent t) {
	switch (t) {
	case Agil: return "Agil";
	case Indemanat: return "Indemanat";
	case Oportunist: return "Oportunist";
	case Academic: return "Academic";
	}
	return 0;
}

class inamic{
protected:
	string nume;
	float viata;
	int atk;
	int def;
	int level;
	
public:
	inamic(string nume, float viata, int atk, int def, int level) {
		this->nume = nume;
		this->viata = viata;
		this->atk = atk;
		this->def = def;
		this->level = level;
	}

	virtual void afisare() const {
		cout << endl << this->nume << ": LVL " << this->level<<"| HP "<<this->viata<<"| ATK: " << this->atk<< "| DEF: " << this->def;
	}

	virtual ~inamic() {}
};

class Goblin : public inamic {
public:
	Goblin(int nrNivel, int grad)
		: inamic("Goblin", 10.0f * grad, 1 * grad, 1 * grad, nrNivel) {
	}

	void afisare() const override{
		inamic::afisare();
		cout << endl << R"( 
         ================
        <==0==========0==>
         ================ 
        /====*======*====\
         =====**==**=====
         ======****======
             |      |    
		)";
	}
};

class Capcaun : public inamic {
public:
	Capcaun(int nrNivel, int grad)
		: inamic("Capcaun", 20.0f * grad, 2 * grad, 2 * grad, (int)(nrNivel * 1.2)) {
	}

	void afisare() const override {
		inamic::afisare();
		cout << endl << R"( 
         ==\==========/==
        <==0==========0==>
         ================ 
       ||======****======||
        V====**V==V**====V
         ====*======*====
             m      m    
		)";
	}
};

class Liliac : public inamic {
public:
	Liliac(int nrNivel, int grad)
		: inamic("Liliac", 7.5f * grad, 3 * grad, 1 * grad, (int)(nrNivel * 1.15)) {
	}

	void afisare() const override {
		inamic::afisare();
		cout << endl << R"( 
              ====
         |\ ==0==0== /|
         | \===VV===/ |
         |__\======/__|
              |  |
		)";
	}
};

class ScheleteMag : public inamic {
public:
	ScheleteMag(int nrNivel, int grad)
		: inamic("Schelete Mag", 12.5f * grad, 2 * grad, 1 * grad, (int)(nrNivel * 1.3)) {
	}

	void afisare() const override {
		inamic::afisare();
		cout << endl << R"( 
             __----*			
            /	 /
        -------------
         ===O===O===
         =====A===== *
        /=W=W=W=W=W=/|
         ==M=M=M=M==
            |   |
		)";
	}
};

class ScheleteUrias : public inamic {
public:
	ScheleteUrias(int nrNivel, int grad)
		: inamic("Schelete Urias", 30.0f * grad, 7 * grad, 5 * grad, nrNivel * 2) {
	}
	void afisare() const override {
		inamic::afisare();
		cout << endl << R"(
              =======
           =============         /\
         =====X=====X=====      / /
         =================     / /
         \=====o===o=====/    / /
          \=============/    / /
           |WWWWWWWWWWW|    / /
            \MMMMMMMMM/   =====
             ---------    //
           /===========\ //
		)";
	}
};

class Hydra : public inamic {
public:
	Hydra() : inamic("Hydra", 300, 25, 25, 100) {}
	void afisare() const override {
		if (viata > 200) {
			inamic::afisare();
			cout << endl << R"( 
		|\    |    /|    |\   WWWW   /|    |\    |    /|
		|===\===/===|    |============|    |===/===\===| zzzZZ
		|===O===O===|    |===0====0===|    |===-===-===|
		|===========|    |=*========*=|    |===========|
		|===VVVVV===|    |===x====x===|    |===/////===|
		|====^^^====|	 |====xxxx====|    |======||===|
		 \==========\     |==========|     /=======U==/
		  \==========\    |==========|    /==========/
		[Hydra-ul are trei capete.]
		[Unul sa fie un ucigas, unul sa fie monarh, unul sa fie dement]
		)";
		}
		else if (viata <= 200 && viata > 100) {
			inamic::afisare();
			cout << endl << R"( 
		|\   WWWW   /|    |\    |    /|
		|============|    |===/===\===| zzzZZ
		|===0====0===|    |===-===-===|
		|=*========*=|    |===========|
		|===x====x===|    |===/////===|
		|====xxxx====|    |======||===|
		 |==========|     /=======U==/
         |==========|    /==========/
		[Hydra-ul a fost slabit dupa pierderea unui cap!]
		[Nu il lasa sa il primeasca inapoi!]
		)";
		}else if (viata < 100) {
			inamic::afisare();
			cout << endl << R"( 
		|\   WWWW   /|
		|============|
		|===0====0===|
		|=*========*=|
		|===x====x===|
		|====xxxx====|
		 |==========|
		 |==========|
		[Monarhul e determinat sa isi pastreze coroana!]
		)";
		}
		
	}
};

const int sablon[25][6] = {
	{ 1,0,0,0,0,0 }, //1 - goblin
	{ 2,0,0,0,0,0 }, //2 - 2 goblini
	{ 0,1,0,0,0,0 }, //3 - capcaun
	{ 1,1,0,0,0,0 }, //4 - goblin, capcaun
	{ 0,2,0,0,0,0 }, //5 - 2 capcauni
	{ 3,0,0,0,0,0 }, //6 - 3 goblini
	{ 2,1,0,0,0,0 }, //7 - 2 goblini, capcaun
	{ 1,2,0,0,0,0 }, //8 - goblin, 2 capcauni
	{ 0,0,2,0,0,0 }, //9 - 2 lilieci
	{ 1,1,1,0,0,0 }, //10 - goblin, capcaun, liliac
	{ 0,2,1,0,0,0 }, //11 - 2 capcauni, liliac
	{ 1,0,0,1,0,0 }, //12 - goblin, schelete mag
	{ 0,1,1,1,0,0 }, //13 - capcaun, liliac, schelete mag
	{ 0,0,2,1,0,0 }, //14 - 2 lilieci, schelete mag
	{ 0,1,0,2,0,0 }, //15 - capcaun, 2 scheleti magi
	{ 0,0,0,0,1,0 }, //16 - schelete urias
	{ 2,0,0,0,1,0 }, //17 - 2 goblini, schelete urias
	{ 0,2,0,1,0,0 }, //18 - 2 capcauni, schelete mag
	{ 0,0,0,0,2,0 }, //19 - 2 scheleti uriasi
	{ 0,0,1,1,1,0 }, //20 - liliac, schelete mag, schelete urias
	{ 0,1,0,1,1,0 }, //21 - capcaun, schelete mag, schelete urias
	{ 0,0,0,1,2,0 }, //22 - schelete mag, schelete urias
	{ 0,0,3,0,0,0 }, //23 - 3 lilieci
	{ 0,0,0,0,3,0 }, //24 - 3 scheleti uriasi
	{ 0,0,0,0,0,1 }  //25 - hydra
};

class Nivel {
protected:
	int nrNivel, dificultate;
	Zona zona;
	vector<inamic*> inamici;

	void genereazaInamici() {
		int grad = (int)zona;
		const int* linie = sablon[nrNivel - 1];

		for (int i = 0; i < linie[0]; i++) inamici.push_back(new Goblin(nrNivel, grad));
		for (int i = 0; i < linie[1]; i++) inamici.push_back(new Capcaun(nrNivel, grad));
		for (int i = 0; i < linie[2]; i++) inamici.push_back(new Liliac(nrNivel, grad));
		for (int i = 0; i < linie[3]; i++) inamici.push_back(new ScheleteMag(nrNivel, grad));
		for (int i = 0; i < linie[4]; i++) inamici.push_back(new ScheleteUrias(nrNivel, grad));
		for (int i = 0; i < linie[5]; i++) inamici.push_back(new Hydra());
	}

public:
	Nivel(int nrNivel, int dificultate) {
		this->nrNivel = nrNivel;
		this->dificultate = dificultate;

		if (nrNivel >= 1 && nrNivel <= 5) {
			this->zona = Padure;
		}
		else if (nrNivel >= 6 && nrNivel <= 10) {
			this->zona = Desert;
		}
		else if (nrNivel >= 11 && nrNivel <= 15) {
			this->zona = Tundra;
		}
		else if (nrNivel >= 16 && nrNivel <= 20) {
			this->zona = Vulcan;
		}
		else if (nrNivel >= 21 && nrNivel <= 25) {
			this->zona = Castel;
		}

		genereazaInamici();
	}

	Nivel(const Nivel&) = delete;
	Nivel& operator=(const Nivel&) = delete;

	void PrezNivel() {
		cout << endl << "[Nivelul " << this->nrNivel << "]";
		cout << endl << "[Zona:  " << afisZona(this->zona) << "]";
		if (zona == 1) {
			cout << endl << "[Auzi cum vantul trece prin frunzele copacilor pe masura ce batalia se intensifica.]";
		}
		else if (zona == 2) {
			cout << endl << "[De la simturile ascutite de adrenalina, simti cum soarele iti arde pielea.]";
		}
		else if (zona == 3) {
			cout << endl << "[Sangele din vene care a inceput sa fluxeze mai repede iti aduce adapost in potriva frigului.]";
		}
		else if (zona == 4) {
			cout << endl << "[Caldura nu te mai afecteaza la fel de mult cand de gandesti cat de aproape esti de final.]";
		}
		else if (zona == 5) {
			cout << endl << "[Esti doar la un pas departe de a salva lumea!]";
		}

		cout << endl << "[Inamici: " << inamici.size() << "]";

		for (inamic* i : inamici) {
			i->afisare();
		}
	}

	~Nivel() {
		for (inamic* i : inamici) {
			delete i;
		}
	};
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
	int alegere;
	cout << "Introdu numele: ";
	getline(cin, nume);
	Rol rolul;
	bool valid;
	do {
		valid = true;
		cout << endl << "Alege rolul: ";
		cout << endl << "[1]Razboinic: foloseste sabii si scuturi";
		cout << endl << "[2]Vrajitor: foloseste magie si mana";
		cout << endl << "[3]Arcas: foloseste arcuri si sageti";
		cout << endl << "Introduce alegerea: ";
		cin >> alegere;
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
			valid = false;
			break;
		}
	} while (!valid);
	
	Talent talentul;
	do {
		valid = true;
		cout << endl << "Alege talentul: ";
		cout << endl << "[1]Agil: sansa de 15% s-a evadezi un atac";
		cout << endl << "[2]Indemanat: sansa de 20% s-a primesti bani in plus";
		cout << endl << "[3]Oportunist: sansa de 10% s-a lovesti un atac critic";
		cout << endl << "[4]Academic: sansa de 40% s-a primesti un mana inapoi in plus la inceput fiecarei runde";
		cout << endl << "Introduce alegerea: ";
		cin >> alegere;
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
			valid = false;
			break;
		}
	} while (!valid);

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
		jucator Erou(nume, rolul, talentul);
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
		break;
	}
	case 2:
		break;
	case 3:
		break;
	case 9:
		break;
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