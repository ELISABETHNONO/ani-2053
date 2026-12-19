#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct PairKey {
    std::string format;
    std::string propriete;

    bool operator==(const PairKey& other) const noexcept {
        return format == other.format && propriete == other.propriete;
    }
};

struct PairHash {
    std::size_t operator()(const PairKey& key) const noexcept {
        const std::size_t h1 = std::hash<std::string>{}(key.format);
        const std::size_t h2 = std::hash<std::string>{}(key.propriete);
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));
    }
};

} // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::unordered_map<PairKey, std::string, PairHash> contrat;
    contrat.reserve(n * 2 + 1);

    for (std::size_t i = 0; i < n; ++i) {
        std::string format;
        std::string propriete;
        std::string etat;
        if (!(std::cin >> format >> propriete >> etat)) {
            return 0;
        }
        contrat[PairKey{format, propriete}] = etat;
    }

    std::size_t m = 0;
    if (!(std::cin >> m)) {
        return 0;
    }

    std::size_t portees = 0;
    std::size_t definitives = 0;
    std::size_t revisables = 0;
    std::size_t muettes = 0;

    std::vector<std::string> a_documenter;
    std::unordered_set<std::string> formats_muets_vus;

    for (std::size_t i = 0; i < m; ++i) {
        std::string format;
        std::string propriete;
        if (!(std::cin >> format >> propriete)) {
            return 0;
        }

        const auto it = contrat.find(PairKey{format, propriete});
        std::string verdict = "MUET";

        if (it != contrat.end()) {
            if (it->second == "LU") {
                verdict = "PORTE";
                ++portees;
            } else if (it->second == "FORMAT_NON") {
                verdict = "PERDU_DEFINITIF";
                ++definitives;
            } else if (it->second == "CHARGEUR_NON") {
                verdict = "PERDU_REVISABLE";
                ++revisables;
            } else {
                ++muettes;
                if (formats_muets_vus.insert(format).second) {
                    a_documenter.push_back(format);
                }
            }
        } else {
            ++muettes;
            if (formats_muets_vus.insert(format).second) {
                a_documenter.push_back(format);
            }
        }

        std::cout << format << ' ' << propriete << ' ' << verdict << '\n';
    }

    std::cout << "PORTEES " << portees << '\n';
    std::cout << "DEFINITIVES " << definitives << '\n';
    std::cout << "REVISABLES " << revisables << '\n';
    std::cout << "MUETTES " << muettes << '\n';
    std::cout << "A_DOCUMENTER";
    if (a_documenter.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& fmt : a_documenter) {
            std::cout << ' ' << fmt;
        }
    }
    std::cout << '\n';

    return 0;
}