#include<iostream>

using namespace std;

class Animal {
	int varsta;
protected:
	string culoare;
	string specie;
public:
	double kg;

	Animal() {
		this->varsta = 0;
		this->culoare = "unknown";
		this->specie = "unknown";
		this->kg = 0.0;
	}

	Animal(int varsta, string culoare, string specie, double kg) {
		this->varsta = varsta;
		this->culoare = culoare;
		this->specie = specie;
		this->kg = kg;
	}

	friend ostream& operator<<(ostream& out, const Animal& a) {
		out << "Varsta = " << a.varsta << " culoare = " << a.culoare << " specie = " << a.specie
			<< " kg = " << a.kg << endl;

		return out;
	}

	friend istream& operator>>(istream& in, Animal& a) {
		cout << "Varsta = "; in >> a.varsta;
		cout << "Culoare = "; in >> a.culoare;
		cout << "Specie = "; in >> a.specie;
		cout << "Kg = "; in >> a.kg;

		return in;
	}

	~Animal() {
		cout << "s a distrus animalul\n";
	}

	int getVarsta() {
		return varsta;
	}

	void setVarsta(int x) {
		varsta = x;
	}
};

//mostenire - is A
class Caine : public Animal {
	bool guardDog;
public:
	Caine() :Animal() {
		//Alte operatii pt clasa Caine
		this->guardDog = false;
	}

	Caine(int varsta, string culoare, string specie, double kg, bool guardDog)
		:Animal(varsta, culoare, specie, kg) {
		//Alte operatii pt clasa Caine
		this->guardDog = guardDog;
	}

	Caine(const Caine& c) :Animal(c) {
		//Alte operatii pt clasa Caine
		this->guardDog = c.guardDog;
	}

	Caine& operator=(const Caine& c) {
		if (this != &c) {
			Animal::operator=(c);
			//Alte operatii pt clasa Caine
			this->guardDog = c.guardDog;
		}
		return *this;
	}

	~Caine() {
		//Destructorul din copil se apeleaza primul si dupa cel din parinte
		cout << "s a distrus cainele\n";
	}

	friend ostream& operator<<(ostream& out, const Caine& c) {
		out << (Animal&)c;

		//Alte operatii pt clasa Caine
		out << "Guard dog = " << (c.guardDog ? "DA" : "NU");

		return out;
	}

	friend istream& operator>>(istream& in, Caine& c) {
		in >> (Animal&)c;

		//Alte operatii pt clasa Caine
		cout << "Guard dog = "; in >> c.guardDog;

		return in;
	}
};



class Pisica {
public:
};

int main() {
	Animal a1;
	Animal a2;

	Caine c1;
	cout << c1 << endl;
	cin >> c1;
	cout << c1 << endl;

	return 0;
}