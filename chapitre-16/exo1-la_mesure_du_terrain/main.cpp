#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <stack>

using namespace std;

struct Fichier {
    string nom;
    string lieu;
    long long lignes;
};

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers(n);
    unordered_map<string, int> indices;
    vector<long long> totauxLieux;
    vector<string> nomsLieux;

    unordered_map<string, int> indicesLieux;

    long long total = 0;

    for (int i = 0; i < n; i++) {
        cin >> fichiers[i].nom
            >> fichiers[i].lieu
            >> fichiers[i].lignes;

        indices[fichiers[i].nom] = i;
        total += fichiers[i].lignes;

        if (indicesLieux.find(fichiers[i].lieu) == indicesLieux.end()) {
            indicesLieux[fichiers[i].lieu] = nomsLieux.size();
            nomsLieux.push_back(fichiers[i].lieu);
            totauxLieux.push_back(0);
        }

        totauxLieux[indicesLieux[fichiers[i].lieu]] += fichiers[i].lignes;
    }

    vector<vector<int>> inclusions(n);
    vector<int> nombreInclus(n, 0);

    int m;
    cin >> m;

    for (int i = 0; i < m; i++) {
        string a, b;
        cin >> a >> b;

        int source = indices[a];
        int destination = indices[b];

        inclusions[source].push_back(destination);
        nombreInclus[destination]++;
    }

    vector<int> entrees;

    for (int i = 0; i < n; i++) {
        if (nombreInclus[i] == 0) {
            entrees.push_back(i);
        }
    }

    long long totalEntrees = 0;
    long long meilleurAvec = -1;
    int meilleurEntree = -1;

    for (int entree : entrees) {
        vector<bool> visite(n, false);
        stack<int> pile;

        pile.push(entree);
        visite[entree] = true;

        long long avec = 0;

        while (!pile.empty()) {
            int courant = pile.top();
            pile.pop();

            avec += fichiers[courant].lignes;

            for (int voisin : inclusions[courant]) {
                if (!visite[voisin]) {
                    visite[voisin] = true;
                    pile.push(voisin);
                }
            }
        }

        cout << fichiers[entree].nom
             << " SEUL " << fichiers[entree].lignes
             << " AVEC " << avec << '\n';

        totalEntrees += fichiers[entree].lignes;

        if (avec > meilleurAvec) {
            meilleurAvec = avec;
            meilleurEntree = entree;
        }
    }

    for (int i = 0; i < static_cast<int>(nomsLieux.size()); i++) {
        cout << "LIEU " << nomsLieux[i]
             << " " << totauxLieux[i] << '\n';
    }

    long long cachees = total - totalEntrees;

    cout << "TOTAL " << total << '\n';
    cout << "ENTREES " << totalEntrees << '\n';
    cout << "CACHEES " << cachees << '\n';

    if (meilleurEntree == -1) {
        cout << "COMMENCER_PAR AUCUN\n";
    } else {
        cout << "COMMENCER_PAR "
             << fichiers[meilleurEntree].nom << '\n';
    }

    long long part = 0;

    if (meilleurEntree != -1 && total > 0) {
        part = (100 * meilleurAvec) / total;
    }

    cout << "PART " << part << '\n';

    return 0;
}