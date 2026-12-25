#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

struct Prise {
    string nom;
    string type;
};

struct Noeud {
    string nom;
    vector<Prise> entrees;
    vector<Prise> sorties;
};

struct Lien {
    int source;
    int destination;
    string sortie;
    string entree;
    bool fautif;
};

struct Conversion {
    string de;
    string vers;
};

int trouverNoeud(const vector<Noeud>& noeuds, const string& nom) {
    for (int i = 0; i < static_cast<int>(noeuds.size()); ++i) {
        if (noeuds[i].nom == nom) {
            return i;
        }
    }
    return -1;
}

int trouverPrise(const vector<Prise>& prises, const string& nom) {
    for (int i = 0; i < static_cast<int>(prises.size()); ++i) {
        if (prises[i].nom == nom) {
            return i;
        }
    }
    return -1;
}

bool compatible(const string& typeSortie,
                const string& typeEntree,
                const vector<Conversion>& conversions) {
    if (typeSortie == typeEntree) {
        return true;
    }

    for (const Conversion& conversion : conversions) {
        if (conversion.de == typeSortie &&
            conversion.vers == typeEntree) {
            return true;
        }
    }

    return false;
}

bool cheminExiste(int depart, int arrivee,
                  const vector<Lien>& liens) {
    vector<int> pile;
    unordered_set<int> visites;

    pile.push_back(depart);

    while (!pile.empty()) {
        int courant = pile.back();
        pile.pop_back();

        if (courant == arrivee) {
            return true;
        }

        if (visites.count(courant)) {
            continue;
        }

        visites.insert(courant);

        for (const Lien& lien : liens) {
            if (lien.source == courant) {
                pile.push_back(lien.destination);
            }
        }
    }

    return false;
}

int main() {
    string politique;
    getline(cin, politique);

    vector<Noeud> noeuds;
    vector<Conversion> conversions;
    vector<Lien> liens;

    unordered_map<string, int> indexNoeuds;

    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        istringstream flux(ligne);
        string commande;
        flux >> commande;

        if (commande == "NOEUD") {
            string nom;
            flux >> nom;

            int index = static_cast<int>(noeuds.size());
            indexNoeuds[nom] = index;

            noeuds.push_back({nom, {}, {}});
        }
        else if (commande == "ENTREE") {
            string nomNoeud, nomPrise, type;
            flux >> nomNoeud >> nomPrise >> type;

            int index = trouverNoeud(noeuds, nomNoeud);

            if (index != -1) {
                noeuds[index].entrees.push_back({nomPrise, type});
            }
        }
        else if (commande == "SORTIE") {
            string nomNoeud, nomPrise, type;
            flux >> nomNoeud >> nomPrise >> type;

            int index = trouverNoeud(noeuds, nomNoeud);

            if (index != -1) {
                noeuds[index].sorties.push_back({nomPrise, type});
            }
        }
        else if (commande == "CONVERSION") {
            string de, vers;
            flux >> de >> vers;

            conversions.push_back({de, vers});
        }
        else if (commande == "LIER") {
            string a, sortie, b, entree;
            flux >> a >> sortie >> b >> entree;

            cout << "LIER " << a << " " << sortie
                 << " " << b << " " << entree << " ";

            int indexA = trouverNoeud(noeuds, a);
            int indexB = trouverNoeud(noeuds, b);

            if (indexA == -1 || indexB == -1) {
                cout << "REFUSE NOEUD_INCONNU\n";
                continue;
            }

            if (indexA == indexB) {
                cout << "REFUSE MEME_NOEUD\n";
                continue;
            }

            int indexSortie =
                trouverPrise(noeuds[indexA].sorties, sortie);

            int indexEntree =
                trouverPrise(noeuds[indexB].entrees, entree);

            if (indexSortie == -1 || indexEntree == -1) {
                bool mauvaisSens =
                    trouverPrise(noeuds[indexA].entrees, sortie) != -1 ||
                    trouverPrise(noeuds[indexB].sorties, entree) != -1;

                if (mauvaisSens) {
                    cout << "REFUSE SENS\n";
                }
                else {
                    cout << "REFUSE PRISE_INCONNUE\n";
                }

                continue;
            }

            string typeSortie =
                noeuds[indexA].sorties[indexSortie].type;

            string typeEntree =
                noeuds[indexB].entrees[indexEntree].type;

            bool fautif =
                !compatible(typeSortie, typeEntree, conversions);

            if (fautif && politique == "EMPECHER") {
                cout << "REFUSE TYPE\n";
                continue;
            }

            if (cheminExiste(indexB, indexA, liens)) {
                cout << "REFUSE BOUCLE\n";
                continue;
            }

            bool remplace = false;

            for (auto it = liens.begin(); it != liens.end(); ++it) {
                if (it->destination == indexB &&
                    it->entree == entree) {
                    liens.erase(it);
                    remplace = true;
                    break;
                }
            }

            liens.push_back({
                indexA,
                indexB,
                sortie,
                entree,
                fautif
            });

            if (fautif && politique == "SIGNALER") {
                cout << "ROUGE";
            }
            else {
                cout << "ACCEPTE";
            }

            if (remplace) {
                cout << " REMPLACE";
            }

            cout << "\n";
        }
    }

    int fautifs = 0;

    for (const Lien& lien : liens) {
        if (lien.fautif) {
            ++fautifs;
        }
    }

    int signales = (politique == "SIGNALER") ? fautifs : 0;

    cout << "LIENS " << liens.size() << "\n";
    cout << "FAUTIFS " << fautifs << "\n";
    cout << "SIGNALES " << signales << "\n";

    vector<bool> ecrits(noeuds.size(), false);
    vector<string> ordre;

    bool progression = true;

    while (progression) {
        progression = false;

        for (int i = 0; i < static_cast<int>(noeuds.size()); ++i) {
            if (ecrits[i]) {
                continue;
            }

            bool pret = true;

            for (const Lien& lien : liens) {
                if (lien.destination == i &&
                    !ecrits[lien.source]) {
                    pret = false;
                    break;
                }
            }

            if (pret) {
                ecrits[i] = true;
                ordre.push_back(noeuds[i].nom);
                progression = true;
            }
        }
    }

    cout << "ORDRE";

    if (ordre.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : ordre) {
            cout << " " << nom;
        }
    }

    cout << "\n";

    cout << "EXECUTION "
         << (fautifs == 0 ? "OK" : "ECHEC")
         << "\n";

    return 0;
}