#include <iostream>
#include <vector>
#include <string>
#include <set>

using namespace std;

struct Temoin {
    string classe;
    string propriete;
    int lignes;
    int controle;
    int diff;
    string diff2;
};

int main() {
    int n;
    cin >> n;

    vector<Temoin> temoins;
    set<string> classes;

    int serie = 0;
    int agit = 0;
    int negatifsConfirmes = 0;
    int selonLeCas = 0;
    int aReprendre = 0;

    for (int i = 0; i < n; i++) {
        Temoin t;

        cin >> t.classe >> t.propriete
            >> t.lignes >> t.controle
            >> t.diff >> t.diff2;

        temoins.push_back(t);
    }

    for (const Temoin& t : temoins) {
        string verdict;

        if (classes.find(t.classe) != classes.end()) {
            verdict = "HORS_SERIE";
        }
        else {
            classes.insert(t.classe);

            serie++;

            if (t.lignes > 50) {
                verdict = "TROP_LONG";
                aReprendre++;
            }
            else if (t.controle == 0) {
                verdict = "TEMOIN_A_REVOIR";
                aReprendre++;
            }
            else if (t.diff > 0) {
                verdict = "AGIT";
                agit++;
            }
            else if (t.diff2 == "-") {
                verdict = "A_CONFIRMER";
                aReprendre++;
            }
            else if (stoi(t.diff2) > 0) {
                verdict = "SELON_LE_CAS";
                selonLeCas++;
            }
            else {
                verdict = "NEGATIF_CONFIRME";
                negatifsConfirmes++;
            }
        }

        cout << t.classe << "." << t.propriete
             << " " << verdict << '\n';
    }

    cout << "SERIE " << serie << '\n';
    cout << "AGIT " << agit << '\n';
    cout << "NEGATIFS_CONFIRMES " << negatifsConfirmes << '\n';
    cout << "SELON_LE_CAS " << selonLeCas << '\n';
    cout << "A_REPRENDRE " << aReprendre << '\n';

    string bilan = "INCOMPLET";

    if (serie >= 5 && aReprendre == 0) {
        bilan = "COMPLET";
    }

    cout << "BILAN " << bilan << '\n';

    return 0;
}