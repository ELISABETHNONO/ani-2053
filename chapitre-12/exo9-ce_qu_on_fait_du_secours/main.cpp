#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

int main()
{
    string nom;
    string etiquette;
    string document;
    string secours;
    string verrou;

    int proposes = 0;
    int effaces = 0;
    int lectureSeule = 0;

    while (cin >> nom >> etiquette >> document
               >> etiquette >> secours
               >> etiquette >> verrou)
    {
        // Le verrou est prioritaire sur toutes les autres règles.
        if (verrou == "PRIS")
        {
            cout << nom << " LECTURE_SEULE\n";
            ++lectureSeule;
        }
        // Aucun secours disponible.
        else if (secours == "-")
        {
            if (document == "-")
            {
                cout << nom << " PLANCHE_VIDE\n";
            }
            else
            {
                cout << nom << " OUVRIR_DOCUMENT\n";
            }
        }
        // Le secours existe, mais pas le document.
        else if (document == "-")
        {
            cout << nom << " PROPOSER SANS_NOM\n";
            ++proposes;
        }
        else
        {
            long long dateDocument = stoll(document);
            long long dateSecours = stoll(secours);

            // Le secours est aussi ancien ou plus ancien.
            if (dateSecours <= dateDocument)
            {
                cout << nom << " EFFACER_SECOURS\n";
                ++effaces;
            }
            // Le secours est plus récent.
            else
            {
                long long avance = dateSecours - dateDocument;
                long long minutes = avance / 60;
                long long secondes = avance % 60;

                cout << nom << " PROPOSER "
                     << minutes << ":"
                     << setw(2) << setfill('0') << secondes
                     << setfill(' ') << '\n';

                ++proposes;
            }
        }
    }

    cout << "PROPOSES " << proposes << '\n';
    cout << "EFFACES " << effaces << '\n';
    cout << "LECTURE_SEULE " << lectureSeule << '\n';

    return 0;
}