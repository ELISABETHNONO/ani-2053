#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

struct Modification
{
    string nom;
    int lignes = 0;
    int contacts = 0;
    int touchees = 0;
    int risque = 0;
};

int main()
{
    vector<Modification> modifications;

    Modification* modificationCourante = nullptr;

    bool fichierExistant = false;
    bool dansUnBloc = false;

    string ligne;

    while (getline(cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        // Nouvelle modification.
        if (ligne.rfind("PATCH ", 0) == 0)
        {
            string nom = ligne.substr(6);

            modifications.push_back(Modification{});
            modificationCourante = &modifications.back();

            modificationCourante->nom = nom;

            fichierExistant = false;
            dansUnBloc = false;

            continue;
        }

        // Nouveau fichier.
        if (ligne.rfind("FICHIER ", 0) == 0)
        {
            istringstream flux(ligne);

            string mot;
            string nomFichier;
            string typeFichier;

            flux >> mot >> nomFichier >> typeFichier;

            fichierExistant = (typeFichier == "EXISTANT");

            // Un nouveau fichier commence un nouveau contexte.
            dansUnBloc = false;

            continue;
        }

        if (modificationCourante == nullptr)
        {
            continue;
        }

        char signe = ligne[0];

        if (signe == '=')
        {
            // Une ligne gardee termine le bloc.
            dansUnBloc = false;
        }
        else if (signe == '+' || signe == '-')
        {
            // Toute ligne ajoutee ou retiree compte.
            modificationCourante->lignes++;

            if (fichierExistant)
            {
                // Un nouveau bloc commence.
                if (!dansUnBloc)
                {
                    modificationCourante->contacts++;
                    dansUnBloc = true;
                }

                // Une ligne retiree d'un fichier existant.
                if (signe == '-')
                {
                    modificationCourante->touchees++;
                }
            }
        }
    }

    // Aucune modification.
    if (modifications.empty())
    {
        cout << "AUCUN\n";
        return 0;
    }

    // Calcul du risque et du verdict.
    for (Modification& modification : modifications)
    {
        modification.risque =
            modification.contacts + modification.touchees;

        cout << modification.nom
             << " LIGNES " << modification.lignes
             << " CONTACTS " << modification.contacts
             << " TOUCHEES " << modification.touchees
             << " RISQUE " << modification.risque
             << " VERDICT "
             << (modification.touchees == 0
                 ? "AJOUT"
                 : "MODIFICATION")
             << '\n';
    }

    // Recherche de la modification la plus sure.
    int indicePlusSur = 0;

    // Recherche de la modification la plus courte.
    int indicePlusCourt = 0;

    for (int i = 1; i < static_cast<int>(modifications.size()); ++i)
    {
        if (modifications[i].risque <
            modifications[indicePlusSur].risque)
        {
            indicePlusSur = i;
        }

        if (modifications[i].lignes <
            modifications[indicePlusCourt].lignes)
        {
            indicePlusCourt = i;
        }
    }

    cout << "LE_PLUS_SUR "
         << modifications[indicePlusSur].nom << '\n';

    cout << "LE_PLUS_COURT "
         << modifications[indicePlusCourt].nom << '\n';

    return 0;
}