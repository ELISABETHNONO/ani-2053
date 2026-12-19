#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

int main() {
    uint64_t elements;
    uint64_t taille;

    cin >> elements >> taille;

    int m;
    cin >> m;

    uint64_t totalInverse = 0;
    uint64_t totalInstantane = 0;

    int inversesAEcrire = 0;
    int plusCheres = 0;

    bool deplacerVu = false;
    bool tournerVu = false;
    bool reordonnerVu = false;
    bool supprimerVu = false;
    bool rangerVu = false;
    bool ajouterVu = false;

    for (int i = 0; i < m; i++) {
        string operation;
        cin >> operation;

        uint64_t k = 0;

        if (operation != "REORDONNER") {
            cin >> k;
        }

        uint64_t inverse = 0;
        uint64_t instantane = elements * taille;

        if (operation == "DEPLACER") {
            inverse = 8 + 4 * k;

            if (!deplacerVu) {
                deplacerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "TOURNER") {
            inverse = 4 + 4 * k;

            if (!tournerVu) {
                tournerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "REORDONNER") {
            inverse = 8;

            if (!reordonnerVu) {
                reordonnerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "SUPPRIMER") {
            inverse = k * (taille + 4);

            if (!supprimerVu) {
                supprimerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "RANGER") {
            inverse = 12 * k;

            if (!rangerVu) {
                rangerVu = true;
                inversesAEcrire++;
            }
        }
        else if (operation == "AJOUTER") {
            inverse = 4 * k;

            if (!ajouterVu) {
                ajouterVu = true;
                inversesAEcrire++;
            }
        }

        string retenu;

        if (inverse < instantane) {
            retenu = "INVERSE";
        } else {
            retenu = "INSTANTANE";
            plusCheres++;
        }

        cout << operation
             << " INVERSE " << inverse
             << " INSTANTANE " << instantane
             << " RETENU " << retenu << '\n';

        totalInverse += inverse;
        totalInstantane += instantane;

        if (operation == "SUPPRIMER") {
            elements -= k;
        }
        else if (operation == "AJOUTER") {
            elements += k;
        }
    }

    cout << "TOTAL_INVERSE " << totalInverse << '\n';
    cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
    cout << "INVERSES_A_ECRIRE " << inversesAEcrire << '\n';
    cout << "PLUS_CHERES " << plusCheres << '\n';
    cout << "ELEMENTS " << elements << '\n';

    return 0;
}