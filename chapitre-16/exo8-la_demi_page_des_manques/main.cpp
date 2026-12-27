#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <cctype>

using namespace std;

// Reconnaît les lettres et les chiffres, y compris les caractères accentués UTF-8.
bool caractereMot(unsigned char c) {
    return isalnum(c) || c >= 128;
}

// Transforme les lettres majuscules en minuscules.
string minuscules(string mot) {
    string resultat;

    for (size_t i = 0; i < mot.size(); i++) {
        unsigned char c = static_cast<unsigned char>(mot[i]);

        // Lettres classiques A à Z.
        if (c >= 'A' && c <= 'Z') {
            resultat += static_cast<char>(c + 32);
        }
        // Lettres accentuées majuscules encodées en UTF-8.
        else if (c == 0xC3 && i + 1 < mot.size()) {
            unsigned char suivant =
                static_cast<unsigned char>(mot[i + 1]);

            if (suivant >= 0x80 && suivant <= 0x9E &&
                suivant != 0x97) {
                resultat += static_cast<char>(c);
                resultat += static_cast<char>(suivant + 0x20);
                i++;
            } else {
                resultat += static_cast<char>(c);
            }
        } else {
            resultat += static_cast<char>(c);
        }
    }

    return resultat;
}

// Découpe une ligne en mots.
vector<string> decouperMots(const string& ligne) {
    vector<string> mots;
    string mot;

    for (unsigned char c : ligne) {
        if (caractereMot(c)) {
            mot += static_cast<char>(c);
        } else {
            if (!mot.empty()) {
                mots.push_back(minuscules(mot));
                mot.clear();
            }
        }
    }

    if (!mot.empty()) {
        mots.push_back(minuscules(mot));
    }

    return mots;
}

// Vérifie si un mot est une année commençant par 20.
bool estAnnee(const string& mot) {
    if (mot.size() != 4 || mot.substr(0, 2) != "20") {
        return false;
    }

    for (char c : mot) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    return true;
}

int main() {
    const set<string> excuses = {
        "désolé", "désolée", "désolés",
        "malheureusement", "pardon", "excusez", "hélas"
    };

    const set<string> promesses = {
        "bientôt", "prochaine", "prochainement",
        "futur", "future", "ultérieurement"
    };

    const set<string> jargons = {
        "texture", "sérialiser", "sérialisation",
        "importer", "instance", "compiler",
        "pointeur", "mémoire", "bibliothèque", "shader"
    };

    string ligne;

    int numero = 0;
    int totalExcuses = 0;
    int totalPromesses = 0;
    int totalJargons = 0;

    while (getline(cin, ligne)) {
        vector<string> mots = decouperMots(ligne);

        // Ignore les lignes vides ou contenant seulement des espaces.
        if (mots.empty()) {
            continue;
        }

        numero++;

        bool excuse = false;
        bool promesse = false;
        bool jargon = false;

        for (const string& mot : mots) {
            if (excuses.count(mot)) {
                excuse = true;
            }

            if (promesses.count(mot) || estAnnee(mot)) {
                promesse = true;
            }

            if (jargons.count(mot)) {
                jargon = true;
            }
        }

        cout << numero;

        if (!excuse && !promesse && !jargon) {
            cout << " OK";
        } else {
            if (excuse) {
                cout << " EXCUSE";
                totalExcuses++;
            }

            if (promesse) {
                cout << " PROMESSE";
                totalPromesses++;
            }

            if (jargon) {
                cout << " JARGON";
                totalJargons++;
            }
        }

        cout << '\n';
    }

    cout << "LIGNES " << numero << '\n';
    cout << "EXCUSES " << totalExcuses << '\n';
    cout << "PROMESSES " << totalPromesses << '\n';
    cout << "JARGONS " << totalJargons << '\n';

    string longueur = numero > 20 ? "TROP_LONG" : "OK";

    cout << "LONGUEUR " << longueur << '\n';

    string verdict;

    if (numero == 0) {
        verdict = "VIDE";
    } else if (totalExcuses == 0 &&
               totalPromesses == 0 &&
               totalJargons == 0 &&
               longueur == "OK") {
        verdict = "HONNETE";
    } else {
        verdict = "A_RECRIRE";
    }

    cout << "VERDICT " << verdict << '\n';

    return 0;
}
