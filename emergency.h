
#ifndef EMERGENCY_H
#define EMERGENCY_H

// Emergency structure
struct Emergency
{
    int request_id;
    char person_name[50];
    char emergency_type[50];
    int priority;
    struct Emergency *next;
};

// Emergency management functions
void insertEmergency(struct Emergency *newNode);
void loadPendingEmergencies();
void registerEmergency();
void displayPendingEmergencies();
void processNextEmergency();
void freeEmergencyList();

// Bonus features
void cancelEmergency();
void displayNextThreeEmergencies();
void displayRecentlyProcessed();
void freeProcessedStack();

#endif
