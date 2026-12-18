#include<iostream>

using namespace std;

//exceptii custom
class Minim5CaractereException : public exception {
public:

	char const* what() const override
	{
		return "Minim5CaractereException - trebuie sa ai minim 5 caractere";
	}
};


// Polimorfism = override & overload 

// Interfete - o interfata este o clasa ce contine doar fct virtuale pure
class INormeLegale {
	virtual int luniPanaLaExpirare() = 0; // fct virtuala pura - esti obligat sa o impl in clasele derivate
	virtual int varstaRecomandata() = 0;
};


// Clasa de baza - clasa abstracta -> pt ca are cel putin o fct virtuala pura
// Clasele abstracte NU pot fi instantiate.
class Machiaj :public INormeLegale {
	string brand;
protected:
	string codProdus;
	string dataExpirare;
public:
	string culoare;

	Machiaj() {
		this->brand = "unknown brand";
		this->codProdus = "unknown codProdus";
		this->dataExpirare = "unknown dataExpirare";
		this->culoare = "unknown culoare";
	}

	Machiaj(string brand, string codProdus, string dataExpirare, string culoare) {
		this->brand = brand;
		this->codProdus = codProdus;
		this->dataExpirare = dataExpirare;
		this->culoare = culoare;
	}

	virtual ~Machiaj() {
		cout << "S a distrus un machiaj\n";
	}

	friend ostream& operator<<(ostream& out, const Machiaj& m) {
		out << "Brand = " << m.brand << " cod produs = " << m.codProdus << " data expirare = "
			<< m.dataExpirare << " culoare = " << m.culoare << endl;

		return out;
	}

	friend istream& operator>>(istream& in, Machiaj& m) {
		cout << "Brand = "; in >> m.brand;
		cout << "Cod produs = "; in >> m.codProdus;
		cout << "Data expirare = ";in >> m.dataExpirare;
		cout << "Culoare = "; in >> m.culoare;

		return in;
	}

	string getBrand() {
		return brand;
	}

	void setBrand(string brand) {
		this->brand = brand;
	}

	void setCodProdus(string codProdus) {
		if (codProdus.length() < 5) {
			throw Minim5CaractereException();
		}
		this->codProdus = codProdus;
	}

	virtual double calculPretBlackFriday() {
		return 200.5;
	}

	int luniPanaLaExpirare() override {
		return 12;
	}

	int varstaRecomandata() override {
		return 18;
	}

	virtual string modDeReciclare() = 0; // fct virtuala pura - esti obligat sa o impl in clasele derivate
};

//mostenire - is A
class Ruj : public Machiaj {
	string tip;//mat/lucios/cu sclipici
public:
	Ruj() :Machiaj() {
		//Alte operatii pt clasa Ruj
		this->tip = "unknown tip";
	}

	Ruj(string brand, string codProdus, string dataExpirare, string culoare, string tip)
		:Machiaj(brand, codProdus, dataExpirare, culoare) {
		//Alte operatii pt clasa Ruj
		this->tip = tip;
	}

	Ruj(const Ruj& r) :Machiaj(r) {
		//Alte operatii pt clasa Ruj
		this->tip = r.tip;
	}

	~Ruj() {
		cout << "S a distrus un ruj\n";
	}

	Ruj& operator=(const Ruj& r) {
		if (this != &r) {
			Machiaj::operator=(r);

			//Alte operatii pt clasa Ruj
			this->tip = r.tip;
		}
		return *this;
	}

	friend ostream& operator<<(ostream& out, const Ruj& r) {
		out << (Machiaj&)r;

		//Alte operatii pt clasa Ruj
		out << "Tip = " << r.tip << endl;

		return out;
	}

	friend istream& operator>>(istream& in, Ruj& r) {
		in >> (Machiaj&)r;
		in >> ws;

		//Alte operatii pt clasa Ruj
		cout << "Tip = "; in >> r.tip;

		return in;
	}

	double calculPretBlackFriday() override {
		return 77.7;
	}

	string modDeReciclare() override {
		return "se arunca la metal";
	}
};



class Rimel : public Machiaj {

public:
	Rimel() :Machiaj() {
		//Alte operatii pt clasa Rimel
	}

	double calculPretBlackFriday() override {
		return 49.99;
	}

	int luniPanaLaExpirare() override {
		return 60;
	}

	string modDeReciclare() override {
		return "se arunca la plastice";
	}
};

int main() {
	//clasele abstracte nu pot fi instantiate
	//Machiaj m1;
	//cout << m1 << endl;

	Ruj ruj1, ruj2;
	cout << ruj1 << endl;

	Machiaj* m1 = &ruj1;

	//supraincarcare 
	// => doar numele functiei este la fel si parametrii pot fi in orice ordine si de orice tip

	//suprascriere - se aplica la mostenire
	// => antetul functiei trebuie sa fie acelasi mereu...diferenta este in ce o sa faca metoda (ai nevoie de functii virtuale)

	//early binding - are loc la compilare - reprezinta conceptul de overload 
	//late binding - are loc la runtime - reprezinta conceptul de override - se aplica la mostenire

	Machiaj* m2 = &ruj1;//upcasting
	Rimel rimel1, rimel2;

	Machiaj* m3 = &rimel1;//upcasting

	cout << "machiaj pret m1: " << m1->calculPretBlackFriday() << endl;
	cout << "ruj pret m2: " << m2->calculPretBlackFriday() << endl;
	cout << "rimel pret m3: " << m3->calculPretBlackFriday() << endl;


	//Machiaj m4 = ruj1;//slicing

	cout << "rimel luniPanaLaExpirare m3: " << m3->luniPanaLaExpirare() << endl;
	cout << "rimel varstaRecomandata m3: " << m3->varstaRecomandata() << endl;

	//testare pe vector de machiaje
	int n = 5;
	Machiaj** pMachiaje = new Machiaj * [n];
	pMachiaje[0] = &rimel1;
	pMachiaje[1] = m1;
	pMachiaje[2] = &rimel2;
	pMachiaje[3] = &ruj1;
	pMachiaje[4] = &ruj2;

	cout << "Afisare vector de pointeri de Machiaje\n";
	for (int i = 0;i < n;i++) {
		cout << "pret : " << pMachiaje[i]->calculPretBlackFriday() << endl;
	}

	try {
		ruj1.setCodProdus("1234");
	}
	catch (exception& e) {
		cout << e.what() << endl;
	}

	cin >> ruj1;
	cout << ruj1 << endl;

	delete[] pMachiaje;

	return 0;
}

