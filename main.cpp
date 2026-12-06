//================================================================
// main.cpp LOUANN LE GUYADER ID4B
//================================================================




#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <thread>
#include <chrono>
#include "maze.h"

#ifdef _WIN32
#include <windows.h>
#endif

// LIMITES DE PAS AU CAS OU
static const int MAX_STEPS = 10000000;
//PAUSE ENTRE LES DEPLACEMENTS DE L'AGENT (en millisecondes)
static void pause_ms(int ms){
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

 // AFFICHAGE D'UN LABYRINTHE EN ACTION
static void runDemo(const std::string& file, bool randomize, int delayMs){
    Maze m(file, randomize);
    m.resetAgent();
    std::cout << "\033[2J\033[H";
    
    //TANT QUE L'AGENT EST PAS SORTIE : ON SE PLACE EN HAUT A GAUCHE, ON AFFICHE LE LABYRINTHE, ON ATTEND UN PEU, ON DEPLACE L'AGENT                          
    while (!m.isAgentAtExit() && m.getSteps() < MAX_STEPS){
        std::cout << "\033[H";                             
        m.display();
        pause_ms(delayMs);
        if (!m.moveAgent()) break;
    }
    // QUAND L'AGENT EST SORTIE OU BLOQUE : ON AFFICHE LE LABYRINTHE UNE DERNIERE FOIS
    std::cout << "\033[H";
    m.display();                                     
    if (m.isAgentAtExit())
        std::cout << "Sortie atteinte !" << std::endl;
    else
        std::cout << "Sortie non atteinte." << std::endl;
    
   pause_ms(1500);
}


// AFFICHAGE DES INDICATEUR DE PERFORMANCES 
static void runTests(const std::string& file, int nbTests, bool randomize){
    long totalExplored = 0; 
    long totalSteps = 0;
    int minExplored = INT_MAX;
    int maxExplored = 0;
    int minTest = 0;
    int maxTest = 0;
    int done = 0; // NOMBRE DE TESTS VALIDES (AGENT A ATTEINT LA SORTIE)                                  

    //POUR CHAQUES TESTS ON RECHARGE UN NOUVEAU LABYRINTHE, ON RESET L'AGENT
    for (int t = 1; t <= nbTests; ++t){
        Maze m(file, randomize);                     
        m.resetAgent();
        
        
        while (!m.isAgentAtExit() && m.getSteps() < MAX_STEPS){
            if (!m.moveAgent()) break;
        }
        if (!m.isAgentAtExit()) continue;            

        //POUR CHAQUES TESTS VALIDES ON MET A JOUR LES STATS, ON RECUPERE LE NOMBRE DE CASES EXPLOREES ET LE NOMBRE DE PAS, ON MET A JOUR LES MAX ET MIN
        ++done;
        totalExplored += m.getExplored();
        totalSteps    += m.getSteps();

    
        if (m.getExplored() < minExplored){ minExplored = m.getExplored(); minTest = t; }
        if (m.getExplored() > maxExplored){ maxExplored = m.getExplored(); maxTest = t; }
    }

    if (done == 0){
        std::cerr << "Aucun test valide." << std::endl;
        return;
    }
    
    std::cout << "\n=== " << file
              <<  (randomize ? " (entrée/sorties aléatoires)" : " (entrée/sorties du fichier)")
              << " ===\n"
              << "Tests effectues : " << done << "\n"
              << "Cases explorees en moyenne : " << (double)totalExplored / done << "\n"
              << "Pas en moyenne : " << (double)totalSteps / done << "\n"
              << "Maximum : " << maxExplored << " cases (test " << maxTest << ")\n"
              << "Minimum : " << minExplored << " cases (test " << minTest << ")\n\n";
}

int main(){
#ifdef _WIN32
    SetConsoleOutputCP(65001);                       
#endif
    
    std::srand((unsigned)std::time(0));
    const std::string file = "maze.mz";

    //LABYRINTHE ET STATS ENTREE/SORTIE DU FICHIER
    runDemo(file, false , 1);
    runTests(file, 100, false);

    //STATS AVEC ENTREE/SORTIE ALEATOIRES
    runTests(file, 100, true);
   
    return 0;
}