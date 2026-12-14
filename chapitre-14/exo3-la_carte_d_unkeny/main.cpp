#include <iostream>
#include <map>
#include <string>

int main()
{
    // std::map trie ses clés par codes ASCII : les majuscules passent avant les minuscules.
    std::map<std::string, int> dossiers;
    int racine = 0, fichiers = 0;

    std::string chemin;
    while (std::getline(std::cin, chemin))
    {
        // Une fin de ligne Windows laisse un \r ; une ligne vide n'est pas un fichier.
        if (!chemin.empty() && chemin.back() == '\r')
            chemin.pop_back();
        if (chemin.empty())
            continue;

        ++fichiers;
        const std::size_t slash = chemin.find('/');
        if (slash == std::string::npos)
            ++racine;
        else
            ++dossiers[chemin.substr(0, slash)];
    }

    std::string deborde = "AUCUN";
    if (dossiers.size() >= 2)
    {
        auto plusGros = dossiers.begin();
        for (auto it = dossiers.begin(); it != dossiers.end(); ++it)
            if (it->second > plusGros->second)
                plusGros = it;

        // Un autre dossier à égalité en tête échoue aussi au « trois fois plus ».
        bool troisFoisPlus = true;
        for (const auto& [nom, taille] : dossiers)
            if (nom != plusGros->first && plusGros->second < 3 * taille)
                troisFoisPlus = false;

        if (plusGros->second >= 6 && troisFoisPlus)
            deborde = plusGros->first;
    }

    for (const auto& [nom, taille] : dossiers)
        std::cout << nom << ' ' << taille << '\n';
    std::cout << "RACINE " << racine << '\n';
    std::cout << "DOSSIERS " << dossiers.size() << '\n';
    std::cout << "FICHIERS " << fichiers << '\n';
    std::cout << "DEBORDE " << deborde << '\n';
    return 0;
}
