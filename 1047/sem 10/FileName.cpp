#include<iostream>

using namespace std;

class Machiaj {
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

	~Machiaj() {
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
};



class Rimel {

};

int main() {
	Machiaj m1;
	cout << m1 << endl;

	Ruj ruj1;
	cout << ruj1 << endl;

	cin >> ruj1;
		cout << ruj1 << endl;

	return 0;
}