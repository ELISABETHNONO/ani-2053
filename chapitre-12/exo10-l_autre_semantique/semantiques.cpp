#include <iostream>
#include <string>

#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"

using namespace std;
using namespace nkref;

// Execute le test qui distingue les deux comportements.
void testDistinction()
{
    NkRefAutosave depuisSauvegarde("planche.nkref", 60.0f);
    NkRefAutosaveModif depuisModification("planche.nkref", 60.0f);

    for (int i = 0; i < 600; ++i)
    {
        depuisSauvegarde.Tick(1.0f);
        depuisModification.Tick(1.0f);
    }

    depuisSauvegarde.Touch();
    depuisModification.Touch();

    bool resultatSauvegarde = depuisSauvegarde.Tick(1.0f);
    bool resultatModification = depuisModification.Tick(1.0f);

    cout << "distinguishes : save "
         << (resultatSauvegarde ? "OK" : "FAILED")
         << ", change "
         << (resultatModification ? "OK" : "FAILED")
         << '\n';
}

// Mesure le scénario du dejeuner pour un composant.
template <typename Autosave>
void scenario(const string& nom)
{
    Autosave autosave("planche.nkref", 60.0f);

    int numeroSecours = 0;

    for (int appel = 1; appel <= 3600; ++appel)
    {
        if (appel == 150)
        {
            autosave.Touch();
        }

        if (autosave.Tick(1.0f))
        {
            numeroSecours = appel;
            autosave.Saved();
        }
    }

    int fenetre = numeroSecours - 150;
    bool avantDepart = numeroSecours <= 170;

    cout << nom
         << " : touch 150, backup " << numeroSecours
         << ", window " << fenetre
         << ", before leaving : "
         << (avantDepart ? "yes" : "no")
         << '\n';
}

int main()
{
    testDistinction();

    scenario<NkRefAutosave>("since the save");
    scenario<NkRefAutosaveModif>("since the change");

    return 0;
}