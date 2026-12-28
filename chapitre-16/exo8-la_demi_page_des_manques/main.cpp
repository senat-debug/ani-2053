#include <cctype>
#include <iostream>
#include <set>
#include <string>
#include <vector>

static const std::set<std::string> excuses = {
    "désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas",
};

static const std::set<std::string> promesses = {
    "bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement",
};

static const std::set<std::string> jargon = {
    "texture", "sérialiser", "sérialisation", "importer", "instance",
    "compiler", "pointeur", "mémoire", "bibliothèque", "shader",
};

// Longueur du caractère UTF-8 qui commence à l'octet donné.
static size_t LongueurCaractere(unsigned char octet)
{
    if (octet >= 0xF0)
        return 4;
    if (octet >= 0xE0)
        return 3;
    if (octet >= 0xC0)
        return 2;
    return 1;
}

// Les lettres accentuées du français sont dans les blocs Latin-1 et Latin étendu.
// Le reste (’, « », —, espace insécable…) est de la ponctuation et coupe le mot.
static bool EstLettreAccentuee(const std::string& ligne, size_t i, size_t longueur)
{
    if (longueur != 2 || i + 1 >= ligne.size())
        return false;
    const unsigned code = ((static_cast<unsigned char>(ligne[i]) & 0x1F) << 6)
                        | (static_cast<unsigned char>(ligne[i + 1]) & 0x3F);
    return code >= 0xC0 && code <= 0x24F && code != 0xD7 && code != 0xF7;
}

static std::vector<std::string> Mots(const std::string& ligne)
{
    std::vector<std::string> mots;
    std::string mot;
    size_t i = 0;
    while (i < ligne.size())
    {
        const unsigned char octet = static_cast<unsigned char>(ligne[i]);
        const size_t longueur = LongueurCaractere(octet);
        if (octet < 0x80 && std::isalnum(octet))
        {
            mot += static_cast<char>(octet >= 'A' && octet <= 'Z' ? octet - 'A' + 'a' : octet);
        }
        else if (EstLettreAccentuee(ligne, i, longueur))
        {
            mot += ligne.substr(i, longueur);
        }
        else if (!mot.empty())
        {
            mots.push_back(mot);
            mot.clear();
        }
        i += longueur;
    }
    if (!mot.empty())
        mots.push_back(mot);
    return mots;
}

static bool EstUneAnnee(const std::string& mot)
{
    if (mot.size() != 4 || mot.compare(0, 2, "20") != 0)
        return false;
    for (char c : mot)
    {
        if (c < '0' || c > '9')
            return false;
    }
    return true;
}

static bool EstVide(const std::string& ligne)
{
    return ligne.find_first_not_of(" \t\r") == std::string::npos;
}

int main()
{
    int lignes = 0;
    int lignesExcuse = 0;
    int lignesPromesse = 0;
    int lignesJargon = 0;

    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        if (EstVide(ligne))
            continue;
        ++lignes;

        bool excuse = false;
        bool promesse = false;
        bool technique = false;
        for (const std::string& mot : Mots(ligne))
        {
            excuse = excuse || excuses.count(mot) > 0;
            promesse = promesse || promesses.count(mot) > 0 || EstUneAnnee(mot);
            technique = technique || jargon.count(mot) > 0;
        }
        lignesExcuse += excuse;
        lignesPromesse += promesse;
        lignesJargon += technique;

        std::cout << lignes;
        if (!excuse && !promesse && !technique)
            std::cout << " OK";
        if (excuse)
            std::cout << " EXCUSE";
        if (promesse)
            std::cout << " PROMESSE";
        if (technique)
            std::cout << " JARGON";
        std::cout << '\n';
    }

    const bool tropLong = lignes > 20;
    const bool sansFaute = lignesExcuse == 0 && lignesPromesse == 0 && lignesJargon == 0;
    std::cout << "LIGNES " << lignes << '\n';
    std::cout << "EXCUSES " << lignesExcuse << '\n';
    std::cout << "PROMESSES " << lignesPromesse << '\n';
    std::cout << "JARGONS " << lignesJargon << '\n';
    std::cout << "LONGUEUR " << (tropLong ? "TROP_LONG" : "OK") << '\n';
    if (lignes == 0)
        std::cout << "VERDICT VIDE\n";
    else if (sansFaute && !tropLong)
        std::cout << "VERDICT HONNETE\n";
    else
        std::cout << "VERDICT A_RECRIRE\n";
    return 0;
}
