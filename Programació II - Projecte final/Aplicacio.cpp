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
        anyEstrena(anyEstrena), edatMinima(edatMinima), director(director) {
    }

    //metodes virtuals
    virtual ~Contingut() = default;

    virtual int calcularDuracioTotal() const = 0;

    virtual string obtenirDetall() const {
        string nomDir = "Desconegut";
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


class Pellicula : public Contingut {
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
        cout << "[PELLICULA] " << endl;
        string postCredits = "No";
        if (teEscenaPoscredits) {
            postCredits = "Si";

        }
        return "[PELLICULA] " + Contingut::obtenirDetall() +
            " | Duracio: " + to_string(duracioMinuts) +
            " min | Postcredits: " + postCredits;
    }
    int calcularDuracioTotal() const override {
        return duracioMinuts;
    }
    int getDuracioMinuts() const { return duracioMinuts; }
    bool getTeEscenaPostcredits() const { return teEscenaPoscredits; }
};




class Serie : public Contingut {
private:
    int numTemporades;
    int episodisPerTemporada;
    int duracioMitjanaEpisodi;
public:
    Serie(int id, string titol, string genere,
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
        return "[SERIE] Temporades: " + to_string(numTemporades) +
            " | Episodis/temp: " + to_string(episodisPerTemporada) +
            " | Duracio total: " + to_string(calcularDuracioTotal()) + " min";
    }
    int getNumTemporades() const { return numTemporades; }
    int getEpisodisPerTemporada() const { return episodisPerTemporada; }
    int getDuracioMitjanaEpisodi() const { return duracioMitjanaEpisodi; }
};




//Falta Eliminar perfil



class SessioVisualitzacio {
private:
    string idSessio;
    Contingut* cont;
    int minutActual;
    bool completada;
public:
    SessioVisualitzacio(string id, Contingut* c, int m) : idSessio(id), cont(c), minutActual(m), completada(false) {}
    void ActualitzarProgres(int minut) {
        if (minut < cont->calcularDuracioTotal()) {
            minutActual = minut;
            completada = false;
        }
        else {
            if (minut = cont->calcularDuracioTotal()) {
                minutActual = minut;
                completada = true;
            }
            else {
                completada = false;
            }
        }

    }
    double calcularPercentatge() {
        return (minutActual * 100) / (cont->calcularDuracioTotal());
    }
    string getIdSessio() {
        return idSessio;
    }
    Contingut* getContingut() {
        return cont;
    }
    int getMinutActual() {
        return minutActual;
    }
    bool isCompletada() {
        return completada;
    }
};

//Falta actualitzar i eliminar sessio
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
    vector<Contingut*> MostrarLlistatPreferits() {
        return llistaPreferits;
    }

    vector<SessioVisualitzacio> MostrarHistorialSessions() {
        return historialSessions;
    }

    void afegirPreferits(Contingut* contingut) {
        llistaPreferits.push_back(contingut);
    }

    /*void afegirPreferits() {

    }*/

    void actualitzarSessio() {}
    void eliminarSessio() {}

    int duracioTotalPreferits() {
        int total = 0;
        for (int i = 0; i < llistaPreferits.size(); i++) {
            total = total + llistaPreferits[i]->calcularDuracioTotal();
        }
        return total;
    }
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
    void afegirPerfil(Perfil p) {
        perfils.push_back(p);
    }
    void modificarPerfil(Perfil perfil, string Nom_nou) {
        for (int i = 0; i < (int)perfils.size(); i++) {
            if (perfils[i].getNom() == perfil.getNom()) {
                perfils[i] = Perfil(Nom_nou);
            }
        }
    }
    /*bool eliminarPerfil(string nom) {}*/
    Perfil cercarPerfil(string nom) {
        for (int i = 0; i < (int)perfils.size(); i++) {
            if (perfils[i].getNom() == nom) {
                return perfils[i];
            }
        }
        return Perfil("");
    }
    int getIdUsuari() const { return idUsuari; }
    string getEmail() const { return email; }
    string getPlaSubscripcio() const { return plaSubscripcio; }
    vector<Perfil> getPerfils() const { return perfils; }
};

class Plataforma {
private:
    string nom;
    vector<Contingut*>cataleg;
    vector<Director*>directors;
    vector<UsuariAplicacio*> usuaris;
public:
    Plataforma(string nom) : nom(nom) {}

    /*void carregarCatalegInicial() {
    //falta implementar exemples de cataleg inicial
    }*/
    vector<Contingut*> cercarContingutPerTitol(string& titol) {
        vector<Contingut*> resultats;
        for (int i = 0; i < cataleg.size(); i++) {
            if (cataleg[i]->getTitol() == titol) {
                resultats.push_back(cataleg[i]);
            }
        }
        return resultats;
    }

    vector<Contingut*> filtrarPerGenere(string& genere) {
        vector<Contingut*> resultats;
        for (int i = 0; i < cataleg.size(); i++) {
            if (cataleg[i]->getGenere() == genere) {
                resultats.push_back(cataleg[i]);
            }
        }
        return resultats;
    }

    vector<Contingut*> filtrarPerTipus(string& tipus) {
        vector<Contingut*> resultats;
        for (int i = 0; i < (int)cataleg.size(); i++) {
            string detall = cataleg[i]->obtenirDetall();
            if (tipus == "Pellicula" && detall[1] == 'P') {
                resultats.push_back(cataleg[i]);
            }
            else if (tipus == "Serie" && detall[1] == 'S') {
                resultats.push_back(cataleg[i]);
            }
        }
        return resultats;
    }
    /*vector<Contingut*> recomanarPerPerfil(Perfil perfil) {

    }*/
    void mostrarCataleg() {
        for (int i = 0; i < (int)cataleg.size(); i++) {
            cout << cataleg[i]->obtenirDetall() << endl;
        }
    }
    void mostrarDirectors() {
        for (int i = 0; i < (int)directors.size(); i++) {
            cout << directors[i]->getId() << " - " << directors[i]->getNom() << endl;
        }
    }
    void afegirUsuari(UsuariAplicacio* u) {
        usuaris.push_back(u);
    }
    UsuariAplicacio* cercarUsuariPerId(int id) {
        for (int i = 0; i < usuaris.size(); i++) {
            if (usuaris[i]->getIdUsuari() == id) {
                return usuaris[i];
            }
        }
        return 0;
    }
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
}

