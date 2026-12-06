//================================================================
// maze.cpp LOUANN LE GUYADER ID4B
//================================================================






#include "maze.h"

//CONSTRUCTEUR PAR DEFAUT : LABYRINTHE VIDE
Maze::Maze(){
    width = 0;
    height = 0;
    entryX = 0;
    entryY = 0;
    exitX = 0;
    exitY = 0;

    buildAscii();
}
 
//CONSTRUCTEUR PAR PARAMETRE : LABYRINTHE CHARGE A PARTIR D'UN FICHIER .mz
Maze::Maze(const std::string& fileName){
    width = 0;
    height = 0;
    entryX = 0;
    entryY = 0;        
    exitX = 0;
    exitY = 0;
    agentX = 0;
    agentY = 0;
    steps = 0;
    explored = 0;

    buildAscii();
    load(fileName);
    resetAgent();

}
//CONSTRUCTEUR PAR PARAMETRE : LABYRINTHE CHARGE A PARTIR D'UN FICHIER .mz + ENTREE/SORTIE ALEATOIRE SI randomize == true
Maze ::Maze(const std::string& fileName, bool randomize){
    width = 0;
    height = 0;
    entryX = 0;
    entryY = 0;        
    exitX = 0;
    exitY = 0;
    agentX = 0;
    agentY = 0;
    steps = 0;
    explored = 0;

    buildAscii();
    load(fileName);
    if(randomize){
        randomizeEntryExit();
    }
    resetAgent();

}
//AFFICHAGE DU LABYRINTHE 
void Maze::display() const{
        if (map.empty()){
        std::cout << "(labyrinthe vide)" << std::endl;
        return;
    }
    // SI LE X ET Y CORRESPOND A L'AGENT ALORS L'ASCII AFFICHERA L'AGENT
    for (int y = 0; y < height; ++y){
        for (int x = 0; x < width; ++x){
            int cell = map[index(x, y)];
            if (x == agentX && y == agentY){
                std::cout << ascii[AGENT];
            //AJOUTE UN POINT DE COULEUR EN FONCTION DU NOMBRE DE PASSAGES DEPUIS L'ENTREE
            } else if (cell == EMPTY && !visited.empty() && visited[index(x, y)] > 0){
                std::cout << dotColor(visited[index(x, y)]) << " \u00B7\033[0m";   // point colore
            }else{
                std::cout << ascii[cell];
            }
        }
        std::cout << '\n';
    }
    //POUR CHAQUES AFFICHAGE DU LABYRINTHE ON AFFICHE LE NOMBRE DE PAS ET LE NOMBRE DE CASES EXPLOREES
    std::cout << "Pas : " << steps << '\n';
    std::cout << "Cases explorees : " << explored << '\n';


}
//APPLICATION DE LA COULEUR A UN POINT SELON LE NOMBRE DE PASSAGES
std::string Maze::dotColor(int passages) const{
    int color;
    if (passages <= 5)  color = 224;    // rouge très clair
    else if (passages <= 15)  color = 210;   // rouge clair
    else if (passages <= 40) color = 196;   // rouge moyen
    else if (passages <= 100) color = 199;   // rose
    else                     color = 165;   // violet
    return "\033[38;5;" + std::to_string(color) + "m";
}
//GETTERS
int Maze::getEntryX() const{
    return entryX;
}
int Maze::getEntryY() const{
    return entryY;
}
int Maze::getExitX() const{
    return exitX;
}
int Maze::getExitY() const{
    return exitY;
    
}
int Maze::getWidth() const{
    return width;
}
int Maze::getHeight() const{
    return height;
}
// Setters //
void Maze::setEntry(int x, int y){
    // SI ON SE PLACE OR DU LABYRINTHE OU SUR UN MUR, ON NE FAIT RIEN
    if (map.empty()) return;
    if (x < 0 || y < 0 || x >= width || y >= height) return;
    //SINON ON REMPLE LES COORDONNEES DE L'ENTREE ET ON MET LA CASE CORRESPONDANTE A ENTRY
    entryX = x;
    entryY = y;
    map[index(x, y)] = ENTRY;
}

void Maze::setExit(int x, int y){
    // SI ON SE PLACE OR DU LABYRINTHE OU SUR UN MUR, ON NE FAIT RIEN
    if (map.empty()) return;
    if (x < 0 || y < 0 || x >= width || y >= height) return;
    //SINON ON REMPLE LES COORDONNEES DE LA SORTIE ET ON MET LA CASE CORRESPONDANTE A EXIT_CELL
    exitX = x;
    exitY = y;
    map[index(x, y)] = EXIT_CELL;
}

//CONVERSION DU TABLEAU 2D EN TABLEAU 1D AVEC LA FORMULE : index = y * width + x
int Maze::index(int x, int y) const{
    return y * width + x;
}

//CONSTRUCTION DE L'ASCII ART A PARTIR DES VALEURS DU LABYRINTHE
void Maze::buildAscii(){
    ascii.assign(5, "  ");
    ascii[EMPTY]     = "  ";
    ascii[WALL]      = "\033[1;97m\u2588\u2588\033[0m";   // deux blocs pleins (case carree)
    ascii[ENTRY]     = "\033[1;32m E\033[0m";   // E en vert
    ascii[EXIT_CELL] = "\033[1;31m S\033[0m";   // S en rouge
    ascii[AGENT]     = "\033[1;33m @\033[0m";   // @ en jaune
    
}

