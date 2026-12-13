#include <iostream>
#include <string>
#include <map>

using namespace std;

int main()
{
    map<string, int> dossiers;

    string chemin;
    int racine = 0;
    int fichiers = 0;

    while (cin >> chemin)
    {
        fichiers++;

        size_t position = chemin.find('/');

        if (position == string::npos)
        {
            racine++;
        }
        else
        {
            string dossier = chemin.substr(0, position);
            dossiers[dossier]++;
        }
    }

    int maximum = 0;
    int deuxieme = 0;
    string plusGrosDossier;

    for (const auto& element : dossiers)
    {
        cout << element.first << " " << element.second << '\n';

        if (element.second > maximum)
        {
            deuxieme = maximum;
            maximum = element.second;
            plusGrosDossier = element.first;
        }
        else if (element.second > deuxieme)
        {
            deuxieme = element.second;
        }
    }

    string deborde = "AUCUN";

    if (dossiers.size() >= 2 && maximum >= 6 && maximum >= 3 * deuxieme)
    {
        deborde = plusGrosDossier;
    }

    cout << "RACINE " << racine << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "FICHIERS " << fichiers << '\n';
    cout << "DEBORDE " << deborde << '\n';

    return 0;
}