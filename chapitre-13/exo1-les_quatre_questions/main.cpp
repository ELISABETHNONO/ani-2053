#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string mot_couts;
    long long c1 = 0, c2 = 0, c3 = 0, c4 = 0;
    if (!(std::cin >> mot_couts >> c1 >> c2 >> c3 >> c4)) {
        return 0;
    }

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long nb_chez_vous = 0;
    long long nb_en_dessous = 0;
    long long total_minutes = 0;
    std::vector<std::string> plus_une_heure;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string kw_arrive, arrive;
        std::string kw_lu, lu;
        std::string kw_ailleurs, ailleurs;
        std::string kw_temoin, temoin;

        if (!(std::cin >> nom
                      >> kw_arrive >> arrive
                      >> kw_lu >> lu
                      >> kw_ailleurs >> ailleurs
                      >> kw_temoin >> temoin)) {
            break;
        }

        const long long couts[4] = {c1, c2, c3, c4};
        int q = 0;
        long long m = 0;
        std::string etage;

        // Question 1 : ARRIVE
        q = 1;
        m += couts[0];
        if (arrive == "NON") {
            etage = "CHEZ_VOUS";
        } else {
            // Question 2 : LU
            q = 2;
            m += couts[1];
            if (lu == "NON") {
                etage = "EN_DESSOUS";
            } else {
                // Question 3 : AILLEURS
                q = 3;
                m += couts[2];
                if (ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                } else {
                    // Question 4 : TEMOIN (MARCHE ou PERSONNE ne tranchent pas)
                    q = 4;
                    m += couts[3];
                    if (temoin == "REPRODUIT") {
                        etage = "EN_DESSOUS";
                    } else {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        if (etage == "CHEZ_VOUS") {
            ++nb_chez_vous;
        } else {
            ++nb_en_dessous;
        }

        total_minutes += m;
        if (m > 60) {
            plus_une_heure.push_back(nom);
        }

        std::cout << nom << ' ' << etage << ' ' << q << ' ' << m << '\n';
    }

    std::cout << "CHEZ_VOUS " << nb_chez_vous << '\n';
    std::cout << "EN_DESSOUS " << nb_en_dessous << '\n';
    std::cout << "MINUTES " << total_minutes << '\n';
    std::cout << "PLUS_D_UNE_HEURE";
    if (plus_une_heure.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& nom_defaut : plus_une_heure) {
            std::cout << ' ' << nom_defaut;
        }
    }
    std::cout << '\n';

    return 0;
}