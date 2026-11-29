#include "NkRefAutosave.h"

#include <iostream>
#include <cstring>

int main()
{
    using nkref::NkRefAutosave;

    int testsReussis = 0;

    auto verifier = [&](int numero, const char* description, bool condition)
    {
        std::cout << numero << ". " << description;

        if (condition)
        {
            std::cout << " OK\n";
            testsReussis++;
        }
        else
        {
            std::cout << " ECHEC\n";
        }
    };

    // TEST 1 : aucune modification, aucune sauvegarde.
    {
        NkRefAutosave autosave("document.nkref", 10.0f);

        bool resultat = autosave.Tick(3600.0f);

        verifier(1, "Aucune sauvegarde sans modification", !resultat);
    }

    // TEST 2 : une modification n'est pas sauvegardee avant l'intervalle.
    {
        NkRefAutosave autosave("document.nkref", 10.0f);

        autosave.Touch();

        bool resultat = autosave.Tick(9.0f);

        verifier(2, "Pas de sauvegarde avant l'intervalle", !resultat);
    }

    // TEST 3 : la sauvegarde est possible exactement a l'intervalle.
    {
        NkRefAutosave autosave("document.nkref", 10.0f);

        autosave.Touch();

        bool resultat = autosave.Tick(10.0f);

        verifier(3, "Sauvegarde exactement a l'intervalle", resultat);
    }

    // TEST 4 : apres une sauvegarde, aucune nouvelle sauvegarde sans modification.
    {
        NkRefAutosave autosave("document.nkref", 10.0f);

        autosave.Touch();
        autosave.Tick(10.0f);
        autosave.Saved();

        bool resultat = autosave.Tick(3600.0f);

        verifier(4, "Aucune nouvelle sauvegarde sans modification", !resultat);
    }

    // TEST 5 : apres une longue attente, une modification est sauvegardee immediatement.
    {
        NkRefAutosave autosave("document.nkref", 10.0f);

        autosave.Tick(100.0f);
        autosave.Touch();

        bool resultat = autosave.Tick(0.0f);

        verifier(5, "Sauvegarde immediate apres une longue attente", resultat);
    }

    // TEST 6 : Saved() annule une sauvegarde en attente.
    {
        NkRefAutosave autosave("document.nkref", 10.0f);

        autosave.Touch();
        autosave.Tick(10.0f);
        autosave.Saved();

        bool resultat = autosave.Tick(0.0f);

        verifier(6, "Saved annule une sauvegarde en attente", !resultat);
    }

    // TEST 7 : le chemin de secours est different du document original.
    {
        nkentseu::NkString original("projet/planche.nkref");

        nkentseu::NkString secours =
            NkRefAutosave::BackupPath(original);

        bool resultat =
            std::strcmp(original.CStr(), secours.CStr()) != 0;

        verifier(7, "Le secours est different du document", resultat);
    }

    // TEST 8 : le chemin de secours commence par le chemin original.
    {
        nkentseu::NkString original("projet/planche.nkref");

        nkentseu::NkString secours =
            NkRefAutosave::BackupPath(original);

        bool resultat =
            std::strncmp(
                secours.CStr(),
                original.CStr(),
                std::strlen(original.CStr())
            ) == 0;

        verifier(8, "Le secours commence par le chemin original", resultat);
    }

    // TEST 9 : une planche sans nom possede quand meme un chemin de secours.
    {
        nkentseu::NkString original("");

        nkentseu::NkString secours =
            NkRefAutosave::BackupPath(original);

        bool resultat =
            std::strcmp(
                secours.CStr(),
                "planche-sans-nom.nkref.auto"
            ) == 0;

        verifier(9, "Une planche sans nom possede un secours", resultat);
    }

    // TEST 10 : un temps negatif ne doit pas faire reculer le compteur.
    {
        NkRefAutosave autosave("document.nkref", 10.0f);

        autosave.Touch();

        bool apresTempsNegatif = autosave.Tick(-5.0f);
        bool apresDixSecondes = autosave.Tick(10.0f);

        verifier(
            10,
            "Un temps negatif ne fait pas reculer le compteur",
            !apresTempsNegatif && apresDixSecondes
        );
    }

    if (testsReussis == 10)
    {
        std::cout << "TOUS LES TESTS PASSENT\n";
    }

    return testsReussis == 10 ? 0 : 1;
}