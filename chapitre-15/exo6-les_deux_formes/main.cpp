#include <cstdint>
#include <iostream>
#include <set>
#include <string>

// Ce que l'inverse doit retenir pour défaire l'opération, en octets.
std::uint64_t coutInverse(const std::string& operation, std::uint64_t k, std::uint64_t taille)
{
    if (operation == "DEPLACER")
        return 8 + 4 * k;
    if (operation == "TOURNER")
        return 4 + 4 * k;
    if (operation == "REORDONNER")
        return 8;
    if (operation == "SUPPRIMER")
        return k * (taille + 4);
    if (operation == "RANGER")
        return 12 * k;
    return 4 * k; // AJOUTER
}

int main()
{
    std::uint64_t elements = 0, taille = 0, m = 0;
    std::cin >> elements >> taille >> m;

    std::uint64_t totalInverse = 0, totalInstantane = 0, plusCheres = 0;
    std::set<std::string> genres;

    for (std::uint64_t i = 0; i < m; ++i)
    {
        std::string operation;
        if (!(std::cin >> operation))
            break;
        std::uint64_t k = 0;
        if (operation != "REORDONNER")
            std::cin >> k;

        const std::uint64_t inverse = coutInverse(operation, k, taille);
        // L'instantané copie la planche telle qu'elle est avant l'opération.
        const std::uint64_t instantane = elements * taille;
        // À égalité, on garde la forme qui ne demande aucun code.
        const bool inverseRetenu = inverse < instantane;

        std::cout << operation << " INVERSE " << inverse << " INSTANTANE " << instantane
                  << " RETENU " << (inverseRetenu ? "INVERSE" : "INSTANTANE") << '\n';

        totalInverse += inverse;
        totalInstantane += instantane;
        if (!inverseRetenu)
            ++plusCheres;
        genres.insert(operation);

        if (operation == "SUPPRIMER")
            elements -= k;
        else if (operation == "AJOUTER")
            elements += k;
    }

    std::cout << "TOTAL_INVERSE " << totalInverse << '\n';
    std::cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
    std::cout << "INVERSES_A_ECRIRE " << genres.size() << '\n';
    std::cout << "PLUS_CHERES " << plusCheres << '\n';
    std::cout << "ELEMENTS " << elements << '\n';
    return 0;
}
