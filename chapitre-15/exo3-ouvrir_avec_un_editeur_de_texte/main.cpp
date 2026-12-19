#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

int main() {
    string ligne;

    int sommets = 0;
    int uv = 0;
    int normales = 0;
    int faces = 0;
    int triangles = 0;

    bool uvUtilisees = false;

    vector<string> objets;

    while (getline(cin, ligne)) {
        istringstream flux(ligne);

        string type;
        flux >> type;

        if (type == "v") {
            sommets++;
        }
        else if (type == "vt") {
            uv++;
        }
        else if (type == "vn") {
            normales++;
        }
        else if (type == "f") {
            faces++;

            string coin;
            int nombreCoins = 0;

            while (flux >> coin) {
                nombreCoins++;

                size_t premiereBarre = coin.find('/');

                if (premiereBarre != string::npos) {
                    size_t deuxiemeBarre =
                        coin.find('/', premiereBarre + 1);

                    string numeroUV = coin.substr(
                        premiereBarre + 1,
                        deuxiemeBarre == string::npos
                            ? string::npos
                            : deuxiemeBarre - premiereBarre - 1
                    );

                    if (!numeroUV.empty()) {
                        uvUtilisees = true;
                    }
                }
            }

            if (nombreCoins >= 3) {
                triangles += nombreCoins - 2;
            }
        }
        else if (type == "o") {
            string nom;
            flux >> nom;

            if (!nom.empty()) {
                objets.push_back(nom);
            }
        }
    }

    cout << "SOMMETS " << sommets << '\n';
    cout << "UV " << uv << '\n';
    cout << "NORMALES " << normales << '\n';
    cout << "FACES " << faces << '\n';
    cout << "TRIANGLES " << triangles << '\n';

    cout << "UV_UTILISEES "
         << (uvUtilisees ? "OUI" : "NON") << '\n';

    cout << "OBJETS " << objets.size();

    for (const string& nom : objets) {
        cout << " " << nom;
    }

    cout << '\n';

    return 0;
}