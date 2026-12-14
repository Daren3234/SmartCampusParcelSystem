#ifndef PARCEL1BST_H
#define PARCEL1BST_H
#include <string>
#include "Parcel.h"

class BST {
private:
    struct Node {
        Parcel parcelRecord; 
        Node* left;
        Node* right;
        
        Node(const Parcel& p) : parcelRecord(p), left(nullptr), right(nullptr) {}
    };

    Node* root;
    Node* insertHelper(Node* node, const Parcel& newParcel, bool& success);
    Node* removeHelper(Node* node, const std::string& parcelID, bool& success);
    Node* searchHelper(Node* node, const std::string& parcelID) const;
    Node* findMin(Node* node) const;
    void destroyTree(Node* node);
    void inorderHelper(Node* node) const;

public:
    BST() : root(nullptr) {}
    ~BST();

    bool insert(const Parcel& newParcel);
    bool remove(const std::string& parcelID);
    
    const Parcel* search(const std::string& parcelID) const;

    bool updateRecipientName(const std::string& parcelID, const std::string& newName);
    bool updateParcelStatus(const std::string& parcelID, const std::string& newStatus);

    void printInorder() const; 

};

#endif