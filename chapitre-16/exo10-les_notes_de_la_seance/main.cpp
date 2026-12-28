#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Note {
    string heure;
    string genre;
    int secondes;
    int valeur;
    int cout;
    string nom;
};

struct Correction {
    string nom;
    int valeur;
    int cout;
    int ordre;
};

int main() {
    vector<Correction> corrections;
    vector<string> abandons;

    int notes = 0;
    int hesitations = 0;
    int questions = 0;
    int contournements = 0;
    int nonEssayes = 0;
    int abandonsCount = 0;
    int annulations = 0;

    string premiereAnnulation = "AUCUNE";
    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        Note note;
        stringstream flux(ligne);

        flux >> note.heure
             >> note.genre
             >> note.secondes
             >> note.valeur
             >> note.cout
             >> note.nom;

        if (note.genre == "HESITATION" && note.secondes < 3) {
            continue;
        }

        notes++;

        if (note.genre == "HESITATION") {
            hesitations++;
        }
        else if (note.genre == "QUESTION") {
            questions++;
        }
        else if (note.genre == "CONTOURNEMENT") {
            contournements++;
        }
        else if (note.genre == "NON_ESSAYE") {
            nonEssayes++;
        }
        else if (note.genre == "ABANDON") {
            abandonsCount++;
            abandons.push_back(note.nom);
        }
        else if (note.genre == "ANNULATION") {
            annulations++;

            if (premiereAnnulation == "AUCUNE") {
                premiereAnnulation = note.heure;
            }
        }

        bool trouve = false;

        for (Correction& correction : corrections) {
            if (correction.nom == note.nom) {
                correction.valeur = max(correction.valeur, note.valeur);
                trouve = true;
                break;
            }
        }

        if (!trouve) {
            Correction correction;

            correction.nom = note.nom;
            correction.valeur = note.valeur;
            correction.cout = note.cout;
            correction.ordre = static_cast<int>(corrections.size());

            corrections.push_back(correction);
        }
    }

    vector<Correction> jourMeme;
    vector<Correction> ensuite;

    for (const Correction& correction : corrections) {
        if (correction.cout <= 5) {
            jourMeme.push_back(correction);
        }
        else {
            ensuite.push_back(correction);
        }
    }

    sort(ensuite.begin(), ensuite.end(),
        [](const Correction& a, const Correction& b) {
            if (a.valeur != b.valeur) {
                return a.valeur > b.valeur;
            }

            if (a.cout != b.cout) {
                return a.cout < b.cout;
            }

            return a.ordre < b.ordre;
        });

    cout << "NOTES " << notes << '\n';
    cout << "HESITATIONS " << hesitations << '\n';
    cout << "QUESTIONS " << questions << '\n';
    cout << "CONTOURNEMENTS " << contournements << '\n';
    cout << "NON_ESSAYES " << nonEssayes << '\n';
    cout << "ABANDONS " << abandonsCount << '\n';
    cout << "ANNULATIONS " << annulations << '\n';

    cout << "PREMIERE_ANNULATION " << premiereAnnulation << '\n';

    cout << "LE_PLUS_GRAVE";

    if (abandons.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const string& nom : abandons) {
            cout << " " << nom;
        }
    }

    cout << '\n';

    cout << "JOUR_MEME";

    if (jourMeme.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const Correction& correction : jourMeme) {
            cout << " " << correction.nom;
        }
    }

    cout << '\n';

    cout << "ENSUITE";

    if (ensuite.empty()) {
        cout << " AUCUN";
    }
    else {
        for (const Correction& correction : ensuite) {
            cout << " " << correction.nom;
        }
    }

    cout << '\n';

    return 0;
}