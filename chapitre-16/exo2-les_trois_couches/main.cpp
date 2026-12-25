#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <sstream>

using namespace std;

struct Ligne {
    string commande;
    string a;
    string b;
};

int main() {
    unordered_map<string, int> composants;
    vector<Ligne> lignes;

    int couche1 = 0;
    int couche2 = 0;
    int couche3 = 0;

    string texte;

    // Lecture complète de l'entrée
    while (getline(cin, texte)) {
        if (texte.empty()) {
            continue;
        }

        istringstream flux(texte);

        string commande, a, b;
        flux >> commande >> a;

        if (commande == "COMPOSANT") {
            int couche;
            flux >> couche;

            composants[a] = couche;

            if (couche == 1) {
                couche1++;
            } else if (couche == 2) {
                couche2++;
            } else if (couche == 3) {
                couche3++;
            }
        } else if (commande == "UTILISE" || commande == "TESTE") {
            flux >> b;
            lignes.push_back({commande, a, b});
        }
    }

    int montees = 0;
    int gardeFou = 0;
    int inconnus = 0;

    vector<string> aRevoir;
    unordered_set<string> dejaSignales;

    // Vérification des utilisations et des tests
    for (const Ligne& ligne : lignes) {
        string verdict;

        if (ligne.commande == "UTILISE") {
            if (composants.find(ligne.a) == composants.end() ||
                composants.find(ligne.b) == composants.end()) {
                verdict = "INCONNU";
                inconnus++;
            } else if (composants[ligne.a] < composants[ligne.b]) {
                verdict = "MONTEE";
                montees++;

                if (dejaSignales.insert(ligne.a).second) {
                    aRevoir.push_back(ligne.a);
                }
            } else {
                verdict = "OK";
            }
        } else {
            if (composants.find(ligne.a) == composants.end()) {
                verdict = "INCONNU";
                inconnus++;
            } else if (composants[ligne.a] == 1 ||
                       composants[ligne.a] == 2) {
                verdict = "GARDE_FOU";
                gardeFou++;

                if (dejaSignales.insert(ligne.a).second) {
                    aRevoir.push_back(ligne.a);
                }
            } else {
                verdict = "OK";
            }
        }

        cout << ligne.commande << " "
             << ligne.a << " "
             << ligne.b << " "
             << verdict << '\n';
    }

    cout << "COUCHE1 " << couche1 << '\n';
    cout << "COUCHE2 " << couche2 << '\n';
    cout << "COUCHE3 " << couche3 << '\n';
    cout << "MONTEES " << montees << '\n';
    cout << "GARDE_FOU " << gardeFou << '\n';
    cout << "INCONNUS " << inconnus << '\n';

    cout << "A_REVOIR";

    if (aRevoir.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : aRevoir) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}