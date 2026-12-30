#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Module {
    string nom;
    string couche;
    int lignes;
};

struct Dependance {
    string source;
    string cible;
};

int indiceCouche(const string& couche) {
    if (couche == "FONDATION") return 0;
    if (couche == "SYSTEME") return 1;
    if (couche == "EXECUTION") return 2;
    if (couche == "MOTEUR") return 3;
    if (couche == "APPLICATION") return 4;

    return -1;
}

int main() {
    int n, k;
    cin >> n >> k;

    vector<Module> modules;

    string couches[5] = {
        "FONDATION",
        "SYSTEME",
        "EXECUTION",
        "MOTEUR",
        "APPLICATION"
    };

    int nombreModules[5] = {0};
    int totalLignesCouche[5] = {0};

    int totalModules = 0;
    int totalLignes = 0;

    for (int i = 0; i < n; i++) {
        Module m;

        cin >> m.nom >> m.couche >> m.lignes;

        modules.push_back(m);

        int indice = indiceCouche(m.couche);

        if (indice != -1) {
            nombreModules[indice]++;
            totalLignesCouche[indice] += m.lignes;
        }

        totalModules++;
        totalLignes += m.lignes;
    }

    int m;
    cin >> m;

    vector<Dependance> dependances;

    for (int i = 0; i < m; i++) {
        Dependance d;

        cin >> d.source >> d.cible;

        dependances.push_back(d);
    }

    // Affichage des couches
    for (int i = 0; i < 5; i++) {
        cout << couches[i] << " "
             << nombreModules[i] << " "
             << totalLignesCouche[i] << '\n';
    }

    cout << "TOTAL " << totalModules << " "
         << totalLignes << '\n';

    // Tri des modules par nombre de lignes décroissant
    sort(modules.begin(), modules.end(),
         [](const Module& a, const Module& b) {
             if (a.lignes != b.lignes) {
                 return a.lignes > b.lignes;
             }

             return a.nom < b.nom;
         });

    int nombreAffiches = min(k, n);

    int lignesAffichees = 0;

    cout << "PLUS_GROS";

    if (nombreAffiches == 0) {
        cout << " AUCUN";
    }

    for (int i = 0; i < nombreAffiches; i++) {
        cout << " " << modules[i].nom;
        lignesAffichees += modules[i].lignes;
    }

    cout << '\n';

    // Calcul du pourcentage
    int part = 0;

    if (totalLignes > 0) {
        part = (lignesAffichees * 100) / totalLignes;
    }

    cout << "PART " << part << '\n';

    // Recherche des dépendances à rebours
    vector<string> aRebours;
    int horsCarte = 0;

    for (const Dependance& d : dependances) {
        int indiceSource = -1;
        int indiceCible = -1;

        for (const Module& module : modules) {
            if (module.nom == d.source) {
                indiceSource = indiceCouche(module.couche);
            }

            if (module.nom == d.cible) {
                indiceCible = indiceCouche(module.couche);
            }
        }

        if (indiceSource == -1 || indiceCible == -1) {
            horsCarte++;
        }
        else if (indiceSource < indiceCible) {
            aRebours.push_back(d.source + ">" + d.cible);
        }
    }

    cout << "A_REBOURS " << aRebours.size();

    for (const string& dep : aRebours) {
        cout << " " << dep;
    }

    cout << '\n';

    cout << "HORS_CARTE " << horsCarte << '\n';

    return 0;
}