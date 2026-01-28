/**
 * \file ReseauInterurbain.cpp
 * \brief Implémentattion de la classe ReseauInterurbain.
 * \author IFT-2008 & Alexis Roberge
 * \version 0.1
 * \date Juin-Juillet 2024
 *
 *  Travail pratique numéro 2
 *
 */
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <limits>
#include <algorithm>
#include <list>
#include "ReseauInterurbain.h"
//vous pouvez inclure d'autres librairies si c'est nécessaire

namespace TP2
{
    /*
     * \brief Constructeur de la classe ReseauInterurbain
     * \param[in] std::string nomReseau Le nom du réseau que l'on veut créer
     * \param[in] size_t nbVilles Le nombre de villes dans notre réseau
     */
    ReseauInterurbain::ReseauInterurbain(std::string nomReseau, size_t nbVilles) : unReseau(Graphe(nbVilles)),
    nomReseau(nomReseau){
    }

    /*
     * \brief Le destructeur de la classe ReseauInterurbain
     */
    ReseauInterurbain::~ReseauInterurbain() {

    }

    /*
     * \brief Permet de changer la taille d'un réseau
     * \param[in] size_t nouvelleTaille La nouvelle taile du graphe
     */
    void ReseauInterurbain::resize(size_t nouvelleTaille){
        unReseau.resize(nouvelleTaille);
    }

    // Méthode fournie
    /*
     * \brief Permet de construire un réseau en lui ajoutant le noms des sommets et les arcs
     * \param[in] std::ifstream & fichierEntree Le fichier qui contient les informations de notre réseau
     * \exception logic_error Si le fichier que l'on utilise n'est pas ouvert correctement
     */
    void ReseauInterurbain::chargerReseau(std::ifstream & fichierEntree)
    {
        if (!fichierEntree.is_open())
            throw std::logic_error("ReseauInterurbain::chargerReseau: Le fichier n'est pas ouvert !");

        std::string buff;

        getline(fichierEntree, nomReseau);
        nomReseau.erase(0, 20); // Enlève: Reseau Interurbain:

        int nbVilles;

        fichierEntree >> nbVilles;
        getline(fichierEntree, buff); //villes

        unReseau.resize(nbVilles);

        getline(fichierEntree, buff); //Liste des villes

        size_t i = 0;

        getline(fichierEntree, buff); //Premiere ville

        while(buff != "Liste des trajets:")
        {
            unReseau.nommer(i, buff);
            getline(fichierEntree, buff);
            i++;
        }

        while(!fichierEntree.eof())
        {
            getline(fichierEntree, buff);
            std::string source = buff;
            getline(fichierEntree, buff);
            std::string destination = buff;

            getline(fichierEntree, buff);
            std::istringstream iss(buff);

            float duree;
            iss >> duree;

            float cout;
            iss >> cout;

            unReseau.ajouterArc(unReseau.getNumeroSommet(source), unReseau.getNumeroSommet(destination), duree, cout);
        }
    }

