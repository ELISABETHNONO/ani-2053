#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <vector>
#include <deque>

using namespace std;

using Etat = map<string, string>;

int main() {
    int P;
    cin >> P;

    string ligne;
    getline(cin, ligne);

    Etat etat;
    deque<Etat> annulations;
    vector<Etat> retablissements;

    set<string> dejaVues;
    set<string> liberees;

    bool gestePrecedent = false;
    int dernierGeste = 0;

    auto empilerAnnulation = [&]() {
        annulations.push_back(etat);

        if (static_cast<int>(annulations.size()) > P) {
            annulations.pop_front();
        }
    };

    auto ressourcesCitees = [&]() {
        set<string> ressources;

        for (const auto& element : etat) {
            ressources.insert(element.second);
        }

        for (const auto& instantane : annulations) {
            for (const auto& element : instantane) {
                ressources.insert(element.second);
            }
        }

        for (const auto& instantane : retablissements) {
            for (const auto& element : instantane) {
                ressources.insert(element.second);
            }
        }

        return ressources;
    };

    auto libererRessources = [&]() {
        set<string> citees = ressourcesCitees();

        for (const string& ressource : dejaVues) {
            if (citees.find(ressource) == citees.end()
                && liberees.find(ressource) == liberees.end()) {

                cout << "LIBERE " << ressource << '\n';
                liberees.insert(ressource);
            }
        }
    };

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream entree(ligne);

        string commande;
        entree >> commande;

        if (commande == "AJOUTE") {
            string element;
            string ressource;
            entree >> element >> ressource;

            if (etat.find(element) == etat.end()) {
                empilerAnnulation();
                retablissements.clear();

                etat[element] = ressource;
                dejaVues.insert(ressource);
            }

            gestePrecedent = false;
        }

        else if (commande == "SUPPRIME") {
            string element;
            entree >> element;

            auto position = etat.find(element);

            if (position != etat.end()) {
                empilerAnnulation();
                retablissements.clear();

                etat.erase(position);
            }

            gestePrecedent = false;
        }

        else if (commande == "GLISSE") {
            string element;
            int geste;
            entree >> element >> geste;

            if (etat.find(element) != etat.end()) {
                if (!gestePrecedent || dernierGeste != geste) {
                    empilerAnnulation();
                    retablissements.clear();
                }

                gestePrecedent = true;
                dernierGeste = geste;
            } else {
                gestePrecedent = false;
            }
        }

        else if (commande == "ANNULE") {
            if (!annulations.empty()) {
                retablissements.push_back(etat);

                etat = annulations.back();
                annulations.pop_back();
            }

            gestePrecedent = false;
        }

        else if (commande == "REFAIT") {
            if (!retablissements.empty()) {
                empilerAnnulation();

                etat = retablissements.back();
                retablissements.pop_back();
            }

            gestePrecedent = false;
        }

        libererRessources();
    }

    set<string> vivantes = ressourcesCitees();

    cout << "ELEMENTS " << etat.size() << '\n';
    cout << "ANNULABLES " << annulations.size() << '\n';
    cout << "REFAISABLES " << retablissements.size() << '\n';
    cout << "VIVANTES " << vivantes.size() << '\n';
    cout << "LIBEREES " << liberees.size() << '\n';

    return 0;
}