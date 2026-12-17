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

enum AlgoType {
    RandomWalk,
    DFS
};

class Agent {
    private:
        const Maze &maze;
        int agentX;                                               // Position de l'agent
        int agentY;
        int steps;                                                // Nombre de pas
        int explored; 
        AlgoType algo;
        std::stack<std::pair<int, int>> openStack;                //création de la pile                                             // Nombre de cases explorees
        std::vector<int> visited;


    public:
        Agent(const Maze& m, AlgoType initialAlgo = RandomWalk);
        void resetAgent();
        bool moveAgent();
        bool isAgentAtExit() const;

        int index(int x, int y) const; 
        int getX() const;
        int getY() const;
        int getSteps() const;
        int getExplored() const;
        const std::vector<int>& getVisited() const;

};

#endif // AGENT_H






