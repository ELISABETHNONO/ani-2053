#include <iostream>
#include <string>
#include <map>
#include <vector>

using namespace std;

int main()
{
    map<string, int> durees;

    vector<string> actions = {
        "MESURE", "CARTE", "LISTE", "PROPOSITION"
    };

    map<string, int> premieres;

    int premiereCarte = -1;
    int sourceAvantCarte = 0;
    int temps = 0;
    int premiereMinute = -1;

    string action;
    int minute;

    int minutePrecedente = -1;
    string actionPrecedente;

    while (cin >> minute >> action)
    {
        if (premiereMinute == -1)
        {
            premiereMinute = minute;
        }

        if (action == "FIN")
        {
            temps = minute - premiereMinute;

            if (actionPrecedente != "")
            {
                int duree = minute - minutePrecedente;

                durees[actionPrecedente] += duree;

                if (actionPrecedente == "SOURCE" &&
                    (premiereCarte == -1 || minutePrecedente < premiereCarte))
                {
                    sourceAvantCarte += duree;
                }
            }

            break;
        }

        if (actionPrecedente != "")
        {
            int duree = minute - minutePrecedente;

            durees[actionPrecedente] += duree;

            if (actionPrecedente == "SOURCE" &&
                (premiereCarte == -1 || minutePrecedente < premiereCarte))
            {
                sourceAvantCarte += duree;
            }
        }

        if (action == "CARTE" && premiereCarte == -1)
        {
            premiereCarte = minute;
        }

        if (action == "MESURE" || action == "CARTE" ||
            action == "LISTE" || action == "PROPOSITION")
        {
            if (premieres.find(action) == premieres.end())
            {
                premieres[action] = minute;
            }
        }

        minutePrecedente = minute;
        actionPrecedente = action;
    }

    int livrables = 0;

    for (const string& nom : actions)
    {
        if (premieres.find(nom) != premieres.end())
        {
            livrables++;
        }
    }

    string verdict;

    if (livrables < 4)
    {
        verdict = "INCOMPLET";
    }
    else if (!(premieres["MESURE"] < premieres["CARTE"] &&
               premieres["CARTE"] < premieres["LISTE"] &&
               premieres["LISTE"] < premieres["PROPOSITION"]))
    {
        verdict = "DESORDRE";
    }
    else if (sourceAvantCarte > 0)
    {
        verdict = "SOURCE_TROP_TOT";
    }
    else if (temps > 120)
    {
        verdict = "HORS_TEMPS";
    }
    else
    {
        verdict = "METHODE_TENUE";
    }

    cout << "MESURE " << durees["MESURE"] << '\n';
    cout << "CARTE " << durees["CARTE"] << '\n';
    cout << "LISTE " << durees["LISTE"] << '\n';
    cout << "PROPOSITION " << durees["PROPOSITION"] << '\n';
    cout << "SOURCE " << durees["SOURCE"] << '\n';
    cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << '\n';
    cout << "LIVRABLES " << livrables << '\n';
    cout << "TEMPS " << temps << '\n';
    cout << "VERDICT " << verdict << '\n';

    return 0;
}