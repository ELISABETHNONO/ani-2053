#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct MembreInfo {
    std::string nom;
    bool a_ecriture = false;
    std::string premier_lieu_ecriture;
    bool a_lu_direct = false;
};

int main() {
    std::string ligne;
    long long ignores = 0;

    std::vector<std::string> ordre_declares;
    std::unordered_set<std::string> declares_vus;
    std::unordered_map<std::string, MembreInfo> membres;

    std::unordered_map<std::string, std::vector<std::string>> getter_vers_membres;
    std::unordered_set<std::string> getters_appeles;

    while (std::getline(std::cin, ligne)) {
        if (ligne.empty()) {
            continue;
        }

        std::istringstream iss(ligne);
        std::string lieu;
        std::string genre;
        if (!(iss >> lieu >> genre)) {
            continue;
        }

        if (genre == "COMMENTE") {
            ++ignores;
            continue;
        }

        if (genre == "DECL") {
            std::string m;
            if (iss >> m) {
                if (declares_vus.insert(m).second) {
                    ordre_declares.push_back(m);
                }
                (void)membres[m];
            }
        } else if (genre == "ECRIT") {
            std::string m;
            if (iss >> m) {
                MembreInfo& info = membres[m];
                info.nom = m;
                if (!info.a_ecriture) {
                    info.a_ecriture = true;
                    info.premier_lieu_ecriture = lieu;
                }
            }
        } else if (genre == "LU") {
            std::string m;
            if (iss >> m) {
                MembreInfo& info = membres[m];
                info.nom = m;
                info.a_lu_direct = true;
            }
        } else if (genre == "GETTER") {
            std::string g, m;
            if (iss >> g >> m) {
                getter_vers_membres[g].push_back(m);
            }
        } else if (genre == "APPEL") {
            std::string g;
            if (iss >> g) {
                getters_appeles.insert(g);
            }
        }
    }

    long long morts = 0;

    for (const std::string& m : ordre_declares) {
        const MembreInfo& info = membres[m];

        if (!info.a_ecriture) {
            std::cout << m << " JAMAIS_ECRIT\n";
            continue;
        }

        bool est_lu = info.a_lu_direct;
        if (!est_lu) {
            for (const auto& pair : getter_vers_membres) {
                const std::string& g = pair.first;
                if (getters_appeles.count(g) > 0) {
                    for (const std::string& membre_lie : pair.second) {
                        if (membre_lie == m) {
                            est_lu = true;
                            break;
                        }
                    }
                }
                if (est_lu) {
                    break;
                }
            }
        }

        if (est_lu) {
            std::cout << m << " VIVANT\n";
        } else {
            ++morts;
            std::cout << m << " MORT " << info.premier_lieu_ecriture << '\n';
        }
    }

    std::cout << "MORTS " << morts << '\n';
    std::cout << "IGNORES " << ignores << '\n';

    return 0;
}