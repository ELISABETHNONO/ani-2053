#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

struct Piege
{
    set<string> applications;
    int commentaires = 0;
    bool correctionExiste = false;
    string endroit;
    int appelants = 0;
};

int main()
{
    int n;
    cin >> n;

    map<string, Piege> pieges;
    vector<string> ordre;

    for (int i = 0; i < n; i++)
    {
        string application, lieu, etiquette;
        cin >> application >> lieu >> etiquette;

        if (pieges[etiquette].commentaires == 0)
        {
            ordre.push_back(etiquette);
        }

        pieges[etiquette].applications.insert(application);
        pieges[etiquette].commentaires++;
    }

    int m;
    cin >> m;

    for (int i = 0; i < m; i++)
    {
        string etiquette, endroit;
        int appelants;

        cin >> etiquette >> endroit >> appelants;

        if (pieges.find(etiquette) == pieges.end())
        {
            continue;
        }

        Piege& piege = pieges[etiquette];

        if (piege.applications.size() < 2)
        {
            continue;
        }

        if (!piege.correctionExiste ||
            appelants < piege.appelants)
        {
            piege.correctionExiste = true;
            piege.endroit = endroit;
            piege.appelants = appelants;
        }
    }

    int bibliotheque = 0;
    int locaux = 0;
    int commentairesEvites = 0;
    int casseTotal = 0;

    for (const string& etiquette : ordre)
    {
        Piege& piege = pieges[etiquette];

        if (piege.applications.size() >= 2)
        {
            bibliotheque++;

            commentairesEvites += piege.commentaires;

            cout << etiquette << " BIBLIOTHEQUE "
                 << piege.applications.size();

            if (piege.correctionExiste)
            {
                cout << " CORRIGER " << piege.endroit
                     << " CASSE " << piege.appelants;

                casseTotal += piege.appelants;
            }
            else
            {
                cout << " CORRIGER AUCUN";
            }

            cout << '\n';
        }
        else
        {
            locaux++;

            cout << etiquette << " LOCAL "
                 << piege.applications.size() << '\n';
        }
    }

    cout << "BIBLIOTHEQUE " << bibliotheque << '\n';
    cout << "LOCAUX " << locaux << '\n';
    cout << "COMMENTAIRES_EVITES " << commentairesEvites << '\n';
    cout << "CASSE_TOTAL " << casseTotal << '\n';

    return 0;
}