    /*
     * \brief Utilise l'algorithme de Dijkstra pour trouver le chemin le plus court entre une source et une destination
     * \param[in] const std::string& source Le nom du sommet source
     * \param[in] const std::string& destination Le nom du sommet destination
     * \param[in] bool dureeCout True si on utilise la durée pour calculer le chemin le plus court, False si on utilise le coût
     * \return Chemin le chemin le plus court entre la source et la destination
     */
    Chemin ReseauInterurbain::rechercheCheminDijkstra(const std::string& source, const std::string& destination, bool dureeCout) const
    {
        Chemin cheminTrouve;
        std::vector<float> distance (unReseau.getNombreSommets()); // On crée tous les conteneurs nécéssaires à l'algorithme
        std::vector<int> predecesseur (unReseau.getNombreSommets());
        std::vector<std::string> sommets (unReseau.getNombreSommets());
        std::vector<bool> sommetssolution (unReseau.getNombreSommets());
        for (size_t i = 0; i < unReseau.getNombreSommets(); ++i) // On initialise tous les conteneurs nécéssaires à l'algorithme
        {
            distance[i] = std::numeric_limits<float>::max();
            predecesseur[i] = -1;
            sommets[i] = unReseau.getNomSommet(i);
            sommetssolution[i] = false;
        }
        distance[unReseau.getNumeroSommet(source)] = 0;
        std::string noeud = sommets[0];
        while (!sommets.empty() && noeud != destination) // On trouve le sommet dont la distance est minimale
        {
            float min = std::numeric_limits<float>::max();
            for (size_t i = 0; i < distance.size(); ++i)
            {
                if (distance[i] < min && !sommetssolution[i] )
                {
                    min = distance[i];
                    noeud = sommets[i];
                }
            }
            sommetssolution[unReseau.getNumeroSommet(noeud)] = true; // On indique que nous avons traité ce sommet
            for (size_t voisin : unReseau.listerSommetsAdjacents(unReseau.getNumeroSommet(noeud))) // On parcours tous les voisins du sommet courant
            {
                std::string nomvoisin = unReseau.getNomSommet(voisin);
                if (std::find(sommets.begin(), sommets.end(), nomvoisin) != sommets.end())
                {
                    if (dureeCout) // Si on utilise la durée pour calculer le trajet le plus cours
                    {
                        float temp = distance[unReseau.getNumeroSommet(noeud)] + (unReseau.getPonderationsArc(unReseau.getNumeroSommet(noeud), voisin)).duree;
                        if (temp < distance[voisin])
                        {
                            distance[voisin] = temp;
                            predecesseur[voisin] = unReseau.getNumeroSommet(noeud);
                        }
                    }
                    else // Si on utilise le coût pour calculer le trajet le plus cours
                    {
                        float temp = distance[unReseau.getNumeroSommet(noeud)] + (unReseau.getPonderationsArc(unReseau.getNumeroSommet(noeud), voisin)).cout;
                        if (temp < distance[voisin])
                        {
                            distance[voisin] = temp;
                            predecesseur[voisin] = unReseau.getNumeroSommet(noeud);
                        }
                    }
                }
            }
        }
        if (noeud != destination) // Si le dernier sommet traité n'est pas la destination, cela veut dire qu'il n'y a pas de trajet entre la source et la destination possible
        {
            cheminTrouve.reussi = false;
        }
        else
        {
            cheminTrouve.reussi = true;
        }
        size_t ville = unReseau.getNumeroSommet(destination);
        while (predecesseur[ville] != -1 && cheminTrouve.reussi) // On fait un parcours inverse pour avoir les villes et le coût de chaque arc du trajet parcouru
        {
            cheminTrouve.listeVilles.insert(cheminTrouve.listeVilles.begin(), unReseau.getNomSommet(ville));
            if (dureeCout)
            {
                cheminTrouve.dureeTotale = cheminTrouve.dureeTotale + unReseau.getPonderationsArc(predecesseur[ville], ville).duree;
            }
            else
            {
                cheminTrouve.coutTotal = cheminTrouve.coutTotal + unReseau.getPonderationsArc(predecesseur[ville], ville).cout;
            }
            ville = predecesseur[ville];
        }
        cheminTrouve.listeVilles.insert(cheminTrouve.listeVilles.begin(), source);
        return cheminTrouve;

    }

    /*
     * \brief Utilise l'algorithme Kosaraju pour trouver les composantes fortement connexes du graphe
     * \return std::vector<std::vector<std::string>> Un vecteur de vecteur de noms des sommets pour chaque composante
     */
    std::vector<std::vector<std::string> > ReseauInterurbain::algorithmeKosaraju()
    {
        std::vector<std::vector<std::string> > composantes;
        Graphe inverse = unReseau.inverse(); // On obtient le graphe inverse de notre réseau
        auto pile = inverse.explore_profondeur(); // On fait l'exploration en profondeur du graphe inverse
        std::vector<bool> visites(unReseau.getNombreSommets(), false);
        while (!pile.empty())
        {
            auto courant = pile.top();
            pile.pop();
            auto sommet = unReseau.getNumeroSommet(courant);
            if (!visites[sommet]) // Si le sommet courant n'a pas été visité, on l'explore
            {
                std::vector<std::string> abandons;
                std::stack<std::string> resultat;
                unReseau.explore_profondeur_avec_source(sommet, resultat, visites);
                while (!resultat.empty()) // On parcours toute la pile
                {
                    if (std::find(abandons.begin(), abandons.end(), resultat.top()) == abandons.end()) // Si le nom n'est pas dans le vecteur, on l'ajoute
                    {
                        abandons.push_back(resultat.top());
                    }
                    resultat.pop();
                }
                composantes.push_back(abandons); // on ajoute les vecteurs de chaque composante
            }
        }
        return composantes;
    }

    //À compléter au besoin par d'autres méthodes

}//Fin du namespace
