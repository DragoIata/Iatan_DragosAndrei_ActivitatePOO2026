#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <list>
#include <stack>
#include <map>

using namespace std;

class ExceptieCustom : public exception {
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Producator {
private:
	string nume;
	string tara;
public:
	Producator(string nume = "N/A", string tara = "RO") :nume(nume), tara(tara) {};

	string getNume() const {
		return this->nume;
	}
	
	string getTara() const {
		return this->tara;
	}

	void setNume(string nume) {
		this->nume = nume;
	}
	
	void setTara(string tara) {
		this->tara = tara;
	}
};

class Produs {
protected:
	const int id;
	string denumire;
	float pret;
public:
	static const float PRET_MINIM;
	Produs() :id(0), denumire("laptop"), pret(5000) {

	}

	Produs(int idP, string denumireP, float pretP) :id(idP), denumire(denumireP), pret(pretP) {
		if (pret < PRET_MINIM) {
			throw ExceptieCustom("Pretul este prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Denumire: " << this->denumire;
		cout << endl << "Pret: " << this->pret;
	}

	~Produs() {
	}

	virtual float getProcentReducere() = 0;
};

const float Produs::PRET_MINIM = 1;

class ProdusRedus : public Produs {
private:
	float procentReducere;
	Producator producator;
public:
	ProdusRedus() :Produs(), procentReducere(10), producator() {}
	
	ProdusRedus(int id, string denumire, float pret, float procentReducere, string numeProducator, string taraProducator) :Produs(id, denumire, pret), procentReducere(procentReducere), producator(numeProducator, taraProducator){}
	
	void afisare() override{
		this->Produs::afisare();
		cout << endl << "Procent reducere: " << this->procentReducere;
		cout << endl << "Nume producator: " << this->producator.getNume();
		cout << endl << "Tara producator: " << this->producator.getTara();
	}

	float getProcentReducere() {
		return this->procentReducere;
	}

	ProdusRedus& operator=(const ProdusRedus& other) {
		if (this != &other) {
			this->denumire = other.denumire;
			this->pret = other.pret;
			this->procentReducere = other.procentReducere;
			this->producator.setNume(other.producator.getNume());
			this->producator.setTara(other.producator.getTara());
		}
		return *this;
	}

	friend ofstream& operator<<(ofstream& fout, const ProdusRedus& pr) {
		fout << pr.id << " " << pr.denumire << " " << pr.pret << " " << pr.procentReducere << " " << pr.producator.getNume() << " " << pr.producator.getTara() << endl;
		return fout;
	}

	void serializareBinara(ofstream& fout) {
		//fout.write((char*)&this->id, sizeof(this->id));
		fout.write(reinterpret_cast<const char*>(&this->id), sizeof(this->id)); //sizeof(int)

		int lungimeDenumire = this->denumire.size();
		fout.write(reinterpret_cast<const char*>(&lungimeDenumire), sizeof(lungimeDenumire));
		fout.write(this->denumire.c_str(), sizeof(this->denumire[0]) * lungimeDenumire); //sizeof(char)

		fout.write(reinterpret_cast<const char*>(&this->pret), sizeof(this->pret)); //sizeof(float)

		fout.write(reinterpret_cast<const char*>(&this->procentReducere), sizeof(this->procentReducere)); //sizeof(float);

		int lungimeNume = this->producator.getNume().size();
		fout.write(reinterpret_cast<const char*>(&lungimeNume), sizeof(lungimeNume));
		fout.write(this->producator.getNume().c_str(), sizeof(this->producator.getNume()[0]) * lungimeNume); //sizeof(char);

		int lungimeTara = this->producator.getTara().size();
		fout.write(reinterpret_cast<const char*>(&lungimeTara), sizeof(lungimeTara));
		fout.write(this->producator.getTara().c_str(), sizeof(this->producator.getTara()[0]) * lungimeTara); //sizeof(char);
	}

	friend ifstream& operator>>(ifstream& fin, ProdusRedus& pr){
		int id;
		string denumire;
		float pret;
		float procentReducere;
		string numeProducator;
		string taraProducator;

		if (fin >> id >> denumire >> pret >> procentReducere >> numeProducator >> taraProducator) {
			ProdusRedus copieProdusRedus(id, denumire, pret, procentReducere, numeProducator, taraProducator);
			pr = copieProdusRedus;
		}
		return fin;
	}

	void deserializareBinara(ifstream& fin) {
		int id;
		int lungimeDenumire;
		string denumire;
		float pret;
		float procentReducere;
		int lungimeNume;
		string numeProducator;
		int lungimeTara;
		string taraProducator;

		fin.read(reinterpret_cast<char*>(&id), sizeof(id));

		fin.read(reinterpret_cast<char*>(&lungimeDenumire), sizeof(lungimeDenumire));
		denumire.resize(lungimeDenumire);
		//fin.read(reinterpret_cast<char*>(&denumire[0]), sizeof(char) * lungimeDenumire);
		fin.read(denumire.data(), sizeof(denumire[0]) * lungimeDenumire);

		fin.read(reinterpret_cast<char*>(&pret), sizeof(pret));
		
		fin.read(reinterpret_cast<char*>(&procentReducere), sizeof(procentReducere));

		fin.read(reinterpret_cast<char*>(&lungimeNume), sizeof(lungimeNume));
		numeProducator.resize(lungimeNume);
		//fin.read(reinterpret_cast<char*>(&numeProducator[0]), sizeof(char) * lungimeNume);
		fin.read(numeProducator.data(), sizeof(numeProducator[0]) * lungimeNume);

		fin.read(reinterpret_cast<char*>(&lungimeTara), sizeof(lungimeTara));
		taraProducator.resize(lungimeTara);
		//fin.read(reinterpret_cast<char*>(&taraProducator[0]), sizeof(char) * lungimeTara);
		fin.read(taraProducator.data(), sizeof(taraProducator[0]) * lungimeTara);

		if (fin) {
			ProdusRedus copieProdusRedus(id, denumire, pret, procentReducere, numeProducator, taraProducator);
			*this = copieProdusRedus;
		}
	}

	bool operator<(const ProdusRedus& p) const {
		return this->pret < p.pret;
	}
};

template <typename T, typename Q>
class MathInterface {
public:
	virtual T adunare(T a, Q b) = 0;
	virtual T scadere(T a, T b) = 0;
	virtual T inmultire(T a, T b) = 0;
	virtual T impartire(T a, T b) = 0;
};

template <typename T, typename Q>
class MathOperation : public MathInterface<T, Q> {
public:
	T adunare(T a, Q b) {
		return a + b;
	}
	T scadere(T a, T b) {
		return a - b;
	}
	T inmultire(T a, T b) {
		return a * b;
	}
	T impartire(T a, T b) {
		if (b != 0) {
			return a / b;
		}
		else {
			throw ExceptieCustom("Numitorul nu poate fi 0!");
		}
	}
};

int main() {
	//try {
	//	Produs frigider(1, "Frigider", 0);
	//}
	//catch (ExceptieCustom e) {
	//	cout << endl << e.what();
	//}
	//
	//Produs frigider(1, "Frigider", 5000);
	//frigider.afisare();

	//ProdusRedus laptop(2, "Laptop", 6000, 10);
	//laptop.afisare();

	//Produs* vectorProduse[3];
	//vectorProduse[0] = new ProdusRedus(1, "Paine", 2, 10);
	//vectorProduse[1] = new ProdusRedus(2, "Peste", 15, 8);
	//vectorProduse[2] = new ProdusRedus(3, "Portocale", 10, 12);

	//for (int i = 0; i < 3; i++) {
	//	vectorProduse[i]->afisare();
	//	delete vectorProduse[i];
	//}
	//MathInterface* operation = new MathOperation();
	//cout << endl << operation->adunare(1, 2);

	ProdusRedus p1(1, "Mar", 2, 50, "FrateleCuMere", "Romania");
	ProdusRedus p2(2, "Pere", 3, 33, "SoraCuPere", "China");
	ProdusRedus p3(3, "Banane", 200, 1, "CaineleCuBananele", "Argentina");

	ofstream fout("produseproiect.txt");
	if (!fout.is_open()){
		throw ExceptieCustom("Nu a mers deschiderea fisierului pentru scriere!");
	}
	fout<<p1<<p2<<p3;
	fout.close();

	ifstream fin("produseproiect.txt");
	if (!fin.is_open()) {
		throw ExceptieCustom("Nu a mers deschiderea fisierului pentru citire!");
	}

	ProdusRedus produsCitit;
	cout << endl << endl << "Citite din fisier: " << endl;
	while (fin >> produsCitit) {
		produsCitit.afisare();
		cout << endl;
	}
	fin.close();

	cout << endl << "==binar==" << endl;

	ofstream foutBinar("produseproiect.bin", ios::binary);
	if (!foutBinar.is_open()) {
		throw ExceptieCustom("Nu a mers deschiderea fisierului pentru scriere binara!");
	}
	p1.serializareBinara(foutBinar);
	p2.serializareBinara(foutBinar);
	p3.serializareBinara(foutBinar);
	foutBinar.close();

	ifstream finBinar("produseproiect.bin", ios::binary);
	if (!finBinar.is_open()) {
		throw ExceptieCustom("Nu a mers deschiderea fisierului pentru citire binara!");
	}

	ProdusRedus produsCititBinar;
	cout << endl << endl << "Citite din fisierul binar: " << endl;
	
	while(finBinar.peek()!=EOF){
		produsCititBinar.deserializareBinara(finBinar);
		if (!finBinar) break;
		produsCititBinar.afisare();
		cout << endl;
	}
	finBinar.close();

	MathInterface<int, int>* operationInt = new MathOperation<int, int>();
	cout << endl << operationInt->adunare(1, 2);
	delete operationInt;

	MathInterface<double, double>* operationDouble = new MathOperation<double, double>();
	cout << endl << operationDouble->inmultire(1.5, 2.5);
	delete operationDouble;

	MathInterface<double, int>* operationDoubleInt = new MathOperation<double, int>();
	cout << endl << operationDoubleInt->adunare(1.55, 8);
	delete operationDoubleInt;

	cout << endl << "==vector==" << endl;
	vector<int> v;
	v.push_back(10);
	v.push_back(20);
	v.push_back(30);
	for (unsigned int i = 0;i < v.size(); i++) {
		//cout<<v[i]<<" ";
		cout << v.at(i) << " ";
	}
	cout << endl;
	v.pop_back();

	for (vector<int>::iterator it = v.begin(); it != v.end(); it++) {
		cout << *it << " ";
	}
	cout << endl;

	cout << endl << "==list==" << endl;
	list<double> l;
	l.push_back(10.25);
	l.push_back(20.5);
	l.push_back(30.75);

	for (list<double>::iterator it = l.begin(); it != l.end(); it++) {
		cout << *it << " ";
	}
	cout << endl;

	cout << endl << "==set==" << endl;
	set<int> s;
	s.insert(30);
	s.insert(20);
	s.insert(10);

	for (set<int>::iterator it = s.begin(); it != s.end(); it++) {
		cout << *it << " ";
	}
	cout << endl;

	set<ProdusRedus> s2;
	s2.insert(p2);
	s2.insert(p1);
	s2.insert(p3);
	for (ProdusRedus p : s2) {
		p.afisare();
	}
	cout << endl;

	cout << endl << "==map==" << endl;

	map<int, string> m;
	m.insert(make_pair(504, "Arthur"));
	m.insert(pair<int, string>(310, "Lancelot"));
	m.insert({ 101, "Galahad" });

	cout << endl << m[504] << " " << m[310] << " " << m[101] << endl;

	cout << endl << "==stack==" << endl;
	stack<int> st;
	st.push(10);
	st.push(20);
	st.push(30);

	while (!st.empty()) {
		cout << st.top() << endl;
		st.pop();
	}

	return 0;
}