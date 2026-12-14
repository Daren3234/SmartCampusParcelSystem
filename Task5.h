#ifndef TASK5_H
#define TASK5_H

#include "Parcel1BST.h"

class Task5 {
private:
    BST& parcelTree; 
    void insertNewParcel();
    void searchParcel() const;
    void displayAllParcels() const;
    void updateParcelInformation();
    void deleteParcel();
    void printMenu() const;

public:
    Task5(BST& tree);
    void run();
};

#endif // TASK5_H