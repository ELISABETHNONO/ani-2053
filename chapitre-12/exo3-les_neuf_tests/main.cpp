#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

struct Composant {
    int intervalle;
    int temps = 0;
    bool change = false;

    bool sansSalete = false;
    bool depuisModif = false;
    bool savedGardeTemps = false;
    bool savedGardeSalete = false;
    bool strict = false;
    bool zeroIgnore = false;
    bool negatifCompte = false;

    void Touch() {
        change = true;

        if (depuisModif) {
            temps = 0;
        }
    }

    bool Tick(int d) {
        if (zeroIgnore && d <= 0) {
            return false;
        }

        if (d > 0 || (negatifCompte && d < 0)) {
            temps += d;
        }

        bool modifie = change || sansSalete;

        if (strict) {
            return modifie && temps > intervalle;
        }

        return modifie && temps >= intervalle;
    }

    void Saved() {
        if (!savedGardeSalete) {
            change = false;
        }

        if (!savedGardeTemps) {
            temps = 0;
        }
    }
};

string Secours(
    const string& doc,
    bool secoursFixe,
    bool secoursEstDoc,
    bool sansNomVide
) {
    if (secoursFixe) {
        return "secours.nkref.auto";
    }

    if (secoursEstDoc) {
        return doc;
    }

    if (sansNomVide && doc.empty()) {
        return "";
    }

    if (doc.empty()) {
        return "planche-sans-nom.nkref.auto";
    }

    return doc + ".auto";
}

int main() {
    string ligne;

    int detectes = 0;
    int nonDetectes = 0;

    vector<string> anglesMorts;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream flux(ligne);

        string nom;
        flux >> nom;

        Composant modele;
        modele.intervalle = 60;

        bool secoursFixe = false;
        bool secoursEstDoc = false;
        bool sansNomVide = false;

        bool fautive = false;

        string faute;

        while (flux >> faute) {
            if (faute == "AUCUN") {
                continue;
            }

            fautive = true;

            if (faute == "SANS_SALETE") {
                modele.sansSalete = true;
            }
            else if (faute == "DEPUIS_MODIF") {
                modele.depuisModif = true;
            }
            else if (faute == "SAVED_GARDE_TEMPS") {
                modele.savedGardeTemps = true;
            }
            else if (faute == "SAVED_GARDE_SALETE") {
                modele.savedGardeSalete = true;
            }
            else if (faute == "STRICT") {
                modele.strict = true;
            }
            else if (faute == "ZERO_IGNORE") {
                modele.zeroIgnore = true;
            }
            else if (faute == "NEGATIF_COMPTE") {
                modele.negatifCompte = true;
            }
            else if (faute == "SECOURS_FIXE") {
                secoursFixe = true;
            }
            else if (faute == "SECOURS_EST_DOC") {
                secoursEstDoc = true;
            }
            else if (faute == "SANS_NOM_VIDE") {
                sansNomVide = true;
            }
        }

        vector<int> echecs;

        // TEST 1
        {
            Composant c = modele;
            c.intervalle = 60;

            bool reussi = false;

            for (int i = 0; i < 3600; i++) {
                if (c.Tick(1)) {
                    reussi = true;
                }
            }

            if (reussi) {
                echecs.push_back(1);
            }
        }

        // TESTS 2 ET 3 : même composant
        {
            Composant c = modele;
            c.intervalle = 60;
            c.Touch();

            bool reussi = false;

            for (int i = 0; i < 59; i++) {
                if (c.Tick(1)) {
                    reussi = true;
                }
            }

            if (reussi) {
                echecs.push_back(2);
            }

            bool resultat = c.Tick(1);

            if (!resultat) {
                echecs.push_back(3);
            }
        }

            // TESTS 4 ET 5 : même composant
        {
            Composant c = modele;
            c.intervalle = 60;
            c.Touch();

            for (int i = 0; i < 60; i++) {
                c.Tick(1);
            }

            c.Saved();

            bool reussi = false;

            for (int i = 0; i < 120; i++) {
                if (c.Tick(1)) {
                    reussi = true;
                }
        }

        if (reussi) {
            echecs.push_back(4);
        }

        c.Touch();

        if (!c.Tick(0)) {
            echecs.push_back(5);
        }
        }
        // TEST 6
        {
            Composant c = modele;
            c.intervalle = 10;
            c.Touch();
            c.Saved();

            bool reussi = false;

            for (int i = 0; i < 100; i++) {
                if (c.Tick(1)) {
                    reussi = true;
                }
            }

            if (reussi) {
                echecs.push_back(6);
            }
        }

        // TESTS 7, 8 ET 9
        {
            const string chemin =
                "D:/planches/personnages.nkref";

            string resultat = Secours(
                chemin,
                secoursFixe,
                secoursEstDoc,
                sansNomVide
            );

            if (resultat != chemin) {
                // Le test 7 est réussi.
            }
            else {
                echecs.push_back(7);
            }

            if (resultat.find(chemin) != 0) {
                echecs.push_back(8);
            }

            string vide = Secours(
                "",
                secoursFixe,
                secoursEstDoc,
                sansNomVide
            );

            if (vide.empty()) {
                echecs.push_back(9);
            }
        }

        // AFFICHAGE DU RESULTAT
        if (echecs.empty()) {
            cout << nom << " PASSE\n";

            if (fautive) {
                nonDetectes++;
                anglesMorts.push_back(nom);
            }
        }
        else {
            cout << nom << " ECHOUE";

            for (int numero : echecs) {
                cout << " " << numero;
            }

            cout << '\n';

            if (fautive) {
                detectes++;
            }
        }
    }

    cout << "DETECTES " << detectes << '\n';
    cout << "NON_DETECTES " << nonDetectes << '\n';

    cout << "ANGLE_MORT";

    if (anglesMorts.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : anglesMorts) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}