#include "Parcel1BST.h"
#include <iostream>

BST::~BST() {
    destroyTree(root);
}

void BST::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

bool BST::insert(const Parcel& newParcel) {
    bool success = false;
    root = insertHelper(root, newParcel, success);
    return success;
}

BST::Node* BST::insertHelper(Node* node, const Parcel& newParcel, bool& success) {
    if (node == nullptr) {
        success = true;
        return new Node(newParcel);
    }
    
    if (newParcel.parcelID < node->parcelRecord.parcelID) {
        node->left = insertHelper(node->left, newParcel, success);
    } else if (newParcel.parcelID > node->parcelRecord.parcelID) {
        node->right = insertHelper(node->right, newParcel, success);
    } else {
        success = false; 
    }
    return node;
}

bool BST::remove(const std::string& parcelID) {
    bool success = false;
    root = removeHelper(root, parcelID, success);
    return success;
}

BST::Node* BST::findMin(Node* node) const {
    while (node && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

BST::Node* BST::removeHelper(Node* node, const std::string& parcelID, bool& success) {
    if (node == nullptr) {
        success = false;
        return nullptr;
    }

    if (parcelID < node->parcelRecord.parcelID) {
        node->left = removeHelper(node->left, parcelID, success);
    } else if (parcelID > node->parcelRecord.parcelID) {
        node->right = removeHelper(node->right, parcelID, success);
    } else {
        success = true; 
        
        if (node->left == nullptr) {
            Node* temp = node->right;
            delete node;
            return temp;
        } else if (node->right == nullptr) {
            Node* temp = node->left;
            delete node;
            return temp;
        }
        
        Node* temp = findMin(node->right);
        node->parcelRecord = temp->parcelRecord;
        node->right = removeHelper(node->right, temp->parcelRecord.parcelID, success);
    }
    return node;
}

BST::Node* BST::searchHelper(Node* node, const std::string& parcelID) const {
    if (node == nullptr || node->parcelRecord.parcelID == parcelID) {
        return node;
    }
    
    if (parcelID < node->parcelRecord.parcelID) {
        return searchHelper(node->left, parcelID);
    } else {
        return searchHelper(node->right, parcelID);
    }
}

const Parcel* BST::search(const std::string& parcelID) const {
    Node* resultNode = searchHelper(root, parcelID);
    if (resultNode != nullptr) {
        return &(resultNode->parcelRecord);
    }
    return nullptr;
}

bool BST::updateRecipientName(const std::string& parcelID, const std::string& newName) {
    Node* targetNode = searchHelper(root, parcelID);
    if (targetNode != nullptr) {
        targetNode->parcelRecord.recipientName = newName;
        return true;
    }
    return false;
}

bool BST::updateParcelStatus(const std::string& parcelID, const std::string& newStatus) {
    Node* targetNode = searchHelper(root, parcelID);
    if (targetNode != nullptr) {
        targetNode->parcelRecord.parcelStatus = newStatus;
        return true;
    }
    return false;
}

void BST::printInorder() const {
    if (root == nullptr) {
        std::cout << "BST is empty. No parcels to display.\n";
        return;
    }
    std::cout << "\n--- All Parcel Records (Sorted by ID) ---\n";
    inorderHelper(root);
}

void BST::inorderHelper(Node* node) const {
    if (node != nullptr) {

        inorderHelper(node->left);

        std::cout << "Parcel ID      : " << node->parcelRecord.parcelID << "\n";
        std::cout << "Recipient ID   : " << node->parcelRecord.recipientID << "\n";
        std::cout << "Recipient Name : " << node->parcelRecord.recipientName << "\n";
        std::cout << "Company        : " << node->parcelRecord.deliveryCompany << "\n";
        std::cout << "Type       : " << node->parcelRecord.parcelType << "\n";
        std::cout << "Service Type   : " << node->parcelRecord.serviceType << "\n";
        std::cout << "Status         : " << node->parcelRecord.parcelStatus << "\n";
        std::cout << "Arrival Time   : " << node->parcelRecord.arrivalDateTime << "\n";
        std::cout << "------------------------------------\n";

        inorderHelper(node->right);
    }
}