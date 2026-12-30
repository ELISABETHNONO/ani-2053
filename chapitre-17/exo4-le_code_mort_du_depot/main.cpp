#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Membre {
    string nom;
    int ecritures = 0;
    bool lu = false;
    string verdict;
};

struct Tri {
    string nom;
    string verdict;
};

int main() {
    vector<Membre> membres;
    vector<string> macros;
    vector<Tri> tris;

    string commande;

    while (cin >> commande) {
        if (commande == "MEMBRE") {
            Membre m;
            cin >> m.nom;
            membres.push_back(m);
        }
        else if (commande == "ECRIT") {
            string nom, lieu;
            cin >> nom >> lieu;

            for (Membre& m : membres) {
                if (m.nom == nom) {
                    m.ecritures++;
                    break;
                }
            }
        }
        else if (commande == "LIT") {
            string nom, lieu;
            cin >> nom >> lieu;

            for (Membre& m : membres) {
                if (m.nom == nom) {
                    m.lu = true;
                    break;
                }
            }
        }
        else if (commande == "MACRO") {
            string prefixe;
            cin >> prefixe;
            macros.push_back(prefixe);
        }
        else if (commande == "TRI") {
            Tri t;
            cin >> t.nom >> t.verdict;
            tris.push_back(t);
        }
    }

    int lus = 0;
    int morts = 0;
    int douteux = 0;
    int tries = 0;
    int fauxPositifs = 0;
    int defauts = 0;
    int vraisPositifs = 0;

    for (Membre& m : membres) {
        if (m.lu) {
            lus++;
            continue;
        }

        bool prefixeMacro = false;

        for (const string& prefixe : macros) {
            if (m.nom.compare(0, prefixe.size(), prefixe) == 0) {
                prefixeMacro = true;
                break;
            }
        }

        if (prefixeMacro) {
            douteux++;

            cout << m.nom << " DOUTEUX "
                 << m.ecritures << '\n';
        }
        else {
            morts++;

            string verdict = "";

            for (const Tri& t : tris) {
                if (t.nom == m.nom) {
                    verdict = t.verdict;
                    break;
                }
            }

            cout << m.nom << " MORT " << m.ecritures;

            if (!verdict.empty()) {
                cout << " " << verdict;

                tries++;

                if (verdict == "FAUX_POSITIF") {
                    fauxPositifs++;
                }
                else if (verdict == "DEFAUT") {
                    defauts++;
                    vraisPositifs++;
                }
                else if (verdict == "RESTE") {
                    vraisPositifs++;
                }
            }

            cout << '\n';
        }
    }

    cout << "LUS " << lus << '\n';
    cout << "MORTS " << morts << '\n';
    cout << "DOUTEUX " << douteux << '\n';
    cout << "TRIES " << tries << '\n';
    cout << "FAUX_POSITIFS " << fauxPositifs << '\n';
    cout << "DEFAUTS " << defauts << '\n';

    cout << "PRECISION ";

    if (tries == 0) {
        cout << "NON_MESUREE";
    }
    else {
        cout << vraisPositifs << "/" << tries;
    }

    cout << '\n';

    return 0;
}