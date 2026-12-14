#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// Garde les noms dans l'ordre de leur première apparition, sans doublon.
struct ListeOrdonnee
{
    std::vector<std::string> noms;
    std::set<std::string> vus;

    void ajouter(const std::string& nom)
    {
        if (vus.insert(nom).second)
            noms.push_back(nom);
    }
};

bool commencePar(const std::string& texte, const std::string& prefixe)
{
    return texte.compare(0, prefixe.size(), prefixe) == 0;
}

void afficherListe(const std::string& titre, const ListeOrdonnee& liste)
{
    std::cout << titre << ' ' << liste.noms.size();
    for (const std::string& nom : liste.noms)
        std::cout << ' ' << nom;
    std::cout << '\n';
}

int main()
{
    ListeOrdonnee membres, promesses;
    std::set<std::string> appelants, applications;
    bool appeleParLeMoteur = false;
    long long corpsEvites = 0;

    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        std::istringstream lecture(ligne);
        std::string genre, nom;
        if (!(lecture >> genre >> nom))
            continue;

        if (genre == "MEMBRE")
        {
            membres.ajouter(nom);
        }
        else if (genre == "METHODE")
        {
            // Une méthode d'abord privée prend sa place à sa première apparition publique.
            std::string acces;
            lecture >> acces;
            if (acces == "PUBLIQUE")
                promesses.ajouter(nom);
        }
        else if (genre == "CORPS")
        {
            long long lignes = 0;
            if (lecture >> lignes)
                corpsEvites += lignes;
        }
        else if (genre == "APPEL")
        {
            appelants.insert(nom);
            const std::string prefixeApplication = "Applications/";
            if (commencePar(nom, "Engine/") || commencePar(nom, "Kernel/"))
                appeleParLeMoteur = true;
            else if (commencePar(nom, prefixeApplication))
            {
                const std::size_t debut = prefixeApplication.size();
                applications.insert(nom.substr(debut, nom.find('/', debut) - debut));
            }
        }
    }

    std::string appelePar;
    if (appelants.empty())
        appelePar = "PERSONNE";
    else if (appeleParLeMoteur)
        appelePar = "MOTEUR";
    else if (applications.size() == 1)
        appelePar = "UNE_APPLICATION " + *applications.begin();
    else
        appelePar = "APPLICATIONS " + std::to_string(applications.size());

    afficherListe("POSSEDE", membres);
    std::cout << "APPELE_PAR " << appelePar << '\n';
    std::cout << "APPELANTS " << appelants.size() << '\n';
    afficherListe("PROMET", promesses);
    std::cout << "CORPS_EVITES " << corpsEvites << '\n';
    std::cout << "VERDICT " << (membres.noms.size() <= 3 ? "SIMPLE" : "RICHE") << '\n';
    return 0;
}
