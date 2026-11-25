#include<iostream>
#include<fstream>

using namespace std;

class Magazin {
	int nrAlimente;
	string* pAlimente;
	char* pDenumire;
	double datorii;

public:

	Magazin() {
		this->nrAlimente = 0;
		this->pAlimente = nullptr;
		this->pDenumire = new char[strlen("unknown") + 1];
		strcpy(this->pDenumire, "unknown");
		this->datorii = 0.0;
	}


	Magazin(int nrAlimente, string* pAlimente, const char* pDenumire, double datorii) {
		this->nrAlimente = nrAlimente;

		this->pAlimente = new string[nrAlimente];
		for (int i = 0;i < nrAlimente;i++) {
			this->pAlimente[i] = pAlimente[i];
		}

		this->pDenumire = new char[strlen(pDenumire) + 1];
		strcpy(this->pDenumire, pDenumire);

		this->datorii = datorii;
	}

	Magazin(const Magazin& m) {
		this->nrAlimente = m.nrAlimente;

		this->pAlimente = new string[m.nrAlimente];
		for (int i = 0;i < m.nrAlimente;i++) {
			this->pAlimente[i] = m.pAlimente[i];
		}

		this->pDenumire = new char[strlen(m.pDenumire) + 1];
		strcpy(this->pDenumire, m.pDenumire);

		this->datorii = m.datorii;
	}

	~Magazin() {
		if (this->pAlimente != nullptr) {
			delete[] this->pAlimente;
		}

		if (this->pDenumire != nullptr) {
			delete[] this->pDenumire;
		}
	}

	//OPERATORI

	//op =
	Magazin& operator=(const Magazin& m) {
		if (this != &m) {
			this->nrAlimente = m.nrAlimente;

			delete[] this->pAlimente;
			this->pAlimente = new string[m.nrAlimente];
			for (int i = 0;i < m.nrAlimente;i++) {
				this->pAlimente[i] = m.pAlimente[i];
			}

			delete[] this->pDenumire;
			this->pDenumire = new char[strlen(m.pDenumire) + 1];
			strcpy(this->pDenumire, m.pDenumire);

			this->datorii = m.datorii;
		}

		return *this;
	}

	//op <<
	friend ostream& operator<<(ostream& out, const Magazin& m) {
		out << "Denumire = " << m.pDenumire << "; datorii = " << m.datorii
			<< "; Nr. Alimente = " << m.nrAlimente;

		if (m.nrAlimente > 0) {
			out << "; Alimente: " << endl;
		}

		for (int i = 0;i < m.nrAlimente;i++) {
			out << "pAlimente[" << i << "] = " << m.pAlimente[i] << "; ";
		}
		out << endl;

		return out;
	}

	friend istream& operator>>(istream& in, Magazin& m) {
		char aux[100];
		cout << "Denumire = "; in.getline(aux, 100);

		delete[] m.pDenumire;
		m.pDenumire = new char[strlen(aux) + 1];
		strcpy(m.pDenumire, aux);

		cout << "Datorii = "; in >> m.datorii;

		cout << "Nr. Alimente = "; in >> m.nrAlimente;

		in.ignore(); //puneti asta cand ramane in buffer un \n de la linia de mai sus

		delete[] m.pAlimente;
		m.pAlimente = new string[m.nrAlimente];
		for (int i = 0;i < m.nrAlimente;i++) {
			cout << "pAlimente[" << i << "] = ";

			in.getline(aux, 100);

			m.pAlimente[i] = aux;
		}

		return in;
	}

	//op << pt fisiere text
	friend ofstream& operator<<(ofstream& out, const Magazin& m) {
		out << m.pDenumire << endl << m.datorii << endl << m.nrAlimente << endl;

		for (int i = 0;i < m.nrAlimente;i++) {
			out << m.pAlimente[i] << endl;
		}

		return out;
	}

	friend ifstream& operator>>(ifstream& in, Magazin& m) {
		char aux[100];
		in.getline(aux, 100);

		delete[] m.pDenumire;
		m.pDenumire = new char[strlen(aux) + 1];
		strcpy(m.pDenumire, aux);

		in >> m.datorii;

		in >> m.nrAlimente;

		in.ignore();

		delete[] m.pAlimente;
		m.pAlimente = new string[m.nrAlimente];
		for (int i = 0;i < m.nrAlimente;i++) {
			in.getline(aux, 100);

			m.pAlimente[i] = aux;
		}

		return in;
	}

