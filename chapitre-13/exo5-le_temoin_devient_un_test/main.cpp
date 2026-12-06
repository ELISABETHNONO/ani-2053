#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    string mot;
    int largeur, hauteur;

    if (!(cin >> mot >> largeur >> hauteur))
    {
        return 0;
    }

    vector<vector<int>> texture(hauteur, vector<int>(largeur));

    for (int y = 0; y < hauteur; y++)
    {
        for (int x = 0; x < largeur; x++)
        {
            cin >> texture[y][x];
        }
    }

    int k;
    cin >> k;

    int aveugles = 0;
    int echecs = 0;

    for (int t = 0; t < k; t++)
    {
        string nom, flip;
        cin >> nom >> flip;

        vector<vector<int>> obtenue(hauteur, vector<int>(largeur));

        for (int y = 0; y < hauteur; y++)
        {
            for (int x = 0; x < largeur; x++)
            {
                cin >> obtenue[y][x];
            }
        }

        int pixelX = -1;
        int pixelY = -1;
        int valeurAttendue = 0;

        int differences = 0;

        for (int y = 0; y < hauteur; y++)
        {
            for (int x = 0; x < largeur; x++)
            {
                int xTexture = x;
                int yTexture = y;

                if (flip == "X" || flip == "XY")
                {
                    xTexture = largeur - 1 - x;
                }

                if (flip == "Y" || flip == "XY")
                {
                    yTexture = hauteur - 1 - y;
                }

                int attendu = texture[yTexture][xTexture];

                if (pixelX == -1 && attendu != texture[y][x])
                {
                    pixelX = x;
                    pixelY = y;
                    valeurAttendue = attendu;
                }

                if (obtenue[y][x] != attendu)
                {
                    differences++;
                }
            }
        }

        if (pixelX == -1)
        {
            cout << nom << " AVEUGLE\n";
            aveugles++;
        }
        else
        {
            cout << nom << " PIXEL "
                 << pixelX << " "
                 << pixelY << " ATTENDU "
                 << valeurAttendue << " ";

            if (differences == 0)
            {
                cout << "OK\n";
            }
            else
            {
                cout << "ECHEC " << differences << '\n';
                echecs++;
            }
        }
    }

    cout << "AVEUGLES " << aveugles << '\n';
    cout << "ECHECS " << echecs << '\n';

    return 0;
}