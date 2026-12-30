#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <set>

using namespace std;

struct Affirmation {
    string rubrique;
    string id;
    string nature;
    string preuve;
};

int main() {
    vector<Affirmation> affirmations;
    set<string> liste;
    set<string> questions;

    string ligne;
    int nombreQuestions = 0;

    while (getline(cin, ligne)) {
        stringstream ss(ligne);

        string commande;
        ss >> commande;

        if (commande == "AFFIRMATION") {
            Affirmation a;

            ss >> a.rubrique >> a.id >> a.nature >> a.preuve;

            affirmations.push_back(a);
        }
        else if (commande == "LISTE") {
            string id;
            ss >> id;

            liste.insert(id);
        }
        else if (commande == "QUESTION") {
            string rubrique;
            ss >> rubrique;

            questions.insert(rubrique);
            nombreQuestions++;
        }
    }

    vector<string> rubriques = {
        "FAIT", "POSSEDE", "ENTREES", "PIEGES", "DETTES"
    };

    int compteurs[5] = {0, 0, 0, 0, 0};

    vector<string> nonVerifiees;
    vector<string> oubliees;

    int verifiees = 0;

    for (const Affirmation& a : affirmations) {
        for (int i = 0; i < 5; i++) {
            if (a.rubrique == rubriques[i]) {
                compteurs[i]++;
                break;
            }
        }

        bool verifiee = false;

        if (a.preuve == "MESURE") {
            verifiee = true;
        }
        else if (a.preuve == "LU" && a.nature == "PHRASE") {
            verifiee = true;
        }

        if (verifiee) {
            verifiees++;
        }
        else {
            nonVerifiees.push_back(a.id);

            if (liste.find(a.id) == liste.end()) {
                oubliees.push_back(a.id);
            }
        }
    }

    // Affichage des cinq rubriques
    for (int i = 0; i < 5; i++) {
        cout << rubriques[i] << " " << compteurs[i] << '\n';
    }

    // Affirmations vérifiées
    cout << "VERIFIEES " << verifiees << '\n';

    // Affirmations non vérifiées
    cout << "NON_VERIFIEES " << nonVerifiees.size();

    for (const string& id : nonVerifiees) {
        cout << " " << id;
    }

    cout << '\n';

    // Affirmations oubliées
    cout << "OUBLIEES " << oubliees.size();

    for (const string& id : oubliees) {
        cout << " " << id;
    }

    cout << '\n';

    // Nombre de questions
    cout << "QUESTIONS " << nombreQuestions << '\n';

    // Rubriques à reprendre
    cout << "A_REPRENDRE";

    bool aucuneQuestion = true;

    for (const string& rubrique : rubriques) {
        if (questions.find(rubrique) != questions.end()) {
            cout << " " << rubrique;
            aucuneQuestion = false;
        }
    }

    if (aucuneQuestion) {
        cout << " AUCUNE";
    }

    cout << '\n';

    // Détermination du verdict
    bool incomplet = false;

    for (int i = 0; i < 5; i++) {
        if (compteurs[i] == 0) {
            incomplet = true;
        }
    }

    cout << "VERDICT ";

    if (incomplet) {
        cout << "INCOMPLET";
    }
    else if (!oubliees.empty()) {
        cout << "OUBLIS";
    }
    else if (nombreQuestions > 0) {
        cout << "A_CORRIGER";
    }
    else {
        cout << "UTILISABLE";
    }

    cout << '\n';

    return 0;
}