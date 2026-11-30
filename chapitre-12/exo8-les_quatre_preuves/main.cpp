#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    // Lecture des avertissements.
    string etiquette;
    int avertissementsAvant;
    int avertissementsApres;

    cin >> etiquette >> avertissementsAvant >> avertissementsApres;

    // Lecture des tests.
    int totalTests;
    int echecs;

    cin >> etiquette >> totalTests >> echecs;

    // Lecture des captures.
    int hauteur;
    int largeur;

    cin >> etiquette >> hauteur >> largeur;

    vector<string> captureAvant(hauteur);
    vector<string> captureApres(hauteur);

    for (int i = 0; i < hauteur; ++i)
    {
        cin >> captureAvant[i];
    }

    for (int i = 0; i < hauteur; ++i)
    {
        cin >> captureApres[i];
    }

    // Lecture du compte rendu d'utilisation.
    string usage;
    cin >> etiquette >> usage;

    // Analyse des captures.
    int differences = 0;
    int premiereLigne = 0;
    int premiereColonne = 0;

    for (int i = 0; i < hauteur; ++i)
    {
        for (int j = 0; j < largeur; ++j)
        {
            if (captureAvant[i][j] != captureApres[i][j])
            {
                ++differences;

                if (premiereLigne == 0)
                {
                    premiereLigne = i + 1;
                    premiereColonne = j + 1;
                }
            }
        }
    }

    int coutTotal = 0;
    int preuveTombee = 0;

    // PREUVE 1 : COMPILATION.
    coutTotal += 30;

    if (avertissementsApres <= avertissementsAvant)
    {
        cout << "1 COMPILATION OK\n";
    }
    else
    {
        cout << "1 COMPILATION ECHEC +"
             << avertissementsApres - avertissementsAvant << '\n';

        preuveTombee = 1;
    }

    // PREUVE 2 : TESTS.
    if (preuveTombee == 0)
    {
        coutTotal += 60;

        if (totalTests == 0)
        {
            cout << "2 TESTS ECHEC AUCUN_TEST\n";
            preuveTombee = 2;
        }
        else if (echecs > 0)
        {
            cout << "2 TESTS ECHEC " << echecs << '\n';
            preuveTombee = 2;
        }
        else
        {
            cout << "2 TESTS OK " << totalTests << '\n';
        }
    }
    else
    {
        cout << "2 TESTS NON_JOUEE\n";
    }

    // PREUVE 3 : CAPTURES.
    if (preuveTombee == 0)
    {
        coutTotal += 180;

        if (differences == 0)
        {
            cout << "3 CAPTURES OK\n";
        }
        else
        {
            cout << "3 CAPTURES ECHEC "
                 << differences << " "
                 << premiereLigne << " "
                 << premiereColonne << '\n';

            preuveTombee = 3;
        }
    }
    else
    {
        cout << "3 CAPTURES NON_JOUEE\n";
    }

    // PREUVE 4 : USAGE.
    if (preuveTombee == 0)
    {
        coutTotal += 600;

        if (usage == "RAS")
        {
            cout << "4 USAGE OK\n";
        }
        else
        {
            cout << "4 USAGE ECHEC\n";
            preuveTombee = 4;
        }
    }
    else
    {
        cout << "4 USAGE NON_JOUEE\n";
    }

    // Resultat final.
    cout << "COUT " << coutTotal << '\n';

    if (preuveTombee == 0)
    {
        cout << "VERDICT RIEN_CASSE\n";
    }
    else
    {
        cout << "VERDICT CASSE " << preuveTombee << '\n';
    }

    return 0;
}