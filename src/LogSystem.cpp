/* LogSystem.cpp */

#include "LogSystem.hpp"
#include "LogLineFilter.hpp"
#include <iostream>

void LogSystem::PrintMenu() {
    std::cout << "===== LogLineFilter =====" << std::endl;
    std::cout << "1. Set a new filename to read from" << std::endl;
    std::cout << "2. Print all warnings and errors" << std::endl;
    std::cout << "3. Print all events" << std::endl;
    std::cout << "4. Quit" << std::endl;
}

void LogSystem::Run() {
    LogLineFilter filter;
    int choice;
        
    do {
        PrintMenu();
        std::cin >> choice;
        switch(choice) {
            case 1: 
                filter.SetNewFilename();
                break;
                
            case 2:
                filter.PrintFiltered();
                break;

            case 3:
                filter.PrintAll();
                break;
            
            case 4:
                break;
            
            default:
                std::cout << "ERROR: Invalid entry " << std::endl;
                std::cin.ignore(256, '\n');
                std::cin.clear();
                break;
        }
    } while(choice != 4);
}