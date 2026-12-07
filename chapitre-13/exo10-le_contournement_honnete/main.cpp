#include <iostream>
#include <string>

int main()
{
    int n = 0;
    std::cin >> n;

    int descendre = 0, contourner = 0, chercher = 0, honnetes = 0;
    for (int i = 0; i < n; ++i)
    {
        std::string nom, mot, droit, temoin, genre, commentaire, reversible, retrait;
        int correction = 0, livraison = 0, fichiers = 0;
        std::cin >> nom >> mot >> droit >> mot >> temoin >> mot >> genre >> mot >> correction
                 >> mot >> livraison >> mot >> fichiers >> mot >> commentaire >> mot >> reversible
                 >> mot >> retrait;

        // La première règle qui s'applique décide : sans le droit, on contourne même sans témoin.
        std::string decision;
        if (droit != "OUI")
            decision = "CONTOURNER";
        else if (temoin != "OUI")
            decision = "CHERCHER";
        else if (correction > livraison)
            decision = "CONTOURNER_ET_TICKET";
        else
            decision = "DESCENDRE";

        std::cout << nom << ' ' << decision;

        if (decision == "CHERCHER")
            ++chercher;
        else if (decision == "DESCENDRE")
            ++descendre;
        else
        {
            ++contourner;
            // Le commentaire d'abord : un contournement muet reste silencieux quoi qu'il lui manque d'autre.
            std::string qualite;
            if (commentaire != "OUI")
                qualite = "SILENCIEUX";
            else if (fichiers > 1 || reversible != "OUI")
                qualite = "DEUXIEME_COUCHE";
            else if (retrait != "OUI")
                qualite = "SANS_RETRAIT";
            else
            {
                qualite = "HONNETE";
                ++honnetes;
            }
            std::cout << ' ' << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER")
            std::cout << " ANNONCER";
        std::cout << '\n';
    }

    std::cout << "DESCENDRE " << descendre << '\n';
    std::cout << "CONTOURNER " << contourner << '\n';
    std::cout << "CHERCHER " << chercher << '\n';
    std::cout << "HONNETES " << honnetes << '\n';
    return 0;
}
