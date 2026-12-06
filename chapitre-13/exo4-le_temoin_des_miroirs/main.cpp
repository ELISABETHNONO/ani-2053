#include <iostream>
#include <string>

using namespace std;

int main()
{
     string mot, mode;

    if (!(cin >> mot >> mode))
    {
        return 0;
    }

    int n;

    if (!(cin >> n) || n < 0)
    {
        return 0;
    }

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; i++)
    {
        string nom;
        int x, y, w, h, fx, fy;

        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        // Coordonnees attendues par le temoin
        int attenduU0 = fx ? x + w : x;
        int attenduV0 = fy ? y + h : y;
        int attenduU1 = fx ? x : x + w;
        int attenduV1 = fy ? y : y + h;

        // Coordonnees donnees par le moteur
        int moteurU0 = x;
        int moteurV0 = y;
        int moteurU1 = x + w;
        int moteurV1 = y + h;

        if (mode == "AVEC_CORRECTION")
        {
            moteurU0 = attenduU0;
            moteurV0 = attenduV0;
            moteurU1 = attenduU1;
            moteurV1 = attenduV1;
        }

        string verdict;

        if (fx == 0 && fy == 0)
        {
            verdict = "AVEUGLE";
            aveugles++;
        }
        else if (moteurU0 == attenduU0 &&
                 moteurV0 == attenduV0 &&
                 moteurU1 == attenduU1 &&
                 moteurV1 == attenduV1)
        {
            verdict = "OK";
        }
        else
        {
            verdict = "ECHEC";
            echecs++;
        }

        cout << nom << " "
             << moteurU0 << " "
             << moteurV0 << " "
             << moteurU1 << " "
             << moteurV1 << " "
             << verdict << '\n';
    }

    cout << "ECHECS " << echecs << '\n';
    cout << "AVEUGLES " << aveugles << '\n';

    cout << "DEFAUT_PROUVE "
         << (echecs > 0 ? "OUI" : "NON") << '\n';

    return 0;
}
