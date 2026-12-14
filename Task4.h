#ifndef TASK4_H
#define TASK4_H

#include <string>
#include "Parcel1BST.h"

struct Activity {
    std::string activityID;
    std::string parcelID; 
    std::string requestID;
    std::string activityType;
    std::string dateTime;
    std::string previousStatus;
    std::string newStatus;
    std::string staffID;
    bool isReversed;
};

class Task4 {
private:
    BST& parcelTree;

    struct ActivityNode {
        Activity data;
        ActivityNode* left;
        ActivityNode* right;
        ActivityNode(Activity a) : data(a), left(nullptr), right(nullptr) {}
    };

    struct StackNode {
        Activity data;
        StackNode* next;
        StackNode(Activity a) : data(a), next(nullptr) {}
    };

    ActivityNode* activityRoot;
    StackNode* undoTop;

    ActivityNode* insertActivity(ActivityNode* root, const Activity& activity);
    ActivityNode* searchActivity(ActivityNode* root, const std::string& activityID) const;
    void displayActivities(ActivityNode* root) const;
    void push(const Activity& activity);
    void pop();
    void deleteActivityTree(ActivityNode* root);
    void deleteStack();

    void registerParcel();
    void recordActivity();
    void searchParcel() const;
    void searchActivity() const;
    void displayParcels() const;
    void displayActivityHistory() const;
    void undoActivity();

public:
    Task4(BST& globalTree);
    ~Task4();
    void run();
};

#endif // TASK4_H