bool Maze::load(const std::string& fileName){

    //CHARGEMENT DU FICHIER .mz
    std::ifstream file(fileName.c_str());
    if (!file){
        std::cerr << "Erreur : impossible d'ouvrir " << fileName << std::endl;
    return false;
    }
    //ON LIT LE FICHIER LIGNE PAR LIGNE, ON STOCKE LES VALEURS DANS UN TABLEAU 1D TEMPORAIRE
    std::vector<int> tmp;
    int w = 0, h = 0;
    std::string line;

    //ON TRANSFORME LA LIGNE EN UN STREAM, ON LIT CHAQUE VALEUR ET ON LES STOCKE DANS LE TABLEAU TEMPORAIRE
    while (std::getline(file, line)){
        std::istringstream iss(line);
        int value, count = 0;
        while (iss >> value){
            tmp.push_back(value);
            ++count;
        }
        //LA PREMIERE LIGNE DEFINIT LA LARGEUR DU LABYRINTHE, LES LIGNES SUIVANTES DOIVENT AVOIR LA MEME LONGUEUR, SINON ERREUR
        if (count == 0) continue;               
        if (h == 0) w = count;                  
        else if (count != w){
            std::cerr << "Erreur : ligne " << (h + 1) << " de longueur differente dans " << fileName << std::endl;
            return false; 
        }     
        ++h;

    }
    //FICHIER VIDE OU ILLISIBLE
    if (w == 0 || h == 0){
        std::cerr << "Erreur : fichier vide ou ilisible " << fileName << std::endl;
        return false;
    }
    // ON ENREGISTRE ENFIN DANS L'OBJET LES VALEURS DU LABYRINTHE
    width = w;
    height = h;
    map = tmp;

    // RETROUVER L'ENTREE ET LA SORTIE DANS LE LABYRINTHE
    for (int y = 0; y < height; ++y){
        for (int x = 0; x < width; ++x){
            if (map[index(x, y)] == ENTRY)     { entryX = x; entryY = y; }
            if (map[index(x, y)] == EXIT_CELL) { exitX  = x; exitY  = y; }
        }
    }
    return true;
}

void Maze::randomizeEntryExit(){
     if (map.empty()) return;

    //ON SELECTIONNE LES CASES POUR UNE POTENTIELLE ENTREE ET SORTIE : LES CASES DU BORD QUI SONT VOISINES D'UNE CASE VIDE (EMPTY) SONT DES CANDIDATS
    std::vector<int> candidates;
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
        {   
            // SI ON EST PAS SUR UN BORD OU SUR UN COIN, ON CONTINUE
            bool border = (x == 0 || y == 0 || x == width - 1 || y == height - 1);
            bool corner = (x == 0 || x == width - 1) && (y == 0 || y == height - 1);
            if (!border || corner) continue;

            //CASE VIDE VOISINE VIDE ?
            int ix = x, iy = y;                  
            if (x == 0) ix = 1;
            else if (x == width - 1) ix = width - 2;
            else if (y == 0) iy = 1;
            else iy = height - 2;

            if (map[index(ix, iy)] == EMPTY)
                candidates.push_back(index(x, y));
        }
    if (candidates.size() < 2) return;

    //TIRAGE ALEATOIRE DE DEUX CASES DIFFERENTES PARMI LES CANDIDATS
    int a = std::rand() % candidates.size();
    int b;
    do {
        b = std::rand() % candidates.size();
    } while (b == a);

    //ON EFFACE L'ANCIENNE ENTREE ET SORTIE EN LES REMPLISSANT DE WALL, PUIS ON PLACE LA NOUVELLE ENTREE ET SORTIE
    map[index(getEntryX(), getEntryY())] = WALL;
    map[index(getExitX(),  getExitY())]  = WALL;

    //UTILISATION DE LA FONCTION setEntry ET setExit POUR PLACER L'ENTREE ET LA SORTIE ALEATOIREMENT
    setEntry(candidates[a] % width, candidates[a] / width);
    setExit (candidates[b] % width, candidates[b] / width);
    
}

//RENVOIE FAUX SI ON EST OR DU LABYRINTHE OU SUR UN MUR
bool Maze::isWalkable(int x, int y) const{
    if (x < 0 || y < 0 || x >= width || y >= height) return false;
    return map[index(x, y)] != WALL;
}

//------------Agent methods---------------

//ON PLACE L'AGENT A L'ENTREE, ON REINITIALISE LES PAS ET LES CASES EXPLOREES, ON REINITIALISE LE TABLEAU DES CASES VISITEES
void Maze::resetAgent(){
    agentX = entryX;
    agentY = entryY;
    steps = 0;
    explored = 1;
    visited.assign(width * height, 0);
    visited[index(agentX, agentY)] = 1;
}


bool Maze::moveAgent(){
    if (map.empty()) return false;
    // ON DEFINIT LES DEPLACEMENTS POSSIBLES : HAUT, BAS, GAUCHE, DROITE
    int dx[4] = {0, 0, -1, 1}; //GAUCHE, DROITE
    int dy[4] = {-1, 1, 0, 0}; //HAUT, BAS

    int possibleMoves[4];
    int n = 0;
    //POUR CHAQUES CASES COLLEE A L'AGENT, SI ELLE EST MARCHEABLE, ON L'AJOUTE DANS LE TABLEAU DES DEPLACEMENTS POSSIBLES
    for (int i = 0; i < 4; i++){
        if (isWalkable(agentX + dx[i], agentY + dy[i])){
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
    if (visited[index(agentX, agentY)] == 0){
        explored += 1;
    }
    visited[index(agentX, agentY)] += 1;
    
    return true;
}


bool Maze::isAgentAtExit() const{
    return (agentX == exitX && agentY == exitY);
}

int Maze::getSteps() const{
    return steps;
}

int Maze::getExplored() const{
    return explored;
}
