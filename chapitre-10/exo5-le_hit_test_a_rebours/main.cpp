#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

struct Image {
    string nom;
    double x, y;
    double largeur, hauteur;
    double echelle;
};

bool touche(const Image& image, double px, double py) {
    double demiLargeur = image.largeur * image.echelle / 2.0;
    double demiHauteur = image.hauteur * image.echelle / 2.0;

    return abs(px - image.x) <= demiLargeur &&
           abs(py - image.y) <= demiHauteur;
}

string rechercheRebours(const vector<Image>& images, double px, double py) {
    for (int i = static_cast<int>(images.size()) - 1; i >= 0; i--) {
        if (touche(images[i], px, py)) {
            return images[i].nom;
        }
    }

    return "AUCUN";
}

string rechercheEndroit(const vector<Image>& images, double px, double py) {
    for (const Image& image : images) {
        if (touche(image, px, py)) {
            return image.nom;
        }
    }

    return "AUCUN";
}

int main() {
    int N;
    cin >> N;

    vector<Image> images;

    for (int i = 0; i < N; i++) {
        Image image;
        cin >> image.nom
            >> image.x
            >> image.y
            >> image.largeur
            >> image.hauteur
            >> image.echelle;

        images.push_back(image);
    }

    int Q;
    cin >> Q;

    int erreurs = 0;

    for (int k = 1; k <= Q; k++) {
        double px, py;
        cin >> px >> py;

        string A = rechercheRebours(images, px, py);
        string B = rechercheEndroit(images, px, py);

        cout << "CLIC " << k << " " << A << " " << B << '\n';

        if (A != B) {
            erreurs++;
        }
    }

    cout << "ERREURS " << erreurs << '\n';

    return 0;
}