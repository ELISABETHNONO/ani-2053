#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

struct Module {
    string nom;
    vector<string> dependances;
};

int main() {
    int n;
    cin >> n;

    vector<Module> modules(n);
    map<string, int> indices;

    for (int i = 0; i < n; i++) {
        int k;

        cin >> modules[i].nom >> k;

        indices[modules[i].nom] = i;

        for (int j = 0; j < k; j++) {
            string dep;
            cin >> dep;
            modules[i].dependances.push_back(dep);
        }
    }

    int externes = 0;

    vector<int> degres(n, 0);
    vector<vector<int>> suivants(n);
    vector<vector<int>> dependancesInternes(n);

    vector<int> nombreDependants(n, 0);

    vector<int> hauteur(n, 1);
    vector<int> precedent(n, -1);

    vector<string> socles;
    vector<string> sommets;

    for (int i = 0; i < n; i++) {
        for (const string& nomDep : modules[i].dependances) {
            auto it = indices.find(nomDep);

            if (it == indices.end()) {
                externes++;
            }
            else {
                int dep = it->second;

                degres[i]++;
                suivants[dep].push_back(i);
                dependancesInternes[i].push_back(dep);
                nombreDependants[dep]++;
            }
        }

        if (degres[i] == 0) {
            socles.push_back(modules[i].nom);
        }
    }

    for (int i = 0; i < n; i++) {
        if (nombreDependants[i] == 0) {
            sommets.push_back(modules[i].nom);
        }
    }

    sort(socles.begin(), socles.end());
    sort(sommets.begin(), sommets.end());

    set<pair<string, int>> prets;

    for (int i = 0; i < n; i++) {
        if (degres[i] == 0) {
            prets.insert({modules[i].nom, i});
        }
    }

    vector<int> ordre;
    vector<bool> construits(n, false);

    while (!prets.empty()) {
        int courant = prets.begin()->second;
        prets.erase(prets.begin());

        construits[courant] = true;
        ordre.push_back(courant);

        for (int suivant : suivants[courant]) {
            if (hauteur[courant] + 1 > hauteur[suivant]) {
                hauteur[suivant] = hauteur[courant] + 1;
                precedent[suivant] = courant;
            }
            else if (hauteur[courant] + 1 == hauteur[suivant]) {
                if (precedent[suivant] == -1 ||
                    modules[courant].nom <
                    modules[precedent[suivant]].nom) {
                    precedent[suivant] = courant;
                }
            }

            degres[suivant]--;

            if (degres[suivant] == 0) {
                prets.insert({modules[suivant].nom, suivant});
            }
        }
    }

    vector<string> bloques;

    for (int i = 0; i < n; i++) {
        if (!construits[i]) {
            bloques.push_back(modules[i].nom);
        }
    }

    sort(bloques.begin(), bloques.end());

    cout << "ORDRE";

    if (ordre.empty()) {
        cout << " AUCUN";
    }
    else {
        for (int i : ordre) {
            cout << " " << modules[i].nom;
        }
    }

    cout << '\n';

    if (n == 0) {
        cout << "CHAINE 0\n";
    }
    else if (!bloques.empty()) {
        cout << "CHAINE INDEFINIE\n";
    }
    else {
        int sommet = 0;

        for (int i = 1; i < n; i++) {
            if (hauteur[i] > hauteur[sommet] ||
                (hauteur[i] == hauteur[sommet] &&
                 modules[i].nom < modules[sommet].nom)) {
                sommet = i;
            }
        }

        vector<string> chaine;

        int courant = sommet;

        while (courant != -1) {
            chaine.push_back(modules[courant].nom);
            courant = precedent[courant];
        }

        reverse(chaine.begin(), chaine.end());

        cout << "CHAINE " << chaine.size();

        for (const string& nom : chaine) {
            if (&nom == &chaine.front()) {
                cout << " " << nom;
            }
            else {
                cout << ">" << nom;
            }
        }

        cout << '\n';
    }

    cout << "SOCLES";

    if (socles.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : socles) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    cout << "SOMMETS";

    if (sommets.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : sommets) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    cout << "EXTERNES " << externes << '\n';

    cout << "BLOQUES";

    if (bloques.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : bloques) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    return 0;
}