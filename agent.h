//================================================================
// agent.h LOUANN LE GUYADER ID4B
//================================================================






#ifndef AGENT_H
#define AGENT_H
#include <vector>
#include <stack>
#include <utility>
#include "maze.h"

class Maze;

enum AlgoType {                                               //Mise en place des deux algorithmes possibles pour l'agent
    RandomWalk,
    DFS
};

class Agent {
    private:
        const Maze &maze;                                          //Réfrence vers le labyrinthe
        int agentX;                                               // Position de l'agent
        int agentY;
        int steps;                                                // Nombre de pas
        int explored; 
        AlgoType algo;
        std::stack<std::pair<int, int>> openStack;                //création de la pile                                           
        std::vector<int> visited;                                 //nombre de visite par cases: Cases visité (1 et plus pour les points de couleurs) ou non visitié (0)


    public:
        Agent(const Maze& m, AlgoType initialAlgo = RandomWalk);    //On met l'agent sur le labyrinthe "m" et on choisi son algo (aléatoire par défaut)
        void resetAgent();
        bool moveAgent();
        bool isAgentAtExit() const;
                                                                    //Accès vers les états en cours de l'agent
        int index(int x, int y) const; 
        int getX() const;
        int getY() const;
        int getSteps() const;
        int getExplored() const;
        const std::vector<int>& getVisited() const;

};

#endif // AGENT_H






