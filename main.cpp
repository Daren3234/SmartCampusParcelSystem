#include <iostream>
#include "Parcel1BST.h"
#include "Task4.h"
#include "Task5.h"

int main() {
    BST globalParcelTree;

    globalParcelTree.insert({"P1001", "R001", "Alice Smith", "SF Express", "Standard Parcel", "Campus Delivery", "Processing", "2023-11-01 10:00"});
    globalParcelTree.insert({"P1005", "R002", "Bob Johnson", "FedEx", "Fragile Parcel", "Special Handling", "Received", "2023-11-02 14:30"});

    int mainChoice = -1;

    while (mainChoice != 6) {
        std::cout << "\n=============================================================\n";
        std::cout << "SMART CAMPUS PARCEL COLLECTION AND DELIVERY MANAGEMENT SYSTEM\n";
        std::cout << "=============================================================\n";
        std::cout << "1. Task 1 - Parcel Intake, Sorting and Processing\n";
        std::cout << "2. Task 2 - Parcel Service and Collection Management\n";
        std::cout << "3. Task 3 - Collection Counter and Delivery Resource Management\n";
        std::cout << "4. Task 4 - Parcel Activity and Record Management\n";
        std::cout << "5. Task 5 - Parcel Category Organisation\n";
        std::cout << "6. Exit Program\n";
        std::cout << "-------------------------------------------------------------\n";
        std::cout << "Enter your choice: ";
        
        std::cin >> mainChoice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Error: Invalid input! Please enter a number from 1 to 6.\n";
            mainChoice = -1;
            continue;
        }


        switch (mainChoice) {
            case 1:
            case 2:
            case 3:
                std::cout << "\nTask " << mainChoice << " is in implement.... returning to main menu.\n";
                break;

            case 4: {
                std::cout << "\nLaunching Task 4...\n";
                Task4 task4Menu(globalParcelTree);
                task4Menu.run();
                break;
            }

            case 5: {

                std::cout << "\nLaunching Task 5...\n";
                Task5 task5Menu(globalParcelTree);
                task5Menu.run();
                break;
            }

            case 6:
                std::cout << "\nSystem shutting down. Goodbye!\n";
                break;

            default:
                std::cout << "\nError: Invalid choice! Please select a number between 1 and 6.\n";
        }
    }

    return 0;
}