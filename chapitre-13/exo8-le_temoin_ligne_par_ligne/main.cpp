#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Ligne
{
    int numero;
    string auteur;
    vector<int> dependances;
    string texte;
    bool gardee = true;
};

int main()
{
    string mot;
    int r;

    if (!(cin >> mot >> r) || r < 1)
    {
        return 0;
    }

    vector<int> defaut(r);

    for (int i = 0; i < r; i++)
    {
        cin >> defaut[i];
    }

    int n;

    if (!(cin >> n) || n < 0)
    {
        return 0;
    }

    vector<Ligne> lignes(n);

    cin.ignore();

    for (int i = 0; i < n; i++)
    {
        int d;

        cin >> lignes[i].numero
            >> lignes[i].auteur
            >> d;

        lignes[i].dependances.resize(d);

        for (int j = 0; j < d; j++)
        {
            cin >> lignes[i].dependances[j];
        }

        getline(cin, lignes[i].texte);

        if (!lignes[i].texte.empty() &&
            lignes[i].texte[0] == ' ')
        {
            lignes[i].texte.erase(0, 1);
        }
    }

    int essais = 0;
    int refus = 0;

    vector<int> decisives;

    for (int i = n - 1; i >= 0; i--)
    {
        essais++;

        lignes[i].gardee = false;

        bool compile = true;

        // Vérifier les dépendances des lignes encore gardées.
        for (int j = 0; j < n; j++)
        {
            if (!lignes[j].gardee)
            {
                continue;
            }

            for (int dep : lignes[j].dependances)
            {
                for (int k = 0; k < n; k++)
                {
                    if (lignes[k].numero == dep &&
                        !lignes[k].gardee)
                    {
                        compile = false;
                    }
                }
            }
        }

        // Si la compilation échoue, remettre la ligne.
        if (!compile)
        {
            lignes[i].gardee = true;
            refus++;
            continue;
        }

        // Vérifier si une ligne du défaut a disparu.
        bool defautPresent = true;

        for (int numero : defaut)
        {
            bool trouve = false;

            for (int j = 0; j < n; j++)
            {
                if (lignes[j].numero == numero &&
                    lignes[j].gardee)
                {
                    trouve = true;
                    break;
                }
            }

            if (!trouve)
            {
                defautPresent = false;
                break;
            }
        }

        // Si le défaut a disparu, la ligne est décisive.
        if (!defautPresent)
        {
            lignes[i].gardee = true;
            decisives.push_back(lignes[i].numero);
        }
    }

    int nombreGardees = 0;

    // Afficher les lignes gardées dans l'ordre.
    for (const Ligne &ligne : lignes)
    {
        if (ligne.gardee)
        {
            cout << ligne.numero << " " << ligne.texte << '\n';
            nombreGardees++;
        }
    }

    sort(decisives.begin(), decisives.end());

    cout << "LIGNES " << nombreGardees << '\n';
    cout << "ESSAIS " << essais << '\n';
    cout << "REFUS " << refus << '\n';

    cout << "DECISIVES";

    for (int numero : decisives)
    {
        cout << " " << numero;
    }

    cout << '\n';

    // Chercher la plus petite ligne décisive de l'application.
    int premiereLigneApp = -1;

    for (int numero : decisives)
    {
        for (const Ligne &ligne : lignes)
        {
            if (ligne.numero == numero &&
                ligne.auteur == "APP")
            {
                if (premiereLigneApp == -1 ||
                    numero < premiereLigneApp)
                {
                    premiereLigneApp = numero;
                }
            }
        }
    }

    if (premiereLigneApp != -1)
    {
        cout << "VERDICT REGARDEZ_LIGNE "
             << premiereLigneApp << '\n';
    }
    else
    {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}
