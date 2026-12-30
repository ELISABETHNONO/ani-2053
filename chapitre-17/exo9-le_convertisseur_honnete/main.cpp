#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <map>
#include <array>

using namespace std;

using Sommet = array<string, 3>;

struct Triangle {
    array<Sommet, 3> sommets;
};

struct Objet {
    string nom;
    vector<Triangle> triangles;
    int faces = 0;
    bool ouvertParO = false;
};

struct Perte {
    string mot;
    int nombre;
};

int extraireIndice(const string& element) {
    size_t position = element.find('/');
    string indice = element.substr(0, position);
    return stoi(indice);
}

int main() {
    string fichier;

    if (!getline(cin, fichier)) {
        return 0;
    }

    size_t point = fichier.find_last_of('.');
    string nomDefaut = fichier;

    if (point != string::npos) {
        nomDefaut = fichier.substr(0, point);
    }

    vector<Sommet> sommets;
    vector<Objet> objets;
    vector<Perte> pertes;
    map<string, int> indexPertes;

    Objet courant;
    courant.nom = nomDefaut;

    int objetsVides = 0;
    int nombreTriangles = 0;
    int facesTriangulees = 0;
    int numeroLigne = 0;

    string ligne;

    while (getline(cin, ligne)) {
        numeroLigne++;

        istringstream flux(ligne);
        string mot;

        if (!(flux >> mot) || mot == "#") {
            continue;
        }

        if (mot == "v") {
            Sommet sommet;

            if (flux >> sommet[0] >> sommet[1] >> sommet[2]) {
                sommets.push_back(sommet);
            }
        }
        else if (mot == "o") {
            if (courant.ouvertParO) {
                if (courant.faces == 0) {
                    objetsVides++;
                }
            }

            if (courant.faces > 0) {
                objets.push_back(courant);
            }

            string nom;
            flux >> nom;

            courant = Objet();
            courant.nom = nom;
            courant.ouvertParO = true;
        }
        else if (mot == "f") {
            vector<int> indices;
            string element;

            while (flux >> element) {
                indices.push_back(extraireIndice(element));
            }

            if (indices.size() < 3) {
                cout << "REFUS ligne " << numeroLigne
                     << " objet " << courant.nom
                     << " FACE_TROP_COURTE\n";
                return 0;
            }

            for (int indice : indices) {
                if (indice < 1 ||
                    indice > static_cast<int>(sommets.size())) {
                    cout << "REFUS ligne " << numeroLigne
                         << " objet " << courant.nom
                         << " SOMMET_ABSENT " << indice << '\n';
                    return 0;
                }
            }

            courant.faces++;

            if (indices.size() > 3) {
                facesTriangulees++;
            }

            for (size_t i = 1; i + 1 < indices.size(); i++) {
                Triangle triangle;

                triangle.sommets[0] = sommets[indices[0] - 1];
                triangle.sommets[1] = sommets[indices[i] - 1];
                triangle.sommets[2] = sommets[indices[i + 1] - 1];

                courant.triangles.push_back(triangle);
                nombreTriangles++;
            }
        }
        else {
            auto it = indexPertes.find(mot);

            if (it == indexPertes.end()) {
                indexPertes[mot] = static_cast<int>(pertes.size());
                pertes.push_back({mot, 1});
            }
            else {
                pertes[it->second].nombre++;
            }
        }
    }

    if (courant.ouvertParO && courant.faces == 0) {
        objetsVides++;
    }

    if (courant.faces > 0) {
        objets.push_back(courant);
    }

    for (const Objet& objet : objets) {
        cout << "solid " << objet.nom << '\n';

        for (const Triangle& triangle : objet.triangles) {
            cout << "facet ";

            for (int i = 0; i < 3; i++) {
                if (i > 0) {
                    cout << " | ";
                }

                cout << triangle.sommets[i][0] << " "
                     << triangle.sommets[i][1] << " "
                     << triangle.sommets[i][2];
            }

            cout << '\n';
        }

        cout << "endsolid " << objet.nom << '\n';
    }

    cout << "TRIANGLES " << nombreTriangles << '\n';
    cout << "TRIANGULEES " << facesTriangulees << '\n';

    if (pertes.empty() && objetsVides == 0) {
        cout << "PERD RIEN\n";
    }
    else {
        for (const Perte& perte : pertes) {
            cout << "PERD " << perte.mot
                 << " " << perte.nombre << '\n';
        }

        if (objetsVides > 0) {
            cout << "PERD objet_vide " << objetsVides << '\n';
        }
    }

    return 0;
}