	//fisiere binare
	void scrieInFisierBinar(ofstream& out) {
		int dim = strlen(pDenumire) + 1;//+1 pt \0
		out.write((char*)&dim, sizeof(dim));

		out.write(pDenumire, dim);

		out.write((char*)&datorii, sizeof(datorii));

		out.write((char*)&nrAlimente, sizeof(nrAlimente));

		for (int i = 0;i < nrAlimente;i++) {
			dim = pAlimente[i].size() + 1;
			out.write((char*)&dim, sizeof(dim));
			out.write(pAlimente[i].c_str(), dim);
		}
	}

	void citireDinFisierBinar(ifstream& in) {
		int dim = 0;
		in.read((char*)&dim, sizeof(dim));

		char aux[100];
		in.read(aux, dim);


		delete[] pDenumire;
		pDenumire = new char[dim];
		strcpy(pDenumire, aux);

		in.read((char*)&datorii, sizeof(datorii));

		in.read((char*)&nrAlimente, sizeof(nrAlimente));

		delete[] pAlimente;
		pAlimente = new string[nrAlimente];
		for (int i = 0;i < nrAlimente;i++) {
			in.read((char*)&dim, sizeof(dim));
			in.read(aux, dim);
			pAlimente[i] = aux;
		}
	}
	//op unari
	//op ++ preincrementare
	Magazin& operator++() { //va incrementa datoriile cu 100lei
		datorii += 100;

		return *this;
	}

	//op ++ postincrementare
	Magazin operator++(int) { //va incrementa datoriile cu 50lei
		Magazin aux(*this);
		datorii += 50;

		return aux;
	}

	//op +
	double operator+(double datorieNoua) {
		return this->datorii + datorieNoua;
	}

	double operator+(Magazin m) {
		return this->datorii + m.datorii;
	}

	friend double operator+(double datorieNoua, Magazin m) {
		return datorieNoua + m.datorii;
	}

	//op []
	string operator[](int index) {
		if (index < 0 || index >= nrAlimente) {
			throw exception("indexul dat este < 0 sau > nrAlimente");
		}

		return pAlimente[index];
	}

	//op !
	bool operator!() {
		return nrAlimente == 0;
	}

	//op cast implicit + explicit - nu merge acum pt ca intra in conflict cu op + => double operator+(Magazin m)

	//se testeaza:
	// double x = h4; //cast implicit
	// aceasta implementare merge si pe explicit si implicit
	//operator double() {
	//	return datorii;
	//}

	//op cast explicit
	explicit operator double() {
		return datorii;
	}

	//caz simplu
	bool operator==(double datorii) {
		return this->datorii == datorii;
	}

	//caz complex (deep check)
	bool operator==(Magazin m) {
		bool isEqual = this->datorii == m.datorii && this->nrAlimente == m.nrAlimente;

		if (!isEqual) return false;

		for (int i = 0;i < nrAlimente;i++) {
			if (this->pAlimente[i] != m.pAlimente[i]) return false;
		}

		if (strcmp(this->pDenumire, m.pDenumire) != 0) return false;

		return true;
	}

	//op +=
	//caz mai simplu

	//returnam o referinta la obiect pentru a rezolva si cazul: ((m4 += 100) += 200) += 300;
	//merge si cu void daca vreti sa nu acoperiti cazul de mai sus adica doar: m4+=100;
	Magazin& operator+=(double crestereDatorii) {
		datorii += crestereDatorii;

		return *this;
	}

	//caz mai complex
	Magazin& operator+=(string alimentNou) {
		string* pAux = new string[nrAlimente + 1];

		for (int i = 0;i < nrAlimente;i++) {
			pAux[i] = pAlimente[i];
		}

		pAux[nrAlimente] = alimentNou;

		delete[] pAlimente;

		pAlimente = pAux;
		nrAlimente++;

		return *this;
	}

	Magazin& operator-=(string alimentDeEliminat) {
		int countDetectii = 0;
		for (int i = 0;i < nrAlimente;i++) {
			if (pAlimente[i] == alimentDeEliminat) countDetectii++;
		}

		string* pAux = new string[nrAlimente - countDetectii];

		int k = 0;
		for (int i = 0;i < nrAlimente;i++) {
			if (pAlimente[i] != alimentDeEliminat) pAux[k++] = pAlimente[i];
		}

		delete[] pAlimente;

		pAlimente = pAux;
		nrAlimente -= countDetectii;

		return *this;
	}

	//op ()
	Magazin& operator()(int pozitieAlimentDeEliminat) {
		if (pozitieAlimentDeEliminat < 0 || pozitieAlimentDeEliminat >= nrAlimente) {
			cout << "pozitieAlimentDeEliminat este < 0 sau >= nrAlimente\n";
			return *this;
		}

		string* pAux = new string[nrAlimente - 1];

		int k = 0;
		for (int i = 0;i < nrAlimente;i++) {
			if (i != pozitieAlimentDeEliminat) pAux[k++] = pAlimente[i];
		}

		delete[] pAlimente;

		pAlimente = pAux;
		nrAlimente--;


		return *this;
	}
};

