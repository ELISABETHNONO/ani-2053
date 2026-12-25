#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Fichier {
    string chemin;
    int lignes;
};

string enMinuscules(string texte) {
    transform(texte.begin(), texte.end(), texte.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });
    return texte;
}

bool existe(const vector<Fichier>& fichiers, const string& chemin) {
    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin == chemin)
            return true;
    }
    return false;
}

int nombreLignes(const vector<Fichier>& fichiers, const string& chemin) {
    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin == chemin)
            return fichier.lignes;
    }
    return -1;
}

bool estSource(const string& chemin) {
    size_t position = 0;

    while (position < chemin.size()) {
        size_t fin = chemin.find('/', position);

        if (fin == string::npos)
            fin = chemin.size();

        if (chemin.substr(position, fin - position) == "src")
            return true;

        position = fin + 1;
    }

    return chemin.size() >= 4 &&
        (chemin.substr(chemin.size() - 4) == ".cpp" ||
         chemin.substr(chemin.size() - 4) == ".hpp" ||
         chemin.substr(chemin.size() - 4) == ".inl" ||
         chemin.substr(chemin.size() - 2) == ".h");
}

int main() {
    int n;
    cin >> n;

    vector<Fichier> fichiers;

    for (int i = 0; i < n; i++) {
        Fichier fichier;
        cin >> fichier.chemin >> fichier.lignes;
        fichiers.push_back(fichier);
    }

    int m;
    cin >> m;

    vector<string> besoins;

    for (int i = 0; i < m; i++) {
        string chemin;
        cin >> chemin;
        besoins.push_back(chemin);
    }

    string programme = "";
    string etatProgramme = "MANQUE";

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin.find('/') == string::npos &&
            fichier.chemin.size() >= 4 &&
            fichier.chemin.substr(fichier.chemin.size() - 4) == ".exe") {

            programme = fichier.chemin;
            string nom = enMinuscules(programme);

            if (nom == "a.exe" || nom.find("debug") != string::npos)
                etatProgramme = "DOUTEUX";
            else
                etatProgramme = "OK";

            break;
        }
    }

    cout << "PROGRAMME";

    if (etatProgramme == "MANQUE")
        cout << " MANQUE\n";
    else
        cout << " " << etatProgramme << " " << programme << "\n";

    vector<string> besoinsManquants;

    for (const string& besoin : besoins) {
        if (!existe(fichiers, besoin))
            besoinsManquants.push_back(besoin);
    }

    if (besoinsManquants.empty()) {
        cout << "BESOINS OK\n";
    } else {
        cout << "BESOINS MANQUE";
        for (const string& chemin : besoinsManquants)
            cout << " " << chemin;
        cout << "\n";
    }

    bool exempleOK = false;

    for (const Fichier& fichier : fichiers) {
        if (fichier.chemin.rfind("exemples/", 0) == 0 &&
            fichier.chemin.size() > 9) {
            exempleOK = true;
            break;
        }
    }

    cout << "EXEMPLE " << (exempleOK ? "OK" : "MANQUE") << "\n";

    int lignesLisezMoi = nombreLignes(fichiers, "LISEZMOI.txt");

    string modeEmploi;

    if (lignesLisezMoi <= 0)
        modeEmploi = "MANQUE";
    else if (lignesLisezMoi > 11)
        modeEmploi = "TROP_LONG";
    else
        modeEmploi = "OK";

    cout << "MODE_D_EMPLOI " << modeEmploi << "\n";

    int lignesManques = nombreLignes(fichiers, "MANQUES.txt");
    cout << "MANQUES "
         << (lignesManques > 0 ? "OK" : "MANQUE") << "\n";

    int lignesContact = nombreLignes(fichiers, "CONTACT.txt");
    cout << "CONTACT "
         << (lignesContact > 0 ? "OK" : "MANQUE") << "\n";

    vector<string> sources;

    for (const Fichier& fichier : fichiers) {
        if (estSource(fichier.chemin))
            sources.push_back(fichier.chemin);
    }

    cout << "SOURCES " << sources.size() << "\n";

    cout << "A_RETIRER";

    if (sources.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& source : sources)
            cout << " " << source;
    }

    cout << "\n";

    bool livrable =
        etatProgramme == "OK" &&
        besoinsManquants.empty() &&
        exempleOK &&
        modeEmploi == "OK" &&
        lignesManques > 0 &&
        lignesContact > 0 &&
        sources.empty();

    cout << "VERDICT " << (livrable ? "LIVRABLE" : "A_REPRENDRE") << "\n";

    return 0;
}