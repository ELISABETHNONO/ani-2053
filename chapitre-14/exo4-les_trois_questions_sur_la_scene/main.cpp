#include <iostream>
#include <string>
#include <vector>
#include <set>

using namespace std;

int main()
{
    vector<string> membres;
    vector<string> methodesPubliques;

    set<string> membresVus;
    set<string> methodesVues;
    set<string> appelants;
    set<string> applications;

    string genre;
    long long corpsEvites = 0;

    bool appelMoteur = false;

    while (cin >> genre)
    {
        if (genre == "MEMBRE")
        {
            string nom;
            cin >> nom;

            if (membresVus.insert(nom).second)
            {
                membres.push_back(nom);
            }
        }
        else if (genre == "METHODE")
        {
            string nom, acces;
            cin >> nom >> acces;

            if (acces == "PUBLIQUE" && methodesVues.insert(nom).second)
            {
                methodesPubliques.push_back(nom);
            }
        }
        else if (genre == "CORPS")
        {
            string nom;
            long long lignes;

            cin >> nom >> lignes;
            corpsEvites += lignes;
        }
        else if (genre == "APPEL")
        {
            string chemin;
            cin >> chemin;

            appelants.insert(chemin);

            if (chemin.find("Engine/") == 0 ||
                chemin.find("Kernel/") == 0)
            {
                appelMoteur = true;
            }
            else if (chemin.find("Applications/") == 0)
            {
                size_t debut = 13;
                size_t fin = chemin.find('/', debut);

                string application = chemin.substr(debut, fin - debut);

                applications.insert(application);
            }
        }
    }

    cout << "POSSEDE " << membres.size();

    for (const string& nom : membres)
    {
        cout << " " << nom;
    }

    cout << '\n';

    cout << "APPELE_PAR ";

    if (appelants.empty())
    {
        cout << "PERSONNE";
    }
    else if (appelMoteur)
    {
        cout << "MOTEUR";
    }
    else if (applications.size() == 1)
    {
        cout << "UNE_APPLICATION " << *applications.begin();
    }
    else
    {
        cout << "APPLICATIONS " << applications.size();
    }

    cout << '\n';

    cout << "APPELANTS " << appelants.size() << '\n';

    cout << "PROMET " << methodesPubliques.size();

    for (const string& nom : methodesPubliques)
    {
        cout << " " << nom;
    }

    cout << '\n';

    cout << "CORPS_EVITES " << corpsEvites << '\n';

    cout << "VERDICT "
         << (membres.size() <= 3 ? "SIMPLE" : "RICHE")
         << '\n';

    return 0;
}