#include <iostream>
#include <vector>
#include <string>
using namespace std;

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

	virtual string obtenirDetall() const{
		tring nomDir = "Desconegut";
		if (director) {
			nomDir = director->getNom();
		}
		
		return "[CONTINGUT] Titol: " + titol + " | Genere: " + genere + " | Director: " + nomDir;
	}

	int getId() const { return id; }
	string getTitol() const { return titol; }
	string getGenere() const { return genere; }
	string getSinopsi() const { return sinopsi; }
	int getAnyEstrena() const { return anyEstrena; }
	int getEdatMinima() const { return edatMinima; }
	Director* getDirector() const { return director; }
};

class Pellicula: public Contingut {
private:
	int duracioMinuts;
	bool teEscenaPoscredits;
public:
	Pellicula(int id, string titol, string genere,
	 string sinopsi, int anyEstrena, int edatMinima, Director* director,
		int duracioMinuts, bool teEscenaPostcredits)
		: Contingut(id, titol, genere, sinopsi, anyEstrena, edatMinima, director),
		duracioMinuts(duracioMinuts), teEscenaPoscredits(teEscenaPostcredits) {
	}

	string obtenirDetall() const override {
		string postCredits = "No";
		if (teEscenaPoscredits) {
			postCredits = "Si";
		}
	int  calcularDuracioTotal() const override {
		return duracioMinuts;
	}
	int getDuracioMinuts() const { return duracioMinuts; }
	bool getTeEscenaPostcredits() const { return teEscenaPoscredits; }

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

	string obtenirDetall() const override {
		cout << "[SERIE] " << endl;
			Contingut::mostrarDetall();
			cout << "\n    Temporades: " << numTemporades
				<< " | Episodis/temp: " << episodisPerTemporada
				<< " | Duracio total: " << calcularDuracioTotal() << " min\n" << endl;
		}
	int getNumTemporades() const { return numTemporades; }
	int getEpisodisPerTemporada() const { return episodisPerTemporada; }
	int getDuracioMitjanaEpisodi() const { return duracioMitjanaEpisodi; }
};



class UsuariAplicacio {
private:
	int idUsuari;
	string email;
	string plaSubscripcio;
	vector<Perfil> perfils;
public:
	UsuariAplicacio(int id, string e, string pla) {
		idUsuari = id;
		email = e;
		plaSubscripcio = pla;
	}
	void afegirPerfil(Perfil p) {}
	bool modificarPerfil() {}
	bool eliminarPerfil(string nom) {}
	Perfil* cercarPerfil(string nom) {}
	int getIdUsuari() const { return idUsuari; }
	string getEmail() const { return email; }
	string getPlaSubscripcio() const { return plaSubscripcio; }
	vector<Perfil> getPerfils() const { return perfils; }
};

class Perfil {
private:
	string nom;
	vector <Contingut*>llistaPreferits;
	vector <SessioVisualitzacio> historialSessions;
public:
	explicit Perfil(string n) : nom(n) {}
	string getNom() {
		return nom;
	}
	vector<Contingut*> MostrarLlistatPreferits() {}
	vector<SessioVisualitzacio> MostrarHistorialSessions() {}
	void afegirPreferits(string contingut) {}
	void afegirPreferits() {}
	void actualitzarSessio() {}
	void eliminarSessio() {}
	int duracioTotalPreferists() {}
};

class SessioVisualitzacio {
private:
	string idSessio;
	Contingut* cont;
	int minutActual;
	bool completada;
public:
	SessioVisualitzacio(string id, Contingut* c, int m) : idSessio(id), cont(c), minutActual(m), completada(false) {}
	void ActualitzarProgres(int minut) {}
	double calcularPercentatge() {}
	int getIdSessio() {}
	Contingut* getContingut() {}
	int getMinutActual() {}
	bool isCompletada() {}
};

class Plataforma {
private:
	string nom;
	vector<Contingut*>cataleg;
	vector<Director*>directors;
	vector<UsuariAplicacio*> usuaris;
public:
	Plataforma(string nom) : nom(nom) {}

	void carregarCatalegInicial() {
		//falta implementar exemples de cataleg inicial
	}
	vector<Contingut*> cercarContingutPerTitol(string& titol) {}
	vector<Contingut*> filtrarPerGenere(string& genere) {}
	vector<Contingut*> filtrarPerTipus(string& tipus) {}
	vector<Contingut*> recomanarPerPerfil(Perfil perfil) {}
	void mostrarCataleg() {}
	void mostrarDirectors() {}
	void afegirUsuari(UsuariAplicacio u) {}
	UsuariAplicacio* cercarUsuariPerId(int id) {}
	string getNom() const { return nom; }

};


int main() {
	Plataforma plataforma("FootagePlus");
	Director director(15, "Nolan", "Inglaterra");
	Pellicula film(233, "Interstellar", "Ciencia-ficcio", "Astronauta viatja a l'espai per salvar el mon", 2014, 12, &director, 169, true);
	Serie series(234, "Game of Thrones", "Thriller", "Lluita entre diferents regnes medievals", 2014, 16, &director, 8, 15, 70);
	UsuariAplicacio usuari(120, "gmail@gmail.com", "premium");
	Perfil perfil("Pepe");
	SessioVisualitzacio sessio("267", &film, 80);
	SessioVisualitzacio sessio("297", &series, 43);
}