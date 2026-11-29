#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Contingut {
private:
	int id;
	string titol;
	string genere;
	string sinopsi;
	int anyEstrena;
	int edatMinima;
	Director* director;
public:
	Contingut(int id, string titol, string genere,
		string sinopsi, int anyEstrena, int edatMinima, Director* director)
		: id(id), titol(titol), genere(genere), sinopsi(sinopsi),
		anyEstrena(anyEstrena), edatMinima(edatMinima), director(director) {}

	//metodes virtuals 
	virtual ~Contingut() = default;

	virtual int calcularDuracioTotal() const = 0;

	//metode virtual obtenirdetall FALTA


	int getId() const { return id; }
	string getTitol() const { return titol; }
	string getGenere() const { return genere; }
	string getSinopsi() const { return sinopsi; }
	int getAnyEstrena() const { return anyEstrena; }
	int getEdatMinima() const { return edatMinima; }
	Director* getDirector() const { return director; }
};

class Pel·licula: public Contingut {
private:
	int duracioMinuts;
	bool teEscenaPoscredits;
public:
	Pellicula(int id, string titol, string genere,
	 string sinopsi, int anyEstrena, int edatMinima, Director* director,
		int duracioMinuts, bool teEscenaPostcredits)
		: Contingut(id, titol, genere, sinopsi, anyEstrena, edatMinima, director),
		duracioMinuts(duracioMinuts), teEscenaPostcredits(teEscenaPostcredits) {
	}

	//falta obtenir detall virtual
	int  calcularDuracioTotal() const override {
		return duracioMinuts;
	}
	int getDuracioMinuts() const { return duracioMinuts; }
	bool getTeEscenaPostcredits() const { return teEscenaPostcredits; }

};

class Serie: public Contingut {
private:
	int numTemporades;
	int episodisPerTemporada;
	int duracioMitjanaEpisodi;
public:
	Serie(int id,  string& titol,  string genere,
		 string sinopsi, int anyEstrena, int edatMinima, Director* director,
		int numTemporades, int episodisPerTemporada, int duracioMitjanaEpisodi)
		: Contingut(id, titol, genere, sinopsi, anyEstrena, edatMinima, director),
		numTemporades(numTemporades), episodisPerTemporada(episodisPerTemporada),
		duracioMitjanaEpisodi(duracioMitjanaEpisodi) {
	}

	int calcularDuracioTotal() const override {
		return numTemporades * episodisPerTemporada * duracioMitjanaEpisodi;
	}

	//falta obtenir detall virtual

	int getNumTemporades() const { return numTemporades; }
	int getEpisodisPerTemporada() const { return episodisPerTemporada; }
	int getDuracioMitjanaEpisodi() const { return duracioMitjanaEpisodi; }
};

class Director {
private:
	int id;
	string nom;
	string nacionalitat;	
public:
	Director(int id, string nom, string nacionalitat)
		: id(id), nom(nom), nacionalitat(nacionalitat) {
	}

	int getId() const { return id; }
	string getNom() const { return nom; }
	string getNacionalitat() const { return nacionalitat; }

};

class UsuariAplicació {
private:
	int idUsuari;
	string email;
	string plaSubscripcio;
	vector<Perfil> perfils;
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
