//================================================================
// maze.h LOUANN LE GUYADER ID4B
//================================================================






#ifndef MAZE_H
#define MAZE_H
#include <vector>
#include <string>
#include <iostream>   
#include <fstream>    
#include <sstream>    
#include <cstdlib>    
#include <ctime> 
#include <stack>
#include <utility>


enum CellType { 
     EMPTY = 0,
     WALL = 1, 
     ENTRY = 2, 
     EXIT_CELL = 3, 
     AGENT = 4
     };

class Maze {
    private:
    int width;                          // Nombre de cases en X
    int height;                         // Nombre de cases en Y
    int entryX, entryY;                 // Position de l'entree
    int exitX,  exitY;                  // Position de la sortie
    std::vector<int>map;                // Tableau 1D : 0 vide, 1 mur, 2 entree, 3 sortie, 4 agent
    std::vector<std::string> ascii;     // Tableau 1D des traductions en ascii ar
    std::string dotColor(int passages) const;     //Point de couleur fréquence de passage                            // 2D -> 1D
    void buildAscii();                                        // Remplit _ascii a partir des valeurs
    bool load(const std::string& fileName);                   // Charge un fichier .mz (utilise par les constructeurs)
    void randomizeEntryExit();                                // Place aleatoirement l'entree et la sortie


    public:
        Maze();                                              // 1. Constructeur par defaut (labyrinthe vide)  
        Maze(const std::string& fileName);                   // 2. Constructeur par parametre : fichier .mz
        Maze(const std::string& fileName, bool randomize);   // 3. Constructeur par parametre : fichier .mz + entree/sortie aleatoire si randomize == true
        
        int  index(int x, int y) const;
        void display(int ax, int ay, const std::vector<int>* visited,int steps, int explored) const;                                  // Affiche le labyrinthe en ascii art    
        int getWidth()  const;
        int getHeight() const;
        bool isWalkable(int x, int y) const;                 // renvoie faux si on est or du labyrinthe ou sur un mur
        void setEntry(int x, int y);
        void setExit(int x, int y); 
        int getEntryX() const;
        int getEntryY() const;
        int getExitX()  const;
        int getExitY()  const;                                     // remet l'agent a l'entree, steps et explored a 0, visited a 0
};     
#endif //MAZE_H
