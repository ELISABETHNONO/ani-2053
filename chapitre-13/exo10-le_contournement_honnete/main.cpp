#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n;

    if (!(cin >> n) || n < 0)
    {
        return 0;
    }

    int nombreDescendre = 0;
    int nombreContourner = 0;
    int nombreChercher = 0;
    int nombreHonnetes = 0;

    for (int i = 0; i < n; i++)
    {
        string nom;

        string mot;
        string droit;
        string temoin;
        string genre;
        string commentaire;
        string reversible;
        string retrait;

        int correction;
        int livraison;
        int fichiers;

        cin >> nom;

        cin >> mot >> droit;
        cin >> mot >> temoin;
        cin >> mot >> genre;
        cin >> mot >> correction;
        cin >> mot >> livraison;
        cin >> mot >> fichiers;
        cin >> mot >> commentaire;
        cin >> mot >> reversible;
        cin >> mot >> retrait;

        string decision;
        string qualite = "";

        // Première règle : absence de droit.
        if (droit == "NON")
        {
            decision = "CONTOURNER";
        }
        // Deuxième règle : absence de témoin.
        else if (temoin == "NON")
        {
            decision = "CHERCHER";
        }
        // Troisième règle : correction trop longue.
        else if (correction > livraison)
        {
            decision = "CONTOURNER_ET_TICKET";
        }
        // Quatrième règle : correction possible.
        else
        {
            decision = "DESCENDRE";
        }

        // Évaluer uniquement les décisions de contournement.
        if (decision == "CONTOURNER" ||
            decision == "CONTOURNER_ET_TICKET")
        {
            if (commentaire == "NON")
            {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON")
            {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON")
            {
                qualite = "SANS_RETRAIT";
            }
            else
            {
                qualite = "HONNETE";
            }

            nombreContourner++;

            if (qualite == "HONNETE")
            {
                nombreHonnetes++;
            }
        }
        else if (decision == "DESCENDRE")
        {
            nombreDescendre++;
        }
        else
        {
            nombreChercher++;
        }

        // Afficher la décision.
        cout << nom << " " << decision;

        if (!qualite.empty())
        {
            cout << " " << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER")
        {
            cout << " ANNONCER";
        }

        cout << '\n';
    }

    // Afficher les statistiques finales.
    cout << "DESCENDRE " << nombreDescendre << '\n';
    cout << "CONTOURNER " << nombreContourner << '\n';
    cout << "CHERCHER " << nombreChercher << '\n';
    cout << "HONNETES " << nombreHonnetes << '\n';

    return 0;
}
