#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

struct Besoin {
    string nom;
    string moment;
};

int main() {
    vector<Besoin> besoins;
    vector<string> actions;
    unordered_set<string> fichiersLivres;
    unordered_set<string> fichiersPresents;

    string ligne;

    while (getline(cin, ligne)) {
        stringstream flux(ligne);
        string commande;

        flux >> commande;

        if (commande == "BESOIN") {
            Besoin besoin;
            flux >> besoin.nom >> besoin.moment;
            besoins.push_back(besoin);
        }
        else if (commande == "LIVRE") {
            string nom;
            flux >> nom;

            fichiersLivres.insert(nom);
            fichiersPresents.insert(nom);
        }
        else if (commande == "SEANCE") {
            string action;

            while (flux >> action) {
                actions.push_back(action);
            }
        }
    }

    vector<string> moments;
    moments.push_back("LANCEMENT");

    for (const string& action : actions) {
        moments.push_back(action);
    }

    int essais = 0;
    int ajoutes = 0;

    while (true) {
        essais++;

        bool manqueTrouve = false;

        for (const string& moment : moments) {
            for (const Besoin& besoin : besoins) {
                if (besoin.moment == moment &&
                    fichiersPresents.find(besoin.nom) == fichiersPresents.end()) {

                    cout << "ESSAI " << essais
                         << " " << moment
                         << " MANQUE " << besoin.nom << '\n';

                    fichiersPresents.insert(besoin.nom);
                    ajoutes++;

                    manqueTrouve = true;
                    break;
                }
            }

            if (manqueTrouve) {
                break;
            }
        }

        if (!manqueTrouve) {
            cout << "ESSAI " << essais << " OK\n";
            break;
        }
    }

    unordered_set<string> momentsVerifies;

    momentsVerifies.insert("LANCEMENT");

    for (const string& action : actions) {
        momentsVerifies.insert(action);
    }

    unordered_set<string> risquesDejaAjoutes;
    vector<string> risques;

    for (const Besoin& besoin : besoins) {
        bool momentNonVerifie =
            momentsVerifies.find(besoin.moment) == momentsVerifies.end();

        bool fichierNonLivre =
            fichiersLivres.find(besoin.nom) == fichiersLivres.end();

        bool dejaAjoute =
            risquesDejaAjoutes.find(besoin.nom) != risquesDejaAjoutes.end();

        if (momentNonVerifie && fichierNonLivre && !dejaAjoute) {
            risques.push_back(besoin.nom);
            risquesDejaAjoutes.insert(besoin.nom);
        }
    }

    cout << "ESSAIS " << essais << '\n';
    cout << "AJOUTES " << ajoutes << '\n';

    cout << "RISQUES";

    if (risques.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& risque : risques) {
            cout << " " << risque;
        }
    }

    cout << '\n';

    return 0;
}