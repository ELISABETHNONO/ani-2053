#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Evenement
{
    int seconde;
    string action;
};

int main()
{
    string mode;
    int intervalle;
    string documentOriginal;
    string etiquette;

    cin >> etiquette >> mode;
    cin >> etiquette >> intervalle;
    cin >> etiquette >> documentOriginal;
    cin.ignore();

    vector<Evenement> evenements;

    int seconde;
    string action;

    while (cin >> seconde >> action)
    {
        evenements.push_back({seconde, action});

        if (action == "FIN")
        {
            break;
        }
    }

    string cheminCourant = documentOriginal;

    int changements = 0;
    int documentSauve = 0;
    int E = 0;

    bool etoile = false;
    bool change = false;

    int index = 0;
    int fin = 0;

    for (int s = 0; ; ++s)
    {
        // 1. Traiter les evenements de la seconde.
        while (index < static_cast<int>(evenements.size())
               && evenements[index].seconde == s)
        {
            action = evenements[index].action;
            ++index;

            if (action == "FIN")
            {
                fin = s;
                goto finSimulation;
            }

            if (action == "CHANGE")
            {
                ++changements;
                change = true;
                etoile = true;
            }
            else if (action == "CTRL_S")
            {
                cout << s << " MANUEL "
                     << cheminCourant << " "
                     << changements << '\n';

                if (cheminCourant == documentOriginal)
                {
                    documentSauve = changements;
                }

                etoile = false;
                change = false;
                E = 0;
            }
        }

        // 2. Effectuer le Tick apres les evenements.
        if (s >= 1)
        {
            ++E;

            if (change && E >= intervalle)
            {
                string cheminSecours = cheminCourant + ".auto";

                cout << s << " AUTO "
                     << cheminSecours << " "
                     << changements << '\n';

                if (cheminSecours == documentOriginal)
                {
                    documentSauve = changements;
                }

                change = false;
                E = 0;

                if (mode == "NAIF")
                {
                    cheminCourant = cheminSecours;
                    etoile = false;
                }
            }
        }
    }

finSimulation:

    cout << "FIN " << fin << '\n';
    cout << "CHEMIN_COURANT " << cheminCourant << '\n';
    cout << "ETOILE " << (etoile ? "OUI" : "NON") << '\n';
    cout << "DOCUMENT " << documentSauve
         << " SUR " << changements << '\n';
    cout << "HORS_DOCUMENT "
         << changements - documentSauve << '\n';

    return 0;
}