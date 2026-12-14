#include "Task5.h"
#include <iostream>

Task5::Task5(BST& tree) : parcelTree(tree) {
}

void Task5::printMenu() const {
    std::cout << "PARCEL ORGANISATION SYSTEM\n";
    std::cout << "1. Insert New Parcel\n";
    std::cout << "2. Search Parcel\n";
    std::cout << "3. Display All Parcels\n";
    std::cout << "4. Update Parcel Information\n";
    std::cout << "5. Delete Parcel\n";
    std::cout << "0. Return to Main Menu\n";
    std::cout << "\n";
    std::cout << "Enter your choice: ";
}
void Task5::run() {
    int choice = -1;

    while (choice != 0) {
        printMenu();
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            choice = -1;
        }

        switch (choice) {
            case 1:
                insertNewParcel();
                break;
            case 2:
                searchParcel();
                break;
            case 3:
                displayAllParcels();
                break;
            case 4:
                updateParcelInformation();
                break;
            case 5:
                deleteParcel();
                break;
            case 0:
                std::cout << "Returning to Main Menu...\n";
                break;
            default:
                std::cout << "Invalid choice! Please try again.\n";
        }
    }
}

void Task5::insertNewParcel() {
    Parcel newParcel;
    
    std::cout << "\n--- Insert New Parcel ---\n";
    std::cin.ignore(10000, '\n'); 
    while (true) {
        std::cout << "Enter Parcel ID: ";
        std::getline(std::cin, newParcel.parcelID);
        if (!newParcel.parcelID.empty() && newParcel.parcelID.find_first_not_of(" \t") != std::string::npos) break;
        std::cout << "  -> Error: Parcel ID cannot be empty or just spaces.\n";
    }

    while (true) {
        std::cout << "Enter Recipient ID: ";
        std::getline(std::cin, newParcel.recipientID);
        if (!newParcel.recipientID.empty() && newParcel.recipientID.find_first_not_of(" \t") != std::string::npos) break;
        std::cout << "  -> Error: Recipient ID cannot be empty or just spaces.\n";
    }

    while (true) {
        std::cout << "Enter Recipient Name: ";
        std::getline(std::cin, newParcel.recipientName);
        if (!newParcel.recipientName.empty() && newParcel.recipientName.find_first_not_of(" \t") != std::string::npos) break;
        std::cout << "  -> Error: Recipient Name cannot be empty or just spaces.\n";
    }

    while (true) {
        std::cout << "Enter Delivery Company: ";
        std::getline(std::cin, newParcel.deliveryCompany);
        if (!newParcel.deliveryCompany.empty() && newParcel.deliveryCompany.find_first_not_of(" \t") != std::string::npos) break;
        std::cout << "  -> Error: Delivery Company cannot be empty or just spaces.\n";
    }

    while (true) {
        std::cout << "Enter Parcel Type (Standard Parcel/Large Parcel/Fragile Parcel/Document/Special-Handling Parcel): ";
        std::getline(std::cin, newParcel.parcelType);
        if (newParcel.parcelType == "Standard Parcel" || 
            newParcel.parcelType == "Large Parcel" || 
            newParcel.parcelType == "Fragile Parcel" || 
            newParcel.parcelType == "Document" || 
            newParcel.parcelType == "Special-Handling Parcel") {
            break;
        }
        std::cout << "  -> Error: Invalid Type. Please enter exactly as shown.\n";
    }

    while (true) {
        std::cout << "Enter Service Type (Recipient Collection/Campus Delivery/Special Handling/Return to Sender/Re-delivery): ";
        std::getline(std::cin, newParcel.serviceType);
        if (newParcel.serviceType == "Recipient Collection" || 
            newParcel.serviceType == "Campus Delivery" || 
            newParcel.serviceType == "Special Handling" || 
            newParcel.serviceType == "Return to Sender" || 
            newParcel.serviceType == "Re-delivery") {
            break;
        }
        std::cout << "  -> Error: Invalid Service Type. Please enter exactly as shown.\n";
    }

    while (true) {
        std::cout << "Enter Parcel Status (Received/Pending/Processing/Ready for Collection/Out for Delivery/Collected/Returned/Missing/Cancelled): ";
        std::getline(std::cin, newParcel.parcelStatus);
        if (newParcel.parcelStatus == "Received" || newParcel.parcelStatus == "Pending" || 
            newParcel.parcelStatus == "Processing" || newParcel.parcelStatus == "Ready for Collection" || 
            newParcel.parcelStatus == "Out for Delivery" || newParcel.parcelStatus == "Collected" || 
            newParcel.parcelStatus == "Returned" || newParcel.parcelStatus == "Missing" || 
            newParcel.parcelStatus == "Cancelled") {
            break;
        }
        std::cout << "  -> Error: Invalid Status. Please enter exactly as shown.\n";
    }
    while (true) {
        std::cout << "Enter Arrival Date & Time (Format: YYYY-MM-DD HH:MM, e.g., 2023-11-01 10:30): ";
        std::getline(std::cin, newParcel.arrivalDateTime);

        if (newParcel.arrivalDateTime.length() == 16 && 
            newParcel.arrivalDateTime[4] == '-' && 
            newParcel.arrivalDateTime[7] == '-' && 
            newParcel.arrivalDateTime[10] == ' ' && 
            newParcel.arrivalDateTime[13] == ':') {
            break;
        }
        std::cout << "  -> Error: Invalid Date/Time format. Please follow YYYY-MM-DD HH:MM.\n";
    }

    if (parcelTree.insert(newParcel)) {
        std::cout << "\nSuccess: Parcel " << newParcel.parcelID << " inserted successfully!\n";
    } else {
        std::cout << "\nError: Duplicate Parcel ID! Parcel " << newParcel.parcelID << " already exists in the system.\n";
    }
}

