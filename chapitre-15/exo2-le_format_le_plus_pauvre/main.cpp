#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdint>

using namespace std;

int main() {
    string ligne;

    uint64_t binaires = 0;
    uint64_t textes = 0;
    uint64_t sommets = 0;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream flux(ligne);

        string type;
        flux >> type;

        if (type == "FICHIER") {
            string nom;
            uint64_t taille, n;

            flux >> nom >> taille >> n;

            uint64_t tailleAttendue = 84 + 50 * n;

            if (taille >= 84 && taille == tailleAttendue) {
                uint64_t nombreSommets = 3 * n;

                cout << nom << " BINAIRE " << n
                     << " TRIANGLES " << nombreSommets
                     << " SOMMETS\n";

                binaires++;
                sommets += nombreSommets;
            } else {
                cout << nom << " TEXTE\n";
                textes++;
            }
        }

        else if (type == "EXPORT") {
            string nom;
            uint64_t t;

            flux >> nom >> t;

            uint64_t taille = 84 + 50 * t;

            cout << nom << " TAILLE " << taille << '\n';
        }

        else if (type == "SOURCE") {
            vector<string> gardees;
            vector<string> perdues;

            string propriete;

            while (flux >> propriete) {
                if (propriete == "POSITION" ||
                    propriete == "NORMALE") {
                    gardees.push_back(propriete);
                } else {
                    perdues.push_back(propriete);
                }
            }

            cout << "GARDE";

            if (gardees.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& p : gardees) {
                    cout << " " << p;
                }
            }

            cout << '\n';

            cout << "PERDU";

            if (perdues.empty()) {
                cout << " AUCUNE";
            } else {
                for (const string& p : perdues) {
                    cout << " " << p;
                }
            }

            cout << '\n';
        }
    }

    cout << "BINAIRES " << binaires << '\n';
    cout << "TEXTES " << textes << '\n';
    cout << "SOMMETS " << sommets << '\n';

    return 0;
}