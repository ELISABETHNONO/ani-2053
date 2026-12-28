#include "NKGraph/NkGraphDocument.h"
#include <stdio.h>
#include <string.h>

using namespace nkentseu;
using namespace nkentseu::graph;

static int32 TrouverSocket(const NkNode *node, const char *nom,
                           NkSocketDir dir) {
    if (!node)
        return -1;

    for (uint32 i = 0; i < (uint32)node->sockets.Size(); ++i) {
        if (node->sockets[i].dir == dir &&
            strcmp(node->sockets[i].name.CStr(), nom) == 0)
            return (int32)i;
    }

    return -1;
}

static float LireValeur(const NkGraphValue *v) {
    if (!v || !v->IsSet() || v->numbers.Size() == 0)
        return 0.0f;

    return v->numbers[0];
}

static float LireEntree(const NkNodeGraph &g,
                        const NkNode *node,
                        const NkEvalStep &step,
                        const char *nom,
                        const NkGraphValue *valeurs) {
    const int32 socket = TrouverSocket(node, nom, NkSocketDir::Input);

    if (socket < 0)
        return 0.0f;

    for (uint32 i = 0; i < (uint32)step.inputs.Size(); ++i) {
        const NkEvalInput &input = step.inputs[i];

        if (input.dstSocket != socket)
            continue;

        if (input.srcStep != NK_EVAL_NO_SOURCE)
            return LireValeur(&valeurs[input.srcStep]);

        break;
    }

    return LireValeur(g.SocketDefault(node->id, nom, NkSocketDir::Input));
}

int main() {
    NkGraphDocument document;

    const uint32 indexGraphe = document.AddGraph("principal");
    document.SetRoot(indexGraphe);

    NkNodeGraph &g = document.GraphAt(indexGraphe);

    // 1. Enregistrement des types
    const NkTypeId tReel = g.RegisterType("reel");
    const NkTypeId tTexte = g.RegisterType("texte");

    // 2. Création des trois noeuds
    const NkNodeId evenement = g.AddNode("evenement", "Evenement");
    const NkNodeId addition = g.AddNode("addition", "Addition");
    const NkNodeId afficher = g.AddNode("afficher", "Afficher");

    // 3. Création des sockets
    g.AddSocket(evenement, "apres", tReel,
                NkSocketDir::Output, NkSocketFamily::Exec);

    g.AddSocket(addition, "A", tReel, NkSocketDir::Input);
    g.AddSocket(addition, "B", tReel, NkSocketDir::Input);
    g.AddSocket(addition, "resultat", tReel, NkSocketDir::Output);

    g.AddSocket(afficher, "avant", tReel,
                NkSocketDir::Input, NkSocketFamily::Exec);

    g.AddSocket(afficher, "texte", tTexte, NkSocketDir::Input);

    // 4. Valeurs par défaut de l'addition
    g.SetSocketDefault(addition, "A", NkSocketDir::Input,
                       NkValueReal(tReel, 2.0f));

    g.SetSocketDefault(addition, "B", NkSocketDir::Input,
                       NkValueReal(tReel, 3.0f));

    // 5. Premier essai : sans conversion
    const NkLinkError premierLien =
        g.Connect(evenement, "apres", afficher, "avant");

    const NkLinkError premierLienDonnees =
        g.Connect(addition, "resultat", afficher, "texte");

    printf("Premier essai :\n");
    printf("Lien execution : %s\n", NkLinkErrorName(premierLien));
    printf("Lien donnees   : %s\n",
           NkLinkErrorName(premierLienDonnees));

    // 6. Autorisation de la conversion reel vers texte
    g.AllowConversion(tReel, tTexte);

    // Si le lien de donnees avait ete refuse, on le retente.
    NkLinkError lienDonnees = premierLienDonnees;

    if (premierLienDonnees != NkLinkError::Ok) {
        lienDonnees =
            g.Connect(addition, "resultat", afficher, "texte");
    }

    printf("\nApres autorisation :\n");
    printf("Lien execution : %s\n", NkLinkErrorName(premierLien));
    printf("Lien donnees   : %s\n", NkLinkErrorName(lienDonnees));

    if (premierLien != NkLinkError::Ok ||
        lienDonnees != NkLinkError::Ok) {
        printf("ARRET : un lien n'a pas pu etre cree.\n");
        return 1;
    }

    // 7. Construction du plan
    NkEvalPlan plan;
    const NkPlanError erreur = document.BuildPlan(plan);

    printf("BuildPlan : %s\n", NkPlanErrorName(erreur));

    if (erreur != NkPlanError::Ok) {
        printf("Detail : %s\n", plan.errorDetail.CStr());
        return 2;
    }

    // 8. Evaluation
    NkGraphValue valeurs[64];

    if (plan.Size() > 64) {
        printf("ARRET : plan trop grand.\n");
        return 3;
    }

    float resultatGraphe = 0.0f;

    for (uint32 i = 0; i < plan.Size(); ++i) {
        const NkEvalStep &step = plan.steps[i];
        NkNodeGraph &graphe = document.GraphAt(step.graph);
        const NkNode *node = graphe.Find(step.node);

        if (!node)
            continue;

        if (node->id == addition) {
            const float a = LireEntree(graphe, node, step, "A", valeurs);
            const float b = LireEntree(graphe, node, step, "B", valeurs);

            valeurs[i] = NkValueReal(tReel, a + b);
        }

        if (node->id == afficher) {
            resultatGraphe =
                LireEntree(graphe, node, step, "texte", valeurs);
        }
    }

    // 9. Calcul independant du noeud addition
    const float resultatSeul = 2.0f + 3.0f;

    printf("\nRESULTATS :\n");
    printf("par le graphe : %.2f\n", resultatGraphe);
    printf("le noeud seul : %.2f\n", resultatSeul);
    printf("apres correction : %.2f\n", resultatGraphe);

    return 0;
}