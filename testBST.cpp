#include <iostream>
#include <string>
#include "Parcel1BST.h"

int main() {
    std::cout << "Create Test\n\n";

    std::cout << "[Test 1] Create BST and check empty root:\n";
    BST parcelTree;
    parcelTree.printInorder(); 

    std::cout << "[Test 2] Insert Parcel P1001:\n";
    Parcel p1 = {
        "P1001", "R001", "Alice", "SF Express", 
        "Standard Parcel", "Recipient Collection", "Processing", "2023-11-01 10:00"
    };
    Parcel p2 = {
        "P1005", "R002", "Bob", "FedEx", 
        "Fragile Parcel", "Campus Delivery", "Ready for Collection", "2023-11-02 14:30"
    };
    Parcel p3 = {
        "P1003", "R003", "Charlie", "DHL", 
        "Large Parcel", "Special Handling", "Received", "2023-11-03 09:15"
    };
    if (parcelTree.insert(p1)) {
        std::cout << "  -> Success: P1001 has been inserted.\n";
    } else {
        std::cout << "  -> Failure: P1001 insertion was rejected.\n";
    }

    std::cout << "[Test 3] Search for existing parcel P1001:\n";
    const Parcel* found = parcelTree.search("P1001");
    if (found != nullptr) {
        std::cout << "  -> Success: Found Parcel with ID=" << found->parcelID 
                  << ", Recipient=" << found->recipientName 
                  << ", Status=" << found->parcelStatus << "\n";
    } else {
        std::cout << "  -> Failure: Parcel with ID P1001 not found.\n";
    }

    std::cout << "[Test 4] Search for non-existent parcel P9999:\n";
    const Parcel* notFound = parcelTree.search("P9999");
    if (notFound == nullptr) {
        std::cout << "  -> Success: P9999 not found, correctly returning nullptr.\n";
    } else {
        std::cout << "  -> Failure: Unexpectedly found non-existent parcel P9999.\n";
    }

    std::cout << "[Test 5] Attempt to insert duplicate parcel P1001:\n";
    if (parcelTree.insert(p1)) {
        std::cout << "  -> Failure: Duplicate parcel insertion unexpectedly succeeded.\n";
    } else {
        std::cout << "  -> Success: Rejected duplicate insertion of P1001.\n";
    }

    std::cout << "[Test 6] Update Recipient Name:\n";
    if (parcelTree.updateRecipientName("P1001", "Alice Smith")) {
        std::cout << "  -> Success: Recipient name has been updated.\n";
        const Parcel* checkP1 = parcelTree.search("P1001");
        std::cout << "     Verify updated name: " << checkP1->recipientName << "\n";
    } else {
        std::cout << "  -> Failure: Update failed.\n";
    }

    std::cout << "[Test 7] Update Parcel Status:\n";
    if (parcelTree.updateParcelStatus("P1001", "Delivered")) {
        std::cout << "  -> Success: Parcel status has been updated.\n";
        const Parcel* checkP1 = parcelTree.search("P1001");
        std::cout << "     Verify updated status: " << checkP1->parcelStatus << "\n";
    } else {
        std::cout << "  -> Failure: Update failed.\n";
    }

    std::cout << "[Test 8] Inorder Traversal:\n";
    parcelTree.insert(p2);
    parcelTree.insert(p3);

    parcelTree.printInorder();

    std::cout << "[Test 9] Delete Parcel P1003:\n";
    if (parcelTree.remove("P1003")) {
        std::cout << "  -> Success: P1003 has been deleted.\n";
    } else {
        std::cout << "  -> Failure: Failed to delete P1003.\n";
    }

    std::cout << "Validation of tree structure after deletion:\n";
    parcelTree.printInorder();

    std::cout << "[Test 10] Delete Non-Existent Parcel P9999:\n";
    if (parcelTree.remove("P9999")) {
        std::cout << "  -> Really? Deleted a non-existent parcel?\n";
    } else {
        std::cout << "  -> Success: P9999 does not exist, correctly rejecting deletion.\n";
    }

    std::cout << "[Test 11] Attempt to update status of non-existent parcel P9999:\n";
    if (parcelTree.updateParcelStatus("P9999", "Delivered")) {
        std::cout << "  -> Failure: Unexpectedly updated status of non-existent parcel P9999. But how?\n";
    } else {
        std::cout << "  -> Success: P9999 does not exist, correctly rejecting update.\n";
    }

    std::cout << "[Test 12 & 13] Test Search and Delete on Empty Tree:\n";
    BST emptyTree;
    if (emptyTree.search("P1001") == nullptr) {
        std::cout << "  -> Test 12 Success: Search on empty tree returns nullptr.\n";
    } else {
        std::cout << "  -> Test 12 Failure: Search on empty tree failed.\n";
    }
    
    if (!emptyTree.remove("P1001")) {
        std::cout << "  -> Test 13 Success: Delete operation on empty tree correctly rejected.\n";
    } else {
        std::cout << "  -> Test 13 Failure: Delete operation on empty tree failed.\n";
    }
    std::cout << "Building test tree for deletion logic (Test 14-17)...\n";
    BST delTree;
    delTree.insert({"P5000", "R1", "N1", "C1", "Standard Parcel", "Special Handling", "Received", "2023-11-01"}); // Root
    delTree.insert({"P3000", "R2", "N2", "C2", "Standard Parcel", "Special Handling", "Received", "2023-11-01"}); // Left of P5000
    delTree.insert({"P7000", "R3", "N3", "C3", "Standard Parcel", "Special Handling", "Received", "2023-11-01"}); // Right of P5000
    delTree.insert({"P2000", "R4", "N4", "C4", "Standard Parcel", "Special Handling", "Received", "2023-11-01"}); // Left of P3000 (Leaf)
    delTree.insert({"P4000", "R5", "N5", "C5", "Standard Parcel", "Special Handling", "Received", "2023-11-01"}); // Right of P3000 (Leaf)
    delTree.insert({"P6000", "R6", "N6", "C6", "Standard Parcel", "Special Handling", "Received", "2023-11-01"}); // Left of P7000 (Leaf)
    delTree.insert({"P8000", "R7", "N7", "C7", "Standard Parcel", "Special Handling", "Received", "2023-11-01"}); // Right of P7000
    delTree.insert({"P9000", "R8", "N8", "C8", "Standard Parcel", "Special Handling", "Received", "2023-11-01"}); // Right of P8000 (Makes P8000 a One-Child Node)
    
    std::cout << "Initial test tree inorder traversal (should be P2000 -> P9000 order):\n";
    delTree.printInorder();

    std::cout << "[Test 14] Delete Leaf Node (Delete P2000):\n";
    if (delTree.remove("P2000")) {
        std::cout << "  -> Success: Leaf node P2000 has been deleted.\n";
    }
    delTree.printInorder();

    std::cout << "[Test 15] Delete One-Child Node (Delete P3000):\n";
    if (delTree.remove("P3000")) {
        std::cout << "  -> Success: Single-child node P3000 has been deleted (expected P4000 to take its place).\n";
    }
    delTree.printInorder();

    std::cout << "[Test 16] Delete Two-Children Node (Delete P7000):\n";
    if (delTree.remove("P7000")) {
        std::cout << "  -> Success: Two-child node P7000 has been deleted (expected the minimum node in its right subtree, P8000, to take its place).\n";
    }
    delTree.printInorder();

    std::cout << "[Test 17] Delete Root Node (Delete P5000):\n";
    if (delTree.remove("P5000")) {
        std::cout << "  -> Success: Root node P5000 has been deleted and the tree has been restructured.\n";
    }
    delTree.printInorder();


    std::cout << "All tests completed\n";
    return 0;
}