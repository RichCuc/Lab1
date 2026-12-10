#include <iostream>
#include <fstream>
#include "Manager.h"
#include "Utils.h"
#include "Logger.h"

int main()
{
    std::ofstream logfile("log.txt", std::ios::trunc);
    Logger log(std::cerr);
    if (logfile)
        log.vFile(logfile);
    else
        std::cout << "Log file ERROR!\n";

    Manager manager;
    int vvod;

    while (true)
    {
        menu();
        while (true)
        {
            std::cout << "\nInput: ";
            if ((std::cin >> vvod) && (vvod >= 0 && vvod <= 11) &&
                std::cin.peek() == '\n')
                break;
            if (std::cin.eof()) return 0;
            std::cout << "Input 0-11!\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        std::cerr << vvod << "\n";

        switch (vvod)
        {
        case 1:
            manager.addPipe();
            break;
        case 2:
            manager.addKC();
            break;
        case 3:
            manager.lookPipes();
            break;
        case 4:
            manager.lookKC();
            break;
        case 5:
            manager.saveFile();
            break;
        case 6:
            manager.loadFile();
            break;
        case 7:
            manager.connect();
            break;
        case 8:
            manager.topologicalSort();
            break;
        case 9:
            manager.lookConnections();
            break;
        case 10:
            manager.findMaxFlow();
            break;
        case 11:
            manager.findShortestPathBellmanFord();
            break;
        case 0:
            std::cout << "\nBye Bye!\n";
            return 0;
        }
    }
}