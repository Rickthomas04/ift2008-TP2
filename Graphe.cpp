/**
 * \file Graphe.cpp
 * \brief Implémentation d'un graphe orienté.
 * \author IFT-2008 & Alexis Roberge
 * \version 0.1
 * \date Juin-Juillet 2024
 *
 *  Travail pratique numéro 2
 *
 */

#include "Graphe.h"
#include <stack>
//vous pouvez inclure d'autres librairies si c'est nécessaire

namespace TP2
{

    /*
     * \brief Constructeur de la classe graphe, construit un graphe sans arcs
     * \param[in] size_t nbSommets Le nombre de sommets du graphe
     */
    Graphe::Graphe(size_t nbSommets) : nbArcs (0) {
        this->resize(nbSommets);
    }

    /*
     * \brief Destructeur de la classe graphe
     */
    Graphe::~Graphe(){
    }

    /*
     * \brief Change la taille d'un graphe vide, et modifie les membres du graphe avec la nouvelle taille donnée
     * \param[in] size_t nouvelleTaille La nouvelle taille du graphe
     */
    void Graphe::resize(size_t nouvelleTaille){
        nbSommets = nouvelleTaille; // On ajuste la taille des membres du graphe
        noms.resize(nouvelleTaille);
        listesAdj.resize(nouvelleTaille);
    }

