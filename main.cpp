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
#include "agent.h"

#ifdef _WIN32
#include <windows.h>
#endif

// LIMITES DE PAS AU CAS OU
static const int MAX_STEPS = 10000000;
//PAUSE ENTRE LES DEPLACEMENTS DE L'AGENT (en millisecondes)
static void pause_ms(int ms){
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
};


 // AFFICHAGE D'UN LABYRINTHE EN ACTION
static void runDemo(const std::string& file, bool randomize, int delayMs, AlgoType algo){
    Maze m(file, randomize);
    Agent a(m, algo);

    std::cout << "\033[2J\033[H";
    
    //TANT QUE L'AGENT EST PAS SORTIE : ON SE PLACE EN HAUT A GAUCHE, ON AFFICHE LE LABYRINTHE, ON ATTEND UN PEU, ON DEPLACE L'AGENT                          
    while (!a.isAgentAtExit() && a.getSteps() < MAX_STEPS){
        std::cout << "\033[H";                             
        m.display(a.getX(), a.getY(), &a.getVisited(), a.getSteps(), a.getExplored());
        pause_ms(delayMs);
        if (!a.moveAgent()) break;
    }
    // QUAND L'AGENT EST SORTIE OU BLOQUE : ON AFFICHE LE LABYRINTHE UNE DERNIERE FOIS
    std::cout << "\033[H";
    m.display(a.getX(), a.getY(), &a.getVisited(), a.getSteps(), a.getExplored());                                     
    if (a.isAgentAtExit())
        std::cout << "Sortie atteinte !" << std::endl;
    else
        std::cout << "Sortie non atteinte." << std::endl;
    
   pause_ms(1500);
}

// AFFICHAGE DES INDICATEUR DE PERFORMANCES 
static void runTests(const std::string& file, int nbTests, bool randomize, AlgoType algo){
    long totalExplored = 0; 
    long totalSteps = 0;
    int minExplored = INT_MAX;
    int maxExplored = 0;
    int minTest = 0;
    int maxTest = 0;
    int done = 0; // NOMBRE DE TESTS VALIDES (AGENT A ATTEINT LA SORTIE)                                  
    int minSteps = INT_MAX;
    int maxSteps = 0;
    int minStepTest = 0;
    int maxStepTest = 0;



    //POUR CHAQUES TESTS ON RECHARGE UN NOUVEAU LABYRINTHE, ON RESET L'AGENT
    for (int t = 1; t <= nbTests; ++t){
        Maze m(file, randomize);                     
        Agent a(m, algo);
        
        
        while (!a.isAgentAtExit() && a.getSteps() < MAX_STEPS){
            if (!a.moveAgent()) break;
        }
        if (!a.isAgentAtExit()) continue;            

        //POUR CHAQUES TESTS VALIDES ON MET A JOUR LES STATS, ON RECUPERE LE NOMBRE DE CASES EXPLOREES ET LE NOMBRE DE PAS, ON MET A JOUR LES MAX ET MIN
        ++done;
        totalExplored += a.getExplored();
        totalSteps    += a.getSteps();

    
        if (a.getExplored() < minExplored){ minExplored = a.getExplored(); minTest = t; }
        if (a.getExplored() > maxExplored){ maxExplored = a.getExplored(); maxTest = t; }

        if (a.getSteps()< minSteps) { minSteps = a.getSteps(); minStepTest = t; }
        if (a.getSteps() > maxSteps) { maxSteps = a.getSteps(); maxStepTest = t; }
    }

    if (done == 0){
        std::cerr << "Aucun test valide." << std::endl;
        return;
    }
    
    if (algo == RandomWalk){
    std::cout << "\n=== " << file
              <<  (randomize ? " (Chemin aléatoire avec entrée/sorties aléatoires)" : " (Chemin aléatoire avec entrée/sorties du fichier)")
              << " ===\n"
              << "Tests effectues : " << done << "\n"
              << "Maximum de pas : "<< maxSteps << " pas (test "<<maxStepTest<<")\n"
              << "Minimum de pas : "<< minSteps << " pas (test "<<minStepTest<<")\n"
              << "Pas en moyenne : " << (double)totalSteps / done << "\n"
              << "Maximum : " << maxExplored << " cases (test " << maxTest << ")\n"
              << "Minimum : " << minExplored << " cases (test " << minTest << ")\n\n"
              << "Cases explorees en moyenne : " << (double)totalExplored / done << "\n";
    }
    if (algo == DFS){
    std::cout << "\n=== " << file
              <<  (randomize ? " (Chemin DFS avec entrée/sorties aléatoires)" : " (Chemin DFS avec entrée/sorties du fichier)")
              << " ===\n"
              << "Tests effectues : " << done << "\n"
              << "Maximum de pas : "<< maxSteps << " pas (test "<<maxStepTest<<")\n"
              << "Minimum de pas : "<< minSteps << " pas (test "<<minStepTest<<")\n"
              << "Pas en moyenne : " << (double)totalSteps / done << "\n"
              << "Maximum de cases: " << maxExplored << " cases (test " << maxTest << ")\n"
              << "Minimum de cases: " << minExplored << " cases (test " << minTest << ")\n\n"
              << "Cases explorees en moyenne : " << (double)totalExplored / done << "\n";
    }

}


int main(){
#ifdef _WIN32
    SetConsoleOutputCP(65001);                       
#endif
    
    std::srand((unsigned)std::time(0));
    const std::string file = "maze.mz";

    //AFFICCHAGE LABYRINTHE ET STATS D'ABORD DFS PUIS ALEATOIRE
    runDemo(file, false , 50, DFS);

    runTests(file, 100, false, DFS);
    runTests(file, 100, true, DFS);
    runTests(file, 100, false, RandomWalk);
    runTests(file, 100, true, RandomWalk);
    
   
    return 0;
}