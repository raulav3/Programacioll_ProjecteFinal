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


    virtual ~Contingut() {
        cout << "El destructor ha sigut aplicat" << endl;
    }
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
        return "[SERIE] " + Contingut::obtenirDetall() +
            " | Temporades: " + to_string(numTemporades) +
            " | Episodis/temp: " + to_string(episodisPerTemporada) +
            " | Duracio total: " + to_string(calcularDuracioTotal()) + " min";
    }
    int getNumTemporades() const { return numTemporades; }
    int getEpisodisPerTemporada() const { return episodisPerTemporada; }
    int getDuracioMitjanaEpisodi() const { return duracioMitjanaEpisodi; }
};


class SessioVisualitzacio {
private:
    string idSessio;
    Contingut* cont;
    int minutActual;
    bool completada;
public:
    SessioVisualitzacio(string id, Contingut* c, int m) : idSessio(id), cont(c), minutActual(m), completada(false) {}
    void ActualitzarProgres(int minut) {
        int duracioTotal = cont->calcularDuracioTotal();
        if (minut < 0) {
            minutActual = 0;
            completada = false;
        }
        else if (minut < duracioTotal) {
            minutActual = minut;
            completada = false;
        }
        else {
            minutActual = duracioTotal;
            completada = true;
        }
    }
    void setContingut(Contingut* c) {
        cont = c;
    }
    void setIdSessio(string id) {
        idSessio = id;
    }
    double calcularPercentatge() const {
        return (minutActual * 100.0) / (cont->calcularDuracioTotal());
    }
    string getIdSessio() const {
        return idSessio;
    }
    Contingut* getContingut() const {
        return cont;
    }
    int getMinutActual() const {
        return minutActual;
    }
    bool isCompletada() const {
        return completada;
    }
};

class Perfil {
private:
    string nom;
    vector <Contingut*>llistaPreferits;
    vector <SessioVisualitzacio> historialSessions;
public:
    explicit Perfil(string n) : nom(n) {}
    string getNom() const {
        return nom;
    }
    vector<Contingut*> MostrarLlistatPreferits() const {
        return llistaPreferits;
    }

    void setNom(string nouNom) {
        nom = nouNom;
    }

    vector<SessioVisualitzacio> MostrarHistorialSessions() const {
        return historialSessions;
    }

    void afegirPreferits(Contingut* contingut) {
        if (contingut == 0) return;
        for (int i = 0; i < llistaPreferits.size(); i++) {
            if (llistaPreferits[i] == contingut) {
                cout << "Aquest contingut ja esta a preferits." << endl;
                return;
            }
        }
        llistaPreferits.push_back(contingut);
    }

    int duracioTotalPreferits() const {
        int total = 0;
        for (int i = 0; i < llistaPreferits.size(); i++) {
            total = total + llistaPreferits[i]->calcularDuracioTotal();
        }
        return total;
    }

    void registrarSessio(SessioVisualitzacio novaSessio) {
        for (int i = 0; i < (int)historialSessions.size(); i++) {
            if (historialSessions[i].getIdSessio() == novaSessio.getIdSessio()) {
                historialSessions[i] = novaSessio;
                return;
            }
        }
        historialSessions.push_back(novaSessio);
    }
};

class UsuariAplicacio {
private:
    int idUsuari;
    string email;
    string nom;
    string plaSubscripcio;
    vector<Perfil> perfils;
public:
    UsuariAplicacio(int id, string n, string e, string pla) {
        idUsuari = id;
        nom = n;
        email = e;
        plaSubscripcio = pla;
    }
    void afegirPerfil(Perfil p) {
        perfils.push_back(p);
    }

