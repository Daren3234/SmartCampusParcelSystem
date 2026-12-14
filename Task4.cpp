#include "Task4.h"
#include <iostream>

using namespace std;

Task4::Task4(BST& globalTree) : parcelTree(globalTree), activityRoot(nullptr), undoTop(nullptr) {}

Task4::~Task4() {
    deleteActivityTree(activityRoot);
    deleteStack();
}

void Task4::deleteActivityTree(ActivityNode* root) {
    if (root == nullptr) return;
    deleteActivityTree(root->left);
    deleteActivityTree(root->right);
    delete root;
}

void Task4::deleteStack() {
    while (undoTop != nullptr) {
        pop();
    }
}

Task4::ActivityNode* Task4::insertActivity(ActivityNode* root, const Activity& activity) {
    if (root == nullptr) {
        return new ActivityNode(activity);
    }
    if (activity.activityID < root->data.activityID)
        root->left = insertActivity(root->left, activity);
    else if (activity.activityID > root->data.activityID)
        root->right = insertActivity(root->right, activity);
    return root;
}

Task4::ActivityNode* Task4::searchActivity(ActivityNode* root, const string& activityID) const {
    if (root == nullptr || root->data.activityID == activityID)
        return root;
    if (activityID < root->data.activityID)
        return searchActivity(root->left, activityID);
    return searchActivity(root->right, activityID);
}

void Task4::push(const Activity& activity) {
    StackNode* newNode = new StackNode(activity);
    newNode->next = undoTop;
    undoTop = newNode;
}

void Task4::pop() {
    if (undoTop == nullptr) return;
    StackNode* temp = undoTop;
    undoTop = undoTop->next;
    delete temp;
}

void Task4::run() {
    int choice = -1;
    do {
        cout << "\n===== PARCEL ACTIVITY MANAGEMENT (Task 4) =====";
        cout << "\n1. Register Parcel";
        cout << "\n2. Record Activity";
        cout << "\n3. Search Parcel";
        cout << "\n4. Search Activity";
        cout << "\n5. Display Parcels";
        cout << "\n6. Display Activity History";
        cout << "\n7. Undo Activity";
        cout << "\n0. Return to Main Menu";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        switch(choice) {
            case 1: registerParcel(); break;
            case 2: recordActivity(); break;
            case 3: searchParcel(); break;
            case 4: searchActivity(); break;
            case 5: displayParcels(); break;
            case 6: displayActivityHistory(); break;
            case 7: undoActivity(); break;
            case 0: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);
}

void Task4::registerParcel() {
    Parcel parcel;
    cout << "\n--- Register Parcel ---\n";
    cout << "Parcel ID: ";
    getline(cin, parcel.parcelID);

    if (parcelTree.search(parcel.parcelID) != nullptr) {
        cout << "Error: Parcel already exists in the global system.\n";
        return;
    }

    cout << "Recipient ID: "; getline(cin, parcel.recipientID);
    cout << "Recipient Name: "; getline(cin, parcel.recipientName);
    cout << "Delivery Company: "; getline(cin, parcel.deliveryCompany);
    cout << "Parcel Type: "; getline(cin, parcel.parcelType);
    cout << "Service Type: "; getline(cin, parcel.serviceType);
    cout << "Parcel Status: "; getline(cin, parcel.parcelStatus);
    cout << "Arrival Date & Time (YYYY-MM-DD HH:MM): "; getline(cin, parcel.arrivalDateTime);

    if (parcelTree.insert(parcel)) {
        cout << "\nParcel registered successfully in the global system.\n";
    }
}

void Task4::recordActivity() {
    Activity activity;
    cout << "\n--- Record Activity ---\n";
    cout << "Activity ID: ";
    getline(cin, activity.activityID);

    if (searchActivity(activityRoot, activity.activityID) != nullptr) {
        cout << "Error: Activity ID already exists.\n";
        return;
    }

    cout << "Parcel ID: ";
    getline(cin, activity.parcelID);

    const Parcel* foundParcel = parcelTree.search(activity.parcelID);
    if (foundParcel == nullptr) {
        cout << "Error: Parcel not found in the global system.\n";
        return;
    }

    cout << "Request ID: "; getline(cin, activity.requestID);
    cout << "Activity Type: "; getline(cin, activity.activityType);
    cout << "Date and Time: "; getline(cin, activity.dateTime);
    cout << "Previous Status: "; getline(cin, activity.previousStatus);

    if (activity.previousStatus != foundParcel->parcelStatus) {
        cout << "Error: Previous status does not match current parcel status (" << foundParcel->parcelStatus << ").\n";
        return;
    }

    cout << "New Status: "; getline(cin, activity.newStatus);
    cout << "Staff ID: "; getline(cin, activity.staffID);
    activity.isReversed = false;

    if (parcelTree.updateParcelStatus(activity.parcelID, activity.newStatus)) {
        activityRoot = insertActivity(activityRoot, activity);
        push(activity);
        cout << "\nActivity recorded successfully and Parcel Status updated.\n";
    }
}

void Task4::undoActivity() {
    if (undoTop == nullptr) {
        cout << "\nNo activity available to undo.\n";
        return;
    }

    Activity activity = undoTop->data;
    ActivityNode* actNode = searchActivity(activityRoot, activity.activityID);
    const Parcel* parNode = parcelTree.search(activity.parcelID);

    if (actNode == nullptr || parNode == nullptr) {
        cout << "\nRecord not found.\n";
        return;
    }

    if (actNode->data.isReversed) {
        cout << "\nActivity already reversed.\n";
        return;
    }

    if (parNode->parcelStatus != activity.newStatus) {
        cout << "\nActivity cannot be reversed (Current status changed by another process).\n";
        return;
    }

    parcelTree.updateParcelStatus(activity.parcelID, activity.previousStatus);
    actNode->data.isReversed = true;
    pop();

    cout << "\nActivity reversed successfully. Parcel status reverted to " << activity.previousStatus << ".\n";
}

void Task4::searchParcel() const {
    string searchID;
    cout << "Enter Parcel ID: ";
    getline(cin, searchID);
    const Parcel* p = parcelTree.search(searchID);
    if (p != nullptr) {
        cout << "\nParcel ID: " << p->parcelID << "\nRecipient: " << p->recipientName << "\nStatus: " << p->parcelStatus << "\n";
    } else {
        cout << "Parcel not found.\n";
    }
}

void Task4::displayParcels() const {
    parcelTree.printInorder();
}

void Task4::searchActivity() const {
    string searchID;
    cout << "Enter Activity ID: ";
    getline(cin, searchID);
    ActivityNode* result = searchActivity(activityRoot, searchID);
    if (result != nullptr) {
        cout << "\nActivity ID: " << result->data.activityID << "\nParcel ID: " << result->data.parcelID 
             << "\nStatus Changed: " << result->data.previousStatus << " -> " << result->data.newStatus 
             << "\nReversed: " << (result->data.isReversed ? "Yes" : "No") << "\n";
    } else {
        cout << "Activity not found.\n";
    }
}

void Task4::displayActivityHistory() const {
    displayActivities(activityRoot);
}

void Task4::displayActivities(ActivityNode* root) const {
    if (root == nullptr) return;
    displayActivities(root->left);
    cout << "\nActivity ID: " << root->data.activityID << " | Parcel: " << root->data.parcelID 
         << " | " << root->data.previousStatus << " -> " << root->data.newStatus 
         << " | Reversed: " << (root->data.isReversed ? "Yes" : "No");
    displayActivities(root->right);
}