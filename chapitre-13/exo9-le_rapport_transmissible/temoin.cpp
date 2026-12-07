#include <iostream>
#include <vector>
#include "NkThreadPool.h"
#include "NkSemaphore.h"

using namespace nkentseu;

void tester(bool hauteEnPremier)
{
    NkThreadPool pool(1);
    NkSemaphore depart(0);
    std::vector<int> ordre;

    pool.Enqueue([&]() {
        depart.Acquire();
    });

    while (!pool.EnqueuePriority([&]() {
        ordre.push_back(1);
    }, hauteEnPremier ? 2 : -2)) {}

    while (!pool.EnqueuePriority([&]() {
        ordre.push_back(2);
    }, hauteEnPremier ? -2 : 2)) {}

    depart.Release();
    pool.Join();

    std::cout << (hauteEnPremier
        ? "haute soumise en premier : "
        : "basse soumise en premier : ");

    if (ordre.size() == 2)
        std::cout << "obtenu " << ordre[0] << " puis " << ordre[1];
    else
        std::cout << "ordre incomplet";

    std::cout << ", attendu haute puis basse "
              << (ordre.size() == 2 && ordre[0] == 2 && ordre[1] == 1
                  ? "OK" : "ECHEC") << '\n';
}

int main()
{
    tester(false);
    tester(true);
    return 0;
}