    bool eliminarPerfil(string nom) {
        vector <Perfil> Perfils;
        bool esborrat = false;
        for (int i = 0; i < perfils.size(); i++) {
            if (perfils[i].getNom() == nom) {
                esborrat = true;
            }
            else {
                Perfils.push_back(perfils[i]);
            }
        }
        perfils = Perfils;
        return esborrat;
    }
    Perfil cercarPerfil(string nom) {
        for (int i = 0; i < perfils.size(); i++) {
            if (perfils[i].getNom() == nom) {
                return perfils[i];
            }
        }
        return Perfil("");
    }
    int getNumPerfils() const { return perfils.size(); }
    Perfil& getPerfilRef(int index) { return perfils.at(index); }
    int getIdUsuari() const { return idUsuari; }
    string getEmail() const { return email; }
    string getPlaSubscripcio() const { return plaSubscripcio; }
    string getNom()const { return nom; }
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
            }
        }
        if (resultats.empty()) {
            cout << "No hi ha resultat" << endl;
        }
        return resultats;
    }

    void mostrarUsuaris() {
        for (int i = 0; i < usuaris.size(); i++) {
            cout << "Nom: " << usuaris[i]->getNom() << endl;
            cout << "Id: " << usuaris[i]->getIdUsuari() << endl;
            cout << "Email: " << usuaris[i]->getEmail() << endl;
            cout << "Pla" << usuaris[i]->getPlaSubscripcio() << endl;
        }
    }

    vector<Contingut*> filtrarPerGenere(string& genere) {
        vector<Contingut*> resultats;
        for (int i = 0; i < cataleg.size(); i++) {
            if (cataleg[i]->getGenere() == genere) {
                resultats.push_back(cataleg[i]);
            }
        }
        if (resultats.empty()) {
            cout << "No hi ha resultat" << endl;
        }
        return resultats;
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
    Director director3(24, "Anthony i Joe Russo", "Estats Units");
    Director director4(28, "Denis Villeneuve", "Canada");
    Director director5(31, "Quentin Tarantino", "Estats Units");
    Director director6(35, "James Manos Jr.", "Estats Units");
    Director director7(39, "Philip Barantini", "Inglaterra");
    Director director8(42, "David Chase", "Estats Units");
    Pellicula film(233, "Interstellar", "Ciencia-ficcio", "Astronauta viatja a l'espai per salvar el mon", 2014, 12, &director, 169, false);
    Pellicula film2(235, "Avengers: Infinity War", "Accio", "Els Venjadors intenten aturar Thanos abans que reuneixi les Gemmes de l'Infinit", 2018, 12, &director3, 149, true);
    Pellicula film3(236, "Prisoners", "Thriller", "Un pare pren la justicia per la seva ma quan desapareix la seva filla", 2013, 16, &director4, 153, false);
    Pellicula film4(237, "Malditos Bastardos", "Bel·lic", "Un grup de soldats americans planeja assassinar liders nazis a la Franca ocupada", 2009, 18, &director5, 153, false);
    Serie series(234, "Game of Thrones", "Thriller", "Lluita entre diferents regnes medievals", 2014, 16, &director2, 8, 15, 70);
    Serie series2(238, "Dexter", "Thriller", "Un analista forense de la policia de Miami duu una doble vida com a assassi en serie", 2006, 18, &director6, 8, 12, 55);
    Serie series3(239, "Adolescencia", "Drama", "Un adolescent de 13 anys es acusat d'assassinat i sacseja la seva familia", 2025, 16, &director7, 1, 4, 55);
    Serie series4(240, "Los Soprano", "Drama", "Un cap de la mafia de Nova Jersey lluita per equilibrar la seva familia i el negoci", 1999, 18, &director8, 6, 14, 55);
    UsuariAplicacio usuari(120, "pepe", "gmail@gmail.com", "premium");
    SessioVisualitzacio sessio("267", &film, 80);
    usuari.afegirPerfil(Perfil("pepe"));
    int perfilActual = 0;
    plataforma.afegirUsuari(&usuari);
    plataforma.afegirDirector(&director);
    plataforma.afegirDirector(&director2);
    plataforma.afegirDirector(&director3);
    plataforma.afegirDirector(&director4);
    plataforma.afegirDirector(&director5);
    plataforma.afegirDirector(&director6);
    plataforma.afegirDirector(&director7);
    plataforma.afegirDirector(&director8);
    plataforma.afegirContingut(&film);
    plataforma.afegirContingut(&film2);
    plataforma.afegirContingut(&film3);
    plataforma.afegirContingut(&film4);
    plataforma.afegirContingut(&series);
    plataforma.afegirContingut(&series2);
    plataforma.afegirContingut(&series3);
    plataforma.afegirContingut(&series4);

    int opcio = 1;
    while (opcio != 0) {
        cout << endl;
        cout << "MENU: " << plataforma.getNom() << endl;
        cout << "1. Veure dades del director i continguts" << endl;
        cout << "2. Buscar contingut per titol" << endl;
        cout << "3. Filtrar per genere" << endl;
        cout << "4. Filtrar per tipus (Pellicula / Serie)" << endl;
        cout << "5. Gestionar Preferits i historial del perfil" << endl;
        cout << "6. Progres sessio de visualitzacio" << endl;
        cout << "7. Compte, perfils i cerca d'usuaris" << endl;
        cout << "8. Afegir o Eliminar perfils" << endl;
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

            cout << "Cataleg: " << endl;
            plataforma.mostrarCataleg();
            cout << "Directors:" << endl;
            plataforma.mostrarDirectors();
        }

        else if (opcio == 2) {
            string titol;
            cout << "Titol a buscar: ";
            cin.ignore();
            getline(cin, titol);
            vector<Contingut*> recerques = plataforma.cercarContingutPerTitol(titol);
            for (int i = 0; i < recerques.size(); i++) {
                cout << recerques[i]->obtenirDetall() << endl;
            }
        }

        else if (opcio == 3) {
            string genere;
            cout << "Genere a filtrar: ";
            cin.ignore();
            getline(cin, genere);
            vector<Contingut*> recerques = plataforma.filtrarPerGenere(genere);
            for (int i = 0; i < recerques.size(); i++) {
                cout << recerques[i]->obtenirDetall() << endl;
            }
        }

        else if (opcio == 4) {
            string tipus;
            cout << "Tipus (Pellicula o Serie): ";
            cin >> tipus;
            vector<Contingut*> recerques = plataforma.filtrarPerTipus(tipus);
            for (int i = 0; i < recerques.size(); i++) {
                cout << recerques[i]->obtenirDetall() << endl;
            }
        }

        else if (opcio == 5) {
            if (usuari.getNumPerfils() == 0) { cout << "No hi ha cap perfil creat." << endl; }
            else {
                Perfil& perfil = usuari.getPerfilRef(perfilActual);
                int numero;
                cout << "Afegir favorit: 1. Interstellar | 2. Avengers: Infinity War | 3. Prisoners | 4. Malditos Bastardos | 5. Game of Thrones | 6. Dexter | 7. Adolescencia | 8. Los Soprano | 0. Cap: ";
                cin >> numero;
                if (numero == 1) {
                    perfil.afegirPreferits(&film);
                    perfil.registrarSessio(SessioVisualitzacio(to_string(film.getId()), &film, 1));
                }
                else if (numero == 2) {
                    perfil.afegirPreferits(&film2);
                    perfil.registrarSessio(SessioVisualitzacio(to_string(film2.getId()), &film2, 1));
                }
                else if (numero == 3) {
                    perfil.afegirPreferits(&film3);
                    perfil.registrarSessio(SessioVisualitzacio(to_string(film3.getId()), &film3, 1));
                }
                else if (numero == 4) {
                    perfil.afegirPreferits(&film4);
                    perfil.registrarSessio(SessioVisualitzacio(to_string(film4.getId()), &film4, 1));
                }
                else if (numero == 5) {
                    perfil.afegirPreferits(&series);
                    perfil.registrarSessio(SessioVisualitzacio(to_string(series.getId()), &series, 1));
                }
                else if (numero == 6) {
                    perfil.afegirPreferits(&series2);
                    perfil.registrarSessio(SessioVisualitzacio(to_string(series2.getId()), &series2, 1));
                }
                else if (numero == 7) {
                    perfil.afegirPreferits(&series3);
                    perfil.registrarSessio(SessioVisualitzacio(to_string(series3.getId()), &series3, 1));
                }
                else if (numero == 8) {
                    perfil.afegirPreferits(&series4);
                    perfil.registrarSessio(SessioVisualitzacio(to_string(series4.getId()), &series4, 1));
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
                for (int i = 0; i < historial.size(); i++) {
                    cout << "- " << historial[i].getContingut()->getTitol()
                        << historial[i].getMinutActual() << " min" << endl;
                }
            }
        }

        else if (opcio == 6) {
            if (usuari.getNumPerfils() == 0) {
                cout << "No hi ha cap perfil creat." << endl;
            }
            else {
                Perfil& perfil = usuari.getPerfilRef(perfilActual);
                int num_contingut;
                cout << "Selecciona un contingut: 1. Interstellar | 2. Avengers: Infinity War | 3. Prisoners | 4. Malditos Bastardos | 5. Game of Thrones | 6. Dexter | 7. Adolescencia | 8. Los Soprano | 0. Cap: " << endl;
                cin >> num_contingut;
                Contingut* cont_seleccionat = 0;
                if (num_contingut == 1) {
                    cont_seleccionat = &film;
                }
                else if (num_contingut == 2) { cont_seleccionat = &film2; }
                else if (num_contingut == 3) { cont_seleccionat = &film3; }
                else if (num_contingut == 4) { cont_seleccionat = &film4; }
                else if (num_contingut == 5) { cont_seleccionat = &series; }
                else if (num_contingut == 6) { cont_seleccionat = &series2; }
                else if (num_contingut == 7) { cont_seleccionat = &series3; }
                else if (num_contingut == 8) { cont_seleccionat = &series4; }
                if (cont_seleccionat != 0) {
                    sessio.setContingut(cont_seleccionat);
                    sessio.setIdSessio(to_string(cont_seleccionat->getId()));
                    int minut;
                    cout << "Nou minut actual: ";
                    cin >> minut;
                    sessio.ActualitzarProgres(minut);
                    perfil.registrarSessio(sessio);
                    cout << "Sessio ID: " << sessio.getIdSessio() << endl;
                    cout << "Contingut: " << sessio.getContingut()->getTitol() << endl;
                    cout << "Minut: " << sessio.getMinutActual() << endl;
                    cout << "Percentatge: " << sessio.calcularPercentatge() << "%" << endl;
                    cout << "Completada: " << sessio.isCompletada() << endl;
                }
                else {
                    cout << "Opcio no valida" << endl;
                }
            }
        }

        else if (opcio == 7) {
            int num_opcio;
            cout << "1. Veure dades de l'usuari i perfils" << endl;
            cout << "2. Modificar nom del perfil actual" << endl;
            cout << "3. Cercar usuari per ID a la plataforma" << endl;
            cout << "4. Mostrar tots els usuaris de la plataforma" << endl;
            cout << "Opcio: ";
            cin >> num_opcio;

            if (num_opcio == 1) {
                cout << "Usuari ID: " << usuari.getIdUsuari() << endl;
                cout << "Nom compte: " << usuari.getNom() << endl;
                cout << "Email: " << usuari.getEmail() << endl;
                cout << "Pla: " << usuari.getPlaSubscripcio() << endl;
                cout << "Num perfils: " << usuari.getNumPerfils() << endl;
                vector<Perfil> Tots_perfils = usuari.getPerfils();
                cout << "Perfils: " << Tots_perfils.size() << endl;
                for (int i = 0; i < Tots_perfils.size(); i++) {
                    cout << i << ": " << Tots_perfils[i].getNom();
                    if (i == perfilActual) cout << " (actiu)";
                    cout << endl;
                }
            }
            else if (num_opcio == 2) {
                if (usuari.getNumPerfils() == 0) {
                    cout << "No hi ha perfils per modificar." << endl;
                }
                else {
                    Perfil& actual = usuari.getPerfilRef(perfilActual);
                    string nouNom;
                    cout << "Nou nom per modificar el perfil '" << actual.getNom() << "': ";
                    cin >> nouNom;
                    actual.setNom(nouNom);
                    cout << "Nom actualitzat a: " << actual.getNom() << endl;
                }
            }
            else if (num_opcio == 3) {
                int idBuscat;
                cout << "ID usuari a buscar a la plataforma: ";
                cin >> idBuscat;
                UsuariAplicacio* recerca = plataforma.cercarUsuariPerId(idBuscat);
                if (recerca != 0) {
                    cout << "Usuari Trobat: " << recerca->getNom() << ", gmail:" << recerca->getEmail() << endl;
                }
                else {
                    cout << "No es troba al usuari" << endl;
                }
            }
            else if (num_opcio == 4) {
                plataforma.mostrarUsuaris();
            }
            else {
                cout << "Opcio no valida." << endl;
            }
        }

        else if (opcio == 8) {
            int num;
            cout << "Selecciona 1 per afegir un perfil o 2 per eliminar un: " << endl;
            cin >> num;
            if (num == 1) {
                string nouPerfil;
                cout << "Nom del nou perfil: ";
                cin >> nouPerfil;
                usuari.afegirPerfil(Perfil(nouPerfil));
                cout << "Afegit amb exit, total de perfils: " << usuari.getNumPerfils() << endl;
            }
            else if (num == 2) {
                cout << "Opcions disponibles de perfils: " << endl;
                vector<Perfil> perfils = usuari.getPerfils();
                for (int i = 0; i < (int)perfils.size(); i++) {
                    cout << "- " << perfils[i].getNom() << endl;
                }
                string nomEliminat;
                cout << "Posa el nom del perfil a eliminar: ";
                cin >> nomEliminat;
                if (usuari.eliminarPerfil(nomEliminat)) {
                    cout << "Eliminat" << endl;
                    if (perfilActual >= usuari.getNumPerfils()) {
                        perfilActual = 0;
                    }
                }
                else {
                    cout << "No es troba aquest perfil" << endl;
                }
            }
            else {
                cout << "Error" << endl;
            }
        }
        else if (opcio == 0) {
            cout << "Sortint del programa..." << endl;
        }
    }
}

