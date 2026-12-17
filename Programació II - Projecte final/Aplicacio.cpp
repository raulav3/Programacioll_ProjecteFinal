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

    virtual int calcularDuracioTotal() const = 0;

    virtual string obtenirDetall() const {
        string nomDir = "Desconegut";
        if (director) {
            nomDir = director->getNom();
        }

        return "[CONTINGUT] Titol: " + titol + " | Genere: " + genere + " | Director: " + nomDir;
        cout << endl;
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
        string postCredits = "No";
        if (teEscenaPoscredits) {
            postCredits = "Si";

        }
        return "[PELLICULA] " + Contingut::obtenirDetall() +
            " | Duracio: " + to_string(duracioMinuts) +
            " min | Postcredits: " + postCredits;
        cout << endl;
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
        cout << endl;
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
        for (int i = 0; i < perfils.size(); i++) {
            if (perfils[i].getNom() == perfil.getNom()) {
                perfils[i] = Perfil(Nom_nou);
            }
        }
    }
    /*bool eliminarPerfil(string nom) {}*/
    Perfil cercarPerfil(string nom) {
        for (int i = 0; i < perfils.size(); i++) {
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

    void afegirContingut(Contingut* c) {
        cataleg.push_back(c);
    }

    void afegirDirector(Director* d) {
        directors.push_back(d);
    }

    vector<Contingut*> cercarContingutPerTitol(string& titol) {
        vector<Contingut*> resultats;
        for (int i = 0; i < cataleg.size(); i++) {
            if (cataleg[i]->getTitol() == titol) {
                resultats.push_back(cataleg[i]);
                return resultats;
            }
        }
        cout << "No hi ha resultat" << endl;

    }

    vector<Contingut*> filtrarPerGenere(string& genere) {
        vector<Contingut*> resultats;
        for (int i = 0; i < cataleg.size(); i++) {
            if (cataleg[i]->getGenere() == genere) {
                resultats.push_back(cataleg[i]);
                return resultats;
            }
        }
        cout << "No hi ha resultat" << endl;
    }

    vector<Contingut*> filtrarPerTipus(string& tipus) {
        vector<Contingut*> resultats;
        for (int i = 0; i < cataleg.size(); i++) {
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
        for (int i = 0; i < cataleg.size(); i++) {
            cout << cataleg[i]->obtenirDetall() << endl;
        }
    }
    void mostrarDirectors() {
        for (int i = 0; i < directors.size(); i++) {
            cout << "ID: " << directors[i]->getId() << " ,Nom: " << directors[i]->getNom() << endl;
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
    Director director2(19, " David Benioff, D. B. Weiss", "Inglaterra");
    Pellicula film(233, "Interstellar", "Ciencia-ficcio", "Astronauta viatja a l'espai per salvar el mon", 2014, 12, &director, 169, false);
    Serie series(234, "Game of Thrones", "Thriller", "Lluita entre diferents regnes medievals", 2014, 16, &director2, 8, 15, 70);
    UsuariAplicacio usuari(120, "gmail@gmail.com", "premium");
    Perfil perfil("Pepe");
    SessioVisualitzacio sessio("267", &film, 80);

    plataforma.afegirUsuari(&usuari);
    usuari.afegirPerfil(perfil);
    plataforma.afegirDirector(&director);
    plataforma.afegirDirector(&director2);
    plataforma.afegirContingut(&film);
    plataforma.afegirContingut(&series);

    int opcio = 1;
    while (opcio != 0) {
        cout << endl;
        cout << "MENU: " << plataforma.getNom() << endl;
        cout << "1. Veure dades del director i continguts" << endl;
        cout << "2. Mostrar cataleg i directors" << endl;
        cout << "3. Buscar contingut per titol" << endl;
        cout << "4. Filtrar per genere" << endl;
        cout << "5. Filtrar per tipus (Pellicula / Serie)" << endl;
        cout << "6. Gestionar preferits i historial del perfil" << endl;
        cout << "7. Gestionar sessio de visualitzacio" << endl;
        cout << "8. Gestionar usuari i perfils" << endl;
        cout << "0. Sortir" << endl;
        cout << "Opcio: ";
        cin >> opcio;
        cout << endl;

        if (opcio == 1) {
            cout << "Director: " << director.getId() << " - " << director.getNom()
                << " (" << director.getNacionalitat() << ")" << endl;

            cout << "Pel.licula: ID: " << film.getId()
                << " Titol: " << film.getTitol()
                << " , Genere: " << film.getGenere()
                << " , Sinopsi: " << film.getSinopsi()
                << " , Any: " << film.getAnyEstrena()
                << " , Edat minima: " << film.getEdatMinima()
                << " , Director: " << film.getDirector()->getNom()
                << " , Duracio: " << film.getDuracioMinuts()
                << " , Postcredits: " << film.getTeEscenaPostcredits()
                << " , Total: " << film.calcularDuracioTotal() << endl;
            cout << film.obtenirDetall() << endl;

            cout << "Serie: ID: " << series.getId()
                << " , Titol: " << series.getTitol()
                << " , Genere: " << series.getGenere()
                << " , Sinopsi: " << series.getSinopsi()
                << " , Any: " << series.getAnyEstrena()
                << " , Edat minima: " << series.getEdatMinima()
                << " , Director: " << series.getDirector()->getNom()
                << " , Temporades: " << series.getNumTemporades()
                << " , Episodis/temp: " << series.getEpisodisPerTemporada()
                << " , Duracio episodi: " << series.getDuracioMitjanaEpisodi()
                << " , Total: " << series.calcularDuracioTotal() << endl;
            cout << series.obtenirDetall() << endl;
        }

        else if (opcio == 2) {
            cout << "Cataleg: " << endl;
            plataforma.mostrarCataleg();
            cout << "Directors:" << endl;
            plataforma.mostrarDirectors();
        }

        else if (opcio == 3) {
            string titol;
            cout << "Titol a buscar: ";
            cin >> titol;
            vector<Contingut*> recerques = plataforma.cercarContingutPerTitol(titol);
            for (int i = 0; i < recerques.size(); i++) {
                cout << recerques[i]->obtenirDetall() << endl;
            }
        }

        else if (opcio == 4) {
            string genere;
            cout << "Genere a filtrar: ";
            cin >> genere;
            vector<Contingut*> recerques = plataforma.filtrarPerGenere(genere);
            for (int i = 0; i < recerques.size(); i++) {
                cout << recerques[i]->obtenirDetall() << endl;
            }
        }

        else if (opcio == 5) {
            string tipus;
            cout << "Tipus (Pellicula o Serie): ";
            cin >> tipus;
            vector<Contingut*> recerques = plataforma.filtrarPerTipus(tipus);
            for (int i = 0; i < recerques.size(); i++) {
                cout << recerques[i]->obtenirDetall() << endl;
            }
        }

        else if (opcio == 6) {
            int numero;
            cout << "Afegir favorit: 1. Interstellar | 2. Game of Thrones | 0. Cap: ";
            cin >> numero;
            if (numero == 1) {
                perfil.afegirPreferits(&film);
            }
            else if (numero == 2) {
                perfil.afegirPreferits(&series);
            }

            vector<Contingut*> preferits = perfil.MostrarLlistatPreferits();
            vector<SessioVisualitzacio> historial = perfil.MostrarHistorialSessions();
            cout << "Perfil: " << perfil.getNom() << endl;
            cout << "Preferits: " << preferits.size() << endl;
            cout << "Historial: " << historial.size() << endl;
            cout << "Duracio total preferits: " << perfil.duracioTotalPreferits() << " min" << endl;
            for (int i = 0; i < preferits.size(); i++) {
                cout << "- " << preferits[i]->getTitol() << endl;
            }
            //Falta definir bé historial
            //Falta fer que no estugui tenir una mateixa pelicula 2 cops com a preferida
        }

        else if (opcio == 7) {
            int minut;
            cout << "Nou minut actual: ";
            cin >> minut;
            sessio.ActualitzarProgres(minut);
            cout << "Sessio ID: " << sessio.getIdSessio() << endl;
            cout << "Contingut: " << sessio.getContingut()->getTitol() << endl;
            cout << "Minut: " << sessio.getMinutActual() << endl;
            cout << "Percentatge: " << sessio.calcularPercentatge() << "%" << endl;
            cout << "Completada: " << sessio.isCompletada() << endl;
        }

        else if (opcio == 8) {
            string nouNom;
            cout << "Nou nom per modificar el perfil: ";
            cin >> nouNom;
            usuari.modificarPerfil(perfil, nouNom);
            Perfil pBuscat = usuari.cercarPerfil(nouNom);

            int idBuscat;
            cout << "ID usuari a buscar a la plataforma: ";
            cin >> idBuscat;
            UsuariAplicacio* recerca = plataforma.cercarUsuariPerId(idBuscat);

            cout << "Usuari ID: " << usuari.getIdUsuari() << endl;
            cout << "Email: " << usuari.getEmail() << endl;
            cout << "Pla: " << usuari.getPlaSubscripcio() << endl;
            cout << " | Num perfils: " << usuari.getPerfils().size() << endl;
            cout << " | Perfil cercat: " << pBuscat.getNom() << endl;

            if (recerca != 0) {
                cout << "Usuari trobat a plataforma: " << recerca->getEmail() << endl;
            }
            else {
                cout << "No s'ha trobat l'usuari a la plataforma." << endl;
            }
        }
        else if (opcio == 0) {
            cout << "Sortint del programa..." << endl;
        }
        //Falta comprovar be la clase i veure com afegir perfils i sumar-los
    }
}



