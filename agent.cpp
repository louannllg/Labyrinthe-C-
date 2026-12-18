//================================================================
// agent.cpp LOUANN LE GUYADER ID4B
//================================================================






#include "agent.h"
#include "maze.h"

Agent::Agent(const Maze& m, AlgoType initialAlgo): 
    maze(m),                                        //On initialise son labyrinthe 
    agentX(0),                                      //Et tout les paramètres à 0
    agentY(0), 
    steps(0), 
    explored(0), 
    algo(initialAlgo) {
        resetAgent();
    
}


//ON PLACE L'AGENT A L'ENTREE, ON REINITIALISE LES PAS ET LES CASES EXPLOREES, ON REINITIALISE LE TABLEAU DES CASES VISITEES
void Agent::resetAgent(){
    while (!openStack.empty()){                   //On vide toute la pile au début (au cas où)
        openStack.pop();
    }
    agentX = maze.getEntryX();                      //On positionne l'agent à l'entrée
    agentY = maze.getEntryY();
    steps = 0;
    visited.assign(maze.getWidth() * maze.getHeight(), 0);

    if (algo == DFS){
        explored = 0;                              // l'entree sera comptee au premier traitement
        openStack.push({agentX, agentY});
    } else {
        explored = 1;
        visited[maze.index(agentX, agentY)] = 1;
    }
}


bool Agent::moveAgent(){
    if (algo == RandomWalk){
        // ON DEFINIT LES DEPLACEMENTS POSSIBLES : HAUT, BAS, GAUCHE, DROITE
        int dx[4] = {0, 0, -1, 1}; //GAUCHE, DROITE
        int dy[4] = {-1, 1, 0, 0}; //HAUT, BAS

        int possibleMoves[4];
        int n = 0;
        //POUR CHAQUES CASES COLLEE A L'AGENT, SI ELLE EST MARCHEABLE, ON L'AJOUTE DANS LE TABLEAU DES DEPLACEMENTS POSSIBLES
        for (int i = 0; i < 4; i++){
            if (maze.isWalkable(agentX + dx[i], agentY + dy[i])){
                possibleMoves[n] = i;
                ++n;
            }
        }
        //AGENT BLOQUE
        if (n == 0){
            return false;
        } 
    
        //ON CHOISIT UN DEPLACEMENT ALEATOIREMENT PARMI CELLES POSSIBLES
        int move = possibleMoves[std::rand() % n]; 
    
        //ON DEPLACE L'AGENT
        agentX += dx[move];
        agentY += dy[move];
        steps += 1;

        //SI ON EST PAS ENCORE VISITEE, ON ENREGISTRE QU'ON A VISITE
        if (visited[maze.index(agentX,agentY)] == 0){
            explored += 1;
        }
        visited[maze.index(agentX,agentY)] += 1;
        return true;
    }
    
    //DEPLACEMENT DFS
    if (algo == DFS){
        if (openStack.empty()){
            return false;
        }
        auto[cx, cy] = openStack.top();     //On regarde les élements au sommet de la pile 
        openStack.pop();                    //On suprime les coordonnées 


        // ON DEPLACE L'AGENT
        if ( cx != agentX || cy != agentY){   //Si l'agent n'est pas déja sur la case en haut de la pile on le fait aller dessus
            agentX = cx;
            agentY = cy;
            steps += 1;
            if (visited[maze.index(agentX,agentY)] == 0){   //Si la case n'est pas visité on la rajoute aux cases exploré et on la marque comme visité 
                explored += 1;
                visited[maze.index(agentX,agentY)] = 1;
            } else {
            visited[maze.index(agentX,agentY)] += 1;        // pour le comptage du nombre de passage 
            }
        }
    
        if (isAgentAtExit()){
            return true;
        }

         // ON DEFINIT LES NOUVEAUX DEPLACEMENTS POSSIBLES : HAUT, BAS, GAUCHE, DROITE
        int dx[4] = {0, 0, -1, 1}; //GAUCHE, DROITE
        int dy[4] = {-1, 1, 0, 0}; //HAUT, BAS

        for (int i = 0; i < 4; ++i) {
            int nx = agentX + dx[i];
            int ny = agentY + dy[i];

            if (maze.isWalkable(nx, ny) && visited[maze.index(nx, ny)] == 0) { //Si le nouveau deplacement est libre et pas visité on le met en haut de la pile et ainsi de suite 
                openStack.push({nx, ny}); 
            }
        }

    }
    
    return true;
}

//AGENT A LA SORTIE
bool Agent::isAgentAtExit() const{
    return (agentX == maze.getExitX() && agentY == maze.getExitY());
}


//GETTERS 
int Agent::getSteps() const{
    return steps;
}

int Agent::getExplored() const{
    return explored;
}

int Agent::getX() const {
    return agentX;
}

int Agent::getY() const {
    return agentY;
}

const std::vector<int>& Agent::getVisited() const {
    return visited;
}