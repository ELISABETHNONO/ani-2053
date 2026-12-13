#include <iostream>
#include <string>
#include <set>

using namespace std;

int arrondir(long long a, long long b)
{
    return (2 * a + b) / (2 * b);
}

int main()
{
    int n;
    cin >> n;

    long long regles = 0;
    long long glue = 0;
    int fichiers = 0;

    set<string> dossiers;

    for (int i = 0; i < n; i++)
    {
        string chemin, genre;
        long long lignes;

        cin >> chemin >> lignes >> genre;

        if (genre == "PROJET")
        {
            continue;
        }

        fichiers++;

        if (genre == "REGLES")
        {
            regles += lignes;
        }
        else if (genre == "GLUE")
        {
            glue += lignes;
        }

        size_t position = chemin.find_last_of('/');

        string dossier;

        if (position == string::npos)
        {
            dossier = ".";
        }
        else
        {
            dossier = chemin.substr(0, position);
        }

        dossiers.insert(dossier);
    }

    long long total = regles + glue;

    string rapport;

    if (regles == 0 && glue == 0)
    {
        rapport = "AUCUN";
    }
    else if (regles == 0)
    {
        rapport = "SANS_REGLES";
    }
    else if (glue == 0)
    {
        rapport = "SANS_GLUE";
    }
    else if (glue >= regles)
    {
        rapport = "1:" + to_string(arrondir(glue, regles));
    }
    else
    {
        rapport = to_string(arrondir(regles, glue)) + ":1";
    }

    string lecture;

    if (fichiers == 0)
    {
        lecture = "AUCUNE";
    }
    else if (dossiers.size() >= 2)
    {
        lecture = "PAR_DOSSIERS";
    }
    else
    {
        lecture = "BOUT_EN_BOUT";
    }

    cout << "FICHIERS " << fichiers << '\n';
    cout << "LIGNES " << total << '\n';
    cout << "REGLES " << regles << '\n';
    cout << "GLUE " << glue << '\n';
    cout << "RAPPORT " << rapport << '\n';
    cout << "DOSSIERS " << dossiers.size() << '\n';
    cout << "LECTURE " << lecture << '\n';

    return 0;
}