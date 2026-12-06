#include <iostream>
#include <string>

using namespace std;

int main()
{
    string mot;
    int largeur, hauteur;

    if (!(cin >> mot >> largeur >> hauteur))
    {
        return 0;
    }

    int cx, cy, zoom;

    if (!(cin >> mot >> cx >> cy >> mot >> zoom))
    {
        return 0;
    }

    int n;

    if (!(cin >> n) || n < 0)
    {
        return 0;
    }

    int repares = 0;
    int casses = 0;
    int intacts = 0;

    for (int i = 0; i < n; i++)
    {
        string nom, genre;
        int x, y;

        if (!(cin >> nom >> genre >> x >> y))
        {
            return 0;
        }

        int vouluX;
        int vouluY;

        int avantX;
        int avantY;

        int apresX;
        int apresY;

        int projX = (x - cx) * zoom + largeur / 2;
        int projY = (y - cy) * zoom + hauteur / 2;

        vouluX = (genre == "ECRAN") ? x : projX;
        vouluY = (genre == "ECRAN") ? y : projY;

        if (genre == "MONDE" || genre == "ECRAN")
        {
            avantX = x;
            avantY = y;
        }
        else
        {
            avantX = projX;
            avantY = projY;
        }

        apresX = (avantX - cx) * zoom + largeur / 2;
        apresY = (avantY - cy) * zoom + hauteur / 2;

        bool justeAvant = (avantX == vouluX && avantY == vouluY);
        bool justeApres = (apresX == vouluX && apresY == vouluY);

        string statut;

        if (justeAvant && justeApres)
        {
            statut = "INTACT";
            intacts++;
        }
        else if (!justeAvant && justeApres)
        {
            statut = "REPARE";
            repares++;
        }
        else
        {
            statut = "CASSE";
            casses++;
        }

        cout << nom
             << " AVANT " << avantX << " " << avantY
             << " APRES " << apresX << " " << apresY
             << " " << statut << '\n';
    }

    cout << "REPARES " << repares << '\n';
    cout << "CASSES " << casses << '\n';
    cout << "INTACTS " << intacts << '\n';

    return 0;
}