int main() {
	Magazin m1;
	Magazin m2(2, new string[2]{ "apa", "pepsi" }, "Magazin ASE", 2222.55);

	cout << m1 << endl << endl << m2 << endl;


	//op ++
	cout << "op ++\n";
	cout << ++m2 << endl;
	cout << m2++ << endl;
	cout << m2 << endl;

	//op +
	double calcul = m2 + 1000;
	cout << "calcul = " << calcul << endl;

	Magazin m3(3, new string[3]{ "bere", "paine", "ciocolata" }, "Magazin LUCA", 1500);
	cout << "datoriile pe 2 magazine = " << m2 + m3 << endl;

	double calcul2 = 3000 + m3;
	cout << "calcul2 = " << calcul2 << endl << endl;

	//op []
	cout << "op[]: " << m3[1] << endl << endl;

	//op ! (negatie)
	if (!m3) {
		cout << "m3 NU are elemente in vector\n";
	}
	else {
		cout << "m3 are elemente in vector\n";
	}

	//op ==
	Magazin m4 = m3;
	if (m3 == m4) {
		cout << "op == : m3==m4\n";
	}
	else {
		cout << "op == : m3!=m4\n";
	}

	//op +=
	((m4 += 100) += 200) += 300;
	cout << "\nop += :\n" << m4 << endl;

	((m4 += "nutella") += "lapte") += "paine";

	cout << "\nop += :\n" << m4 << endl;

	//op -=
	m4 -= "paine";
	cout << "\nop -= :\n" << m4 << endl;

	//op () - op functie
	cout << "\nop () :\n" << m4(2) << endl;


	//op cast explicit
	cout << "cast explicit => datorii M3: " << (double)m3 << endl;


	//exceptii
	try {
		cout << m4[-2];
	}
	catch (exception& e) {
		cout << "ai o eroare: " << e.what() << endl;
	}

	//poti arunca orice
	try {
		throw 1;//poti arunca un int/double/string/pointer/obiect de-al tau etc
		throw 2.2;
	}
	catch (int x) {
		cout << "s a aruncat eroarea de tip int: " << x << endl;
	}
	catch (double y) {
		cout << "s a aruncat eroarea de tip double: " << y << endl;
	}


	//fisiere text si binare

	//flag-uri
	//ios::app - adauga informatii la un fisier existent sau il va crea daca nu exista
	//ios::nocreate - deschide fisierul daca exista deja.
	//ios::in - pt citire dintr-un fisier
	//ios::out - scriere intr-un fisier
	//ios::trunc - sterge tot din fisier inainte sa scrii in el 
	//ios::noreplace - doar pt a crea un nou fisier
	//ios::ate - deschide fisierul si merge la sfarsitul lui - fol pt adaugare informatii la final
	//ios::binary - fisierul deschis va contine doar informatii binare

	ofstream magazinOut("magazine.txt");

	if (magazinOut.is_open()) {
		magazinOut << m3 << m4;
		magazinOut.close();
	}
	else {
		cout << "Fisierul magazine.txt nu poate fi deschis pentru scriere.\n";
	}

	ifstream magazinIn("magazine.txt");

	if (magazinIn.is_open()) {
		Magazin temp1, temp2;
		magazinIn >> temp1 >> temp2;
		cout << "\nmagazine din fisier text\n\n";
		cout << temp1 << temp2 << endl << endl;
		magazinIn.close();
	}
	else {
		cout << "Fisierul magazine.txt nu poate fi deschis pentru citire.\n";
	}

	//fisire binare
	ofstream magazinBinarOut("magazine.bin", ios::binary);

	if (magazinBinarOut.is_open()) {
		m3.scrieInFisierBinar(magazinBinarOut);
		m4.scrieInFisierBinar(magazinBinarOut);

		magazinBinarOut.close();
	}
	else {
		cout << "Fisierul magazine.bin nu poate fi deschis pentru scriere.\n";
	}

	ifstream magazinBinarIn("magazine.bin", ios::binary);

	if (magazinBinarIn.is_open()) {
		Magazin temp1, temp2;
		temp1.citireDinFisierBinar(magazinBinarIn);
		temp2.citireDinFisierBinar(magazinBinarIn);

		cout << "\nmagazine din fisier binar\n\n";
		cout << temp1 << temp2 << endl << endl;
		magazinBinarIn.close();
	}
	else {
		cout << "Fisierul magazine.bin nu poate fi deschis pentru citire.\n";
	}

	//op >> si <<

	cout << "op >>\n";
	Magazin m9;
	cin >> m9;
	cout << m9 << endl;
}