    /*
     * \brief On assigne un nom à un sommet particulier
     * \param[in] size_t sommet Le numéro du sommet à lequel on veut assigner un nom
     * \param[in] const std::string& nom Le nom que l'on veut assigner au sommet
     * \exception logic_error Si le numéro du sommet donné est plus grand que le nombre de sommets dans le graphe
     */
    void Graphe::nommer(size_t sommet, const std::string& nom){
        if (sommet >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        noms[sommet] = nom; // On donne le nom au sommet
    }

    /*
     * \brief On ajoute un arc à notre graphe
     * \param[in] size_t source Le numéro du sommet source de l'arc
     * \param[in] size_t destination Le numéro du sommet destination de l'arc
     * \param[in] float duree La durée du passage par cet arc
     * \param[in] float cout Le cout du passage par cet arc
     * \exception logic_error Si le numéro du sommet source ou destination donné est plus grand que le nombre de sommets dans le graphe
     * \exception logic_error Si l'arc qu'on veut ajouter existe déja dans le graphe
     */
    void Graphe::ajouterArc(size_t source, size_t destination, float duree, float cout){
        if (source >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet source ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        if (destination >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet destination ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        if (arcExiste(source, destination))
        {
            throw std::logic_error ("Cet arc existe deja");
        }
        Ponderations p; // On crée la pondération et assigne les valeurs données en paramètres
        p.duree = duree;
        p.cout = cout;
        listesAdj[source].push_back(Arc(destination,p)); // On ajoute l'arc à la liste d'adjacence
        nbArcs++; // On incrémente le membre puisque qu'il y a un arc de plus

    }

    /*
     * \brief On enlève un arc de notre graphe
     * \param[in] size_t source Le numéro du sommet source de l'arc
     * \param[in] size_t destination Le numéro du sommet destination de l'arc
     * \exception logic_error Si le numéro du sommet source ou destination donné est plus grand que le nombre de sommets dans le graphe
     * \exception logic_error Si l'arc qu'on veut ajouter n'existe pas dans le graphe
     */
    void Graphe::enleverArc(size_t source, size_t destination){
        int nombrearcsavant = getNombreArcs();
        if (source >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet source ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        if (destination >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet destination ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        std::list<Arc> & liste = listesAdj[source];
        for (auto it = liste.begin(); it != liste.end(); ++it) // on parcours tous les arcs partant de la source
        {
            if (it->destination == destination) // Si la destination est celle recherchée, on l'efface
            {
                liste.erase(it);
                nbArcs--;
            }
        }
        if (nombrearcsavant == nbArcs) // Si les 2 valeurs sont égales, cela veut dire qu'aucun arc n'a été supprimé
        {
            throw std::logic_error ("L'arc n'existe pas");
        }
    }

    /*
     * \brief On vérifie si un arc existe dans le graphe
     * \param[in] size_t source Le numéro du sommet source de l'arc
     * \param[in] size_t destination Le numéro du sommet destination de l'arc
     * \exception logic_error Si le numéro du sommet source ou destination donné est plus grand que le nombre de sommets dans le graphe
     * \return True si l'arc existe dans le graphe, False sinon
     */
    bool Graphe::arcExiste(size_t source, size_t destination) const{
        if (source >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet source ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        if (destination >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet destination ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        std::list<Arc>  liste = listesAdj[source];
        for (auto it = liste.begin(); it != liste.end(); ++it) // on parcours tous les arcs partant de la source
        {
            if (it->destination == destination) // Si la destination est celle recherchée, on retourne True
            {
                return true;
            }
        }
        return false; //Si on se rend ici ça veut dire que l'arc n'existe pas
    }

    /*
     * \brief On donne tous les sommets qui sont adjacent à un sommet en particulier
     * \param[in] size_t sommet Le numéro du sommet dont on cherche les voisins
     * \exception logic_error Si le numéro du sommet donné est plus grand que le nombre de sommets dans le graphe
     * \return std::vector<size_t> Un vecteur qui contient les numéros des sommets adjacents à celui donné
     */
    std::vector<size_t> Graphe::listerSommetsAdjacents(size_t sommet) const
    {
        if (sommet >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        std::list<Arc> liste = listesAdj[sommet];
        std::vector<size_t> listeSommets;
        for (auto it = liste.begin(); it != liste.end(); ++it) // on parcours tous les arcs partant du sommet donné
        {
            if (arcExiste(sommet, it->destination)) // Si l'arc existe on l'ajoute dans la liste de voisins
            {
                listeSommets.push_back((it->destination));
            }
        }
        return listeSommets;
    }

    /*
     * \brief Donne le nom d'un sommet
     * \param[in] size_t sommet Le numéro du sommet dont on veut le nom
     * \exception logic_error Si le numéro du sommet donné est plus grand que le nombre de sommets dans le graphe
     * \return std::string Le nom du sommet donné
     */
    std::string Graphe::getNomSommet(size_t sommet) const
    {
        if (sommet >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        return noms[sommet];
    }

    /*
     * \brief Donne le numéro d'un sommet
     * \param[in] const std::string& nom Le nom du sommet dont on veut le numéro
     * \exception logic_error Si il n'y a pas de sommet avec ce nom dans le graphe
     * \return size_t Le numéro du sommet donné
     */
    size_t Graphe::getNumeroSommet(const std::string& nom) const
    {
        size_t i = 0;
        for (std::string const& var : noms) // On parcourt le conteneur de noms
        {
            if (var == nom) // Si le nom est le même que celui donné, on retourne l'indice courant
            {
                return i;
            }
            i++;
        }
        throw std::logic_error ("Il n'y a aucun sommet avec ce nom"); // Si on se rend jusque ici cela veut dire que le nom n'existe pas
    }

    /*
     * \brief Donne le nombre de sommets du graphe
     * \return int Le nombre de sommets dans le graphe
     */
    int Graphe::getNombreSommets() const
    {
        return int(nbSommets);
    }

    /*
     * \brief Donne le nombre d'arcs du graphe
     * \return int Le nombre d'arcs dans le graphe
     */
    int Graphe::getNombreArcs() const
    {
        return int(nbArcs);
    }

    /*
     * \brief Donne la pondération d'un arc en particulier
     * \param[in] size_t source Le numéro du sommet source de l'arc
     * \param[in] size_t destination Le numéro du sommet destination de l'arc
     * \exception logic_error Si le numéro du sommet source ou destination donné est plus grand que le nombre de sommets dans le graphe
     * \exception logic_error Si l'arc qu'on cherche n'existe pas dans le graphe
     * \return Ponderation La pondération de l'arc entre les sommets source et destination
     */
    Ponderations Graphe::getPonderationsArc(size_t source, size_t destination) const
    {
        if (source >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet source ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        if (destination >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet destination ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        if (!(arcExiste(source, destination)))
        {
            throw std::logic_error ("Cet arc n'existe pas");
        }
        Ponderations poids;
        std::list<Arc> liste = listesAdj[source];
        for (Arc arc : liste) // on parcours tous les arcs partant de la source
        {
            if (arc.destination == destination) // Si la destination est celle recherchée, on prend les valeurs des membres de l'arc
            {
                poids.cout = arc.poids.cout;
                poids.duree = arc.poids.duree;
            }
        }
        return poids;
    }

    /*
     * \brief Donne l'inverse du graphe
     * \return Graphe Le graphe inversé
     */
    Graphe Graphe::inverse() const
    {
        Graphe inverse(getNombreSommets());
        inverse.noms = noms; // On copie les noms pour le graphe inverse, les sommets ne bougent pas
        for (size_t i = 0; i < getNombreSommets(); ++i) // On parcours tous les sommets
        {
            for (Arc arc : listesAdj[i]) // On parcours tous les arcs pour l'indice courant
            {
                inverse.ajouterArc(arc.destination, i, arc.poids.duree, arc.poids.cout); // on ajoute l'arc en inversant la source et la destination
            }
        }
        return inverse;
    }

    /*
     * \brief Fait une exploration en profondeur complète d'un graphe
     * \return std::stack<std::string> Une pile avec les noms des sommets visités
     */
    std::stack<std::string> Graphe::explore_profondeur() const
    {
        std::vector<bool> visites(getNombreSommets(), false); // On initialise un vecteur avec des False, car aucun sommet n'a été visité pour l'instant
        std::stack<std::string> resultat;
        for (size_t i = 0; i< getNombreSommets(); ++i) // On parcours le vecteur qui nous dit si un sommet est visité ou non
        {
            if (!visites[i]) // Si le sommet n'a pas été visité, on l'explore
            {
                explore_profondeur_avec_source(i, resultat, visites);
            }
        }
        return resultat;
    }

    /*
     *\brief Fait une exploration en profondeur sur les voisins d'un sommet en particulier
     * \param[in] size_t sommet Le numéro du sommet dont on part l'exploration
     * \param[in] std::stack<std::string>& resultat Une pile contenant les noms des sommets voisins visités
     * \param[in] std::vector<bool>& visites Un vecteur qui permet de savoir si un sommet à été visité ou non
     * \exception logic_error Si le numéro du sommet donné est plus grand que le nombre de sommets dans le graphe
     */
    void Graphe::explore_profondeur_avec_source(size_t sommet, std::stack<std::string>& resultat, std::vector<bool>& visites) const
    {
        if (sommet >= nbSommets)
        {
            throw std::logic_error ("Le numero du sommet ne peut pas etre plus grand que le nombre de sommets du graphe");
        }
        visites[sommet] = true; // On indique que le sommet courant à été visité
        for (Arc voisin : listesAdj[sommet]) // On parcours tous les voisins de ce sommet
        {
            if (!visites[voisin.destination]) //Si un voisin n'a pas été visité, on l'explore
            {
                explore_profondeur_avec_source(voisin.destination, resultat, visites);
            }
            resultat.push(noms[sommet]); // On ajoute le nom du sommet visité dans la pile
        }
    }


}//Fin du namespace