void Task5::searchParcel() const {
    std::string searchID;
    std::cout << "\n--- Search Parcel ---\n";
    std::cout << "Enter Parcel ID to search: ";
    std::cin >> searchID;
    const Parcel* foundParcel = parcelTree.search(searchID);

    if (foundParcel != nullptr) {
        std::cout << "\nParcel Found!\n";
        std::cout << "Parcel ID      : " << foundParcel->parcelID << "\n";
        std::cout << "Recipient ID   : " << foundParcel->recipientID << "\n";
        std::cout << "Recipient Name : " << foundParcel->recipientName << "\n";
        std::cout << "Company        : " << foundParcel->deliveryCompany << "\n";
        std::cout << "Type           : " << foundParcel->parcelType << "\n";
        std::cout << "Service Type   : " << foundParcel->serviceType << "\n";
        std::cout << "Status         : " << foundParcel->parcelStatus << "\n";
        std::cout << "Arrival Time   : " << foundParcel->arrivalDateTime << "\n";
    } else {
        std::cout << "\nError: Parcel ID " << searchID << " not found.\n";
    }
}

void Task5::displayAllParcels() const {
    std::cout << "\n--- Display All Parcels ---\n";
    parcelTree.printInorder();
}

void Task5::updateParcelInformation() {
    std::string updateID;
    std::cout << "\n--- Update Parcel Information ---\n";
    std::cout << "Enter Parcel ID to update: ";
    std::cin >> updateID;

    if (parcelTree.search(updateID) == nullptr) {
        std::cout << "\nError: Parcel ID " << updateID << " not found. Cannot update.\n";
        return; 
    }

    std::cout << "\nParcel found. What would you like to update?\n";
    std::cout << "1. Update Recipient Name\n";
    std::cout << "2. Update Parcel Status\n";
    std::cout << "0. Cancel Update\n";
    std::cout << "Enter choice: ";
    
    int subChoice;
    std::cin >> subChoice;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Error: Invalid input (non-numeric). Update cancelled.\n";
        return;
    }
    std::cin.ignore(10000, '\n');

    if (subChoice != 1 && subChoice != 2 && subChoice != 0) {
        std::cout << "Error: Invalid choice. Update cancelled.\n";
        return;
    }

    if (subChoice == 1) {
        std::string newName;
        while (true) {
            std::cout << "Enter new Recipient Name: ";
            std::getline(std::cin, newName);

            if (!newName.empty() && newName.find_first_not_of(" \t") != std::string::npos) {
                break;
            }
            std::cout << "  -> Error: Recipient Name cannot be empty or consist only of spaces.\n";
        }

        if (parcelTree.updateRecipientName(updateID, newName)) {
            std::cout << "Success: Recipient Name updated to '" << newName << "'.\n";
        }
    } 
    else if (subChoice == 2) {
        std::string newStatus;
        while (true) {
            std::cout << "Enter new Parcel Status (Received/Pending/Processing/Ready for Collection/Out for Delivery/Collected/Returned/Missing/Cancelled): ";
            std::getline(std::cin, newStatus);

            if (newStatus == "Received" || newStatus == "Pending" || 
                newStatus == "Processing" || newStatus == "Ready for Collection" || 
                newStatus == "Out for Delivery" || newStatus == "Collected" || 
                newStatus == "Returned" || newStatus == "Missing" || 
                newStatus == "Cancelled") {
                break;
            }
            std::cout << "  -> Error: Invalid Status. Please enter exactly as shown.\n";
        }
        if (parcelTree.updateParcelStatus(updateID, newStatus)) {
            std::cout << "Success: Parcel Status updated to '" << newStatus << "'.\n";
        }
    } 
    else if (subChoice == 0) {
        std::cout << "Update cancelled by user.\n";
    } 
}

void Task5::deleteParcel() {
    std::string deleteID;
    std::cout << "\n--- Delete Parcel ---\n";
    std::cout << "Enter Parcel ID to delete: ";
    std::cin >> deleteID;
    if (parcelTree.remove(deleteID)) {
        std::cout << "\nSuccess: Parcel " << deleteID << " has been deleted.\n";
    } else {
        std::cout << "\nError: Parcel ID " << deleteID << " not found. Deletion failed.\n";
    }
}