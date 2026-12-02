#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

bool contient(const vector<string>& tableaux, const string& nom) {
    return find(tableaux.begin(), tableaux.end(), nom) != tableaux.end();
}

void ajouter(vector<string>& tableau, const string& nom) {
    tableau.push_back(nom);
}

void supprimer(vector<string>& tableau, const vector<int>& indices) {
    for (int j = static_cast<int>(indices.size()) - 1; j >= 0; j--) {
        int i = indices[j];

        if (i >= 0 && i < static_cast<int>(tableau.size())) {
            tableau.erase(tableau.begin() + i);
        }
    }
}

void echanger(vector<string>& tableau, int i, int j) {
    if (i >= 0 && j >= 0 &&
        i < static_cast<int>(tableau.size()) &&
        j < static_cast<int>(tableau.size())) {
        swap(tableau[i], tableau[j]);
    }
}

int main() {
    string ligne;
    vector<string> ajoutTableaux;
    vector<string> suppressionTableaux;
    vector<string> echangeTableaux;

    getline(cin, ligne);
    {
        istringstream flux(ligne);
        string nom;
        flux >> nom;
        while (flux >> nom) {
            ajoutTableaux.push_back(nom);
        }
    }

    getline(cin, ligne);
    {
        istringstream flux(ligne);
        string nom;
        flux >> nom;
        while (flux >> nom) {
            suppressionTableaux.push_back(nom);
        }
    }

    getline(cin, ligne);
    {
        istringstream flux(ligne);
        string nom;
        flux >> nom;
        while (flux >> nom) {
            echangeTableaux.push_back(nom);
        }
    }

    vector<string> modele;
    vector<string> textures;
    vector<string> sources;

    int N;
    cin >> N;

    for (int operation = 0; operation < N; operation++) {
        string commande;
        cin >> commande;

        if (commande == "AJOUTE") {
            string nom;
            cin >> nom;

            ajouter(modele, nom);

            if (contient(ajoutTableaux, "textures")) {
                ajouter(textures, nom);
            }

            if (contient(ajoutTableaux, "sources")) {
                ajouter(sources, nom);
            }
        }
        else if (commande == "SUPPRIME") {
            int c;
            cin >> c;

            vector<int> indices(c);

            for (int i = 0; i < c; i++) {
                cin >> indices[i];
            }

            supprimer(modele, indices);

            if (contient(suppressionTableaux, "textures")) {
                supprimer(textures, indices);
            }

            if (contient(suppressionTableaux, "sources")) {
                supprimer(sources, indices);
            }
        }
        else if (commande == "MONTE") {
            int i;
            cin >> i;

            if (i + 1 < static_cast<int>(modele.size())) {
                echanger(modele, i, i + 1);

                if (contient(echangeTableaux, "textures")) {
                    echanger(textures, i, i + 1);
                }

                if (contient(echangeTableaux, "sources")) {
                    echanger(sources, i, i + 1);
                }
            }
        }
        else if (commande == "DESCEND") {
            int i;
            cin >> i;

            if (i > 0) {
                echanger(modele, i, i - 1);

                if (contient(echangeTableaux, "textures")) {
                    echanger(textures, i, i - 1);
                }

                if (contient(echangeTableaux, "sources")) {
                    echanger(sources, i, i - 1);
                }
            }
        }
    }

    int longueur = max({
        modele.size(),
        textures.size(),
        sources.size()
    });

    int decales = 0;

    for (int i = 0; i < static_cast<int>(longueur); i++) {
        string m = i < static_cast<int>(modele.size()) ? modele[i] : "-";
        string t = i < static_cast<int>(textures.size()) ? textures[i] : "-";
        string s = i < static_cast<int>(sources.size()) ? sources[i] : "-";

        cout << i << " " << m << " " << t << " " << s << '\n';

        if (m != t || m != s || t != s) {
            decales++;
        }
    }

    cout << "DECALES " << decales << '\n';

    return 0;
}