#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Contingut {
private:
	string nom;
	int duracio;
	string genere;
	int any;
	int edatMinima;
public:

};

class Pel·licula {
private:
	int duracioMinuts;
	bool teEscenaPoscredits;
public:
};

class Serie {
private:
	int numTemporades;
	int episodisPerTemporada;
	int duracioMitjanaEpisodi;
public:
};

class Director {
private:
	string nom;
	string nacionalitat;
	int numPremis;
public:
};

class UsuariAplicació {
private:
	string id;
	string email;
	string plaSubscripcio;
public:
};

class Perfil {
private:
	string nom;
	string llistaPreferits;
public:
};

class SessioVisualitzacio {
private:
	string idSessio;
	Contingut* cont;
	int minutActual;
	bool Contingutcompletat;
public:
};

class Plataforma {
private:
	string nom;
	vector<Contingut&>cataleg;
	vector<Director&>directors;
	vector<UsuariAplicació&> usuaris;
public:
};
//hhh