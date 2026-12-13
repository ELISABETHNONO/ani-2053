#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

struct Calcul
{
    string nom;
    int nombre;
};

int main()
{
    set<string> offres;
    vector<Calcul> calculs;
    map<string, int> positions;

    int appels = 0;

    string premier, type, nom;

    while (cin >> premier)
    {
        if (premier == "OFFRE")
        {
            cin >> nom;
            offres.insert(nom);
        }
        else
        {
            cin >> type >> nom;

            if (type == "APPELLE")
            {
                appels++;
            }
            else if (type == "CALCULE")
            {
                if (positions.find(nom) == positions.end())
                {
                    positions[nom] = calculs.size();
                    calculs.push_back({nom, 0});
                }

                calculs[positions[nom]].nombre++;
            }
        }
    }

    int manques = 0;
    int doublons = 0;

    string premierManque = "AUCUN";
    int maximum = 0;

    for (const Calcul& calcul : calculs)
    {
        if (offres.find(calcul.nom) != offres.end())
        {
            cout << calcul.nom << " DOUBLON "
                 << calcul.nombre << '\n';

            doublons++;
        }
        else
        {
            cout << calcul.nom << " MANQUE "
                 << calcul.nombre << '\n';

            manques++;

            if (calcul.nombre > maximum)
            {
                maximum = calcul.nombre;
                premierManque = calcul.nom;
            }
        }
    }

    cout << "APPELS " << appels << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DOUBLONS " << doublons << '\n';
    cout << "PREMIER_MANQUE " << premierManque << '\n';

    return 0;
}