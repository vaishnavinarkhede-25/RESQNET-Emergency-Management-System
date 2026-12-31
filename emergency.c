
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "emergency.h"
#include "db_connect.h"
#include "resource.h"

struct Emergency *head = NULL;

// Stack for recently processed emergencies
struct ProcessedNode {
    int request_id;
    char person_name[50];
    char emergency_type[50];
    int priority;
    char allocated_resource[50];
    struct ProcessedNode *next;
};

struct ProcessedNode *top = NULL;

// Function prototypes
void pushProcessed(struct Emergency *e, const char *resource);

// Insert emergency according to priority
// FIFO is maintained for emergencies with equal priority
void insertEmergency(struct Emergency *newNode)
{
    if (head == NULL || newNode->priority < head->priority)
    {
        newNode->next = head;
        head = newNode;
        return;
    }

    struct Emergency *temp = head;

    while (temp->next != NULL &&
           temp->next->priority <= newNode->priority)
    {
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

// Load pending emergencies from MySQL
void loadPendingEmergencies()
{
    char query[] =
        "SELECT request_id, person_name, emergency_type, priority "
        "FROM emergencies WHERE status='Pending' "
        "ORDER BY priority ASC, created_at ASC";

    if (mysql_query(conn, query))
    {
        printf("Error loading emergencies: %s\n",
               mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row;

    if (result == NULL)
        return;

    while ((row = mysql_fetch_row(result)))
    {
        struct Emergency *newNode =
            malloc(sizeof(struct Emergency));

        if (newNode == NULL)
        {
            printf("Memory allocation failed!\n");
            break;
        }

        newNode->request_id = atoi(row[0]);
        strcpy(newNode->person_name, row[1]);
        strcpy(newNode->emergency_type, row[2]);
        newNode->priority = atoi(row[3]);
        newNode->next = NULL;

        insertEmergency(newNode);
    }

    mysql_free_result(result);
}

// Register a new emergency
void registerEmergency()
{
    struct Emergency *newNode =
        malloc(sizeof(struct Emergency));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("\n========== REGISTER EMERGENCY ==========\n");

    printf("Enter Request ID: ");
    scanf("%d", &newNode->request_id);
    getchar();

    printf("Enter Person Name: ");
    fgets(newNode->person_name, 50, stdin);
    newNode->person_name[strcspn(newNode->person_name, "\n")] = '\0';

    printf("Enter Emergency Type: ");
    fgets(newNode->emergency_type, 50, stdin);
    newNode->emergency_type[strcspn(newNode->emergency_type, "\n")] = '\0';

    printf("\nSelect Priority:\n");
    printf("1. Critical\n");
    printf("2. High\n");
    printf("3. Medium\n");
    printf("4. Low\n");

    printf("Enter Priority: ");
    scanf("%d", &newNode->priority);
    getchar();

    if (newNode->priority < 1 || newNode->priority > 4 ||
        strlen(newNode->person_name) == 0 ||
        strlen(newNode->emergency_type) == 0)
    {
        printf("Invalid input!\n");
        free(newNode);
        return;
    }

    char safeName[100];
    char safeType[100];
    char query[300];

    mysql_real_escape_string(
        conn, safeName, newNode->person_name,
        strlen(newNode->person_name));

    mysql_real_escape_string(
        conn, safeType, newNode->emergency_type,
        strlen(newNode->emergency_type));

    snprintf(query, sizeof(query),
        "INSERT INTO emergencies "
        "(request_id, person_name, emergency_type, priority, status) "
        "VALUES (%d, '%s', '%s', %d, 'Pending')",
        newNode->request_id, safeName, safeType,
        newNode->priority);

    if (mysql_query(conn, query))
    {
        printf("Database Error: %s\n", mysql_error(conn));
        free(newNode);
        return;
    }

    newNode->next = NULL;
    insertEmergency(newNode);

    printf("\nEmergency Registered Successfully!\n");
}

// Display pending emergencies
void displayPendingEmergencies()
{
    struct Emergency *temp = head;

    printf("\n========== PENDING EMERGENCIES ==========\n");

    if (temp == NULL)
    {
        printf("No pending emergencies found!\n");
        return;
    }

    while (temp != NULL)
    {
        printf("\nRequest ID: %d\n", temp->request_id);
        printf("Person Name: %s\n", temp->person_name);
        printf("Emergency Type: %s\n", temp->emergency_type);

        switch (temp->priority)
        {
            case 1: printf("Priority: CRITICAL\n"); break;
            case 2: printf("Priority: HIGH\n"); break;
            case 3: printf("Priority: MEDIUM\n"); break;
            case 4: printf("Priority: LOW\n"); break;
        }

        temp = temp->next;
    }
}

// Push processed emergency onto stack
void pushProcessed(struct Emergency *e, const char *resource)
{
    struct ProcessedNode *newNode =
        malloc(sizeof(struct ProcessedNode));

    if (newNode == NULL)
    {
        printf("Memory allocation failed for processed stack!\n");
        return;
    }

    newNode->request_id = e->request_id;

    strcpy(newNode->person_name, e->person_name);
    strcpy(newNode->emergency_type, e->emergency_type);
    strcpy(newNode->allocated_resource, resource);

    newNode->priority = e->priority;

    newNode->next = top;
    top = newNode;
}

// Process next emergency
void processNextEmergency()
{
    if (head == NULL)
    {
        printf("\nNo pending emergencies to process!\n");
        return;
    }

    struct Emergency *current = head;
    struct Resource *allocated = NULL;

    char requiredResource[50];

    // Determine required resource
    if (strcasecmp(current->emergency_type, "Accident") == 0 ||
        strcasecmp(current->emergency_type, "Medical Help") == 0)
    {
        strcpy(requiredResource, "Ambulance");
    }
    else if (strcasecmp(current->emergency_type, "Fire Emergency") == 0)
    {
        strcpy(requiredResource, "Fire Engine");
    }
    else if (strcasecmp(current->emergency_type, "Rescue Request") == 0)
    {
        strcpy(requiredResource, "Rescue Team");
    }
    else if (strcasecmp(current->emergency_type, "Food Supply") == 0)
    {
        strcpy(requiredResource, "Food Kit");
    }
    else
    {
        printf("\nNo resource compatibility rule found!\n");
        return;
    }

    // Search for available resource
    allocated = findAvailableResource(requiredResource);

    if (allocated == NULL)
    {
        printf("\nNo available %s found!\n", requiredResource);
        printf("Emergency remains pending.\n");
        return;
    }

    // Begin database transaction
    if (mysql_query(conn, "START TRANSACTION"))
    {
        printf("Database Error: %s\n", mysql_error(conn));
        return;
    }

    char query[500];

    // Mark resource unavailable
    snprintf(query, sizeof(query),
        "UPDATE resources SET available=0 "
        "WHERE resource_id=%d AND available=1",
        allocated->resource_id);

    if (mysql_query(conn, query) ||
        mysql_affected_rows(conn) != 1)
    {
        printf("Resource update failed!\n");
        mysql_query(conn, "ROLLBACK");
        return;
    }

    // Mark emergency processed
    snprintf(query, sizeof(query),
        "UPDATE emergencies SET status='Processed' "
        "WHERE request_id=%d AND status='Pending'",
        current->request_id);

    if (mysql_query(conn, query) ||
        mysql_affected_rows(conn) != 1)
    {
        printf("Emergency update failed!\n");
        mysql_query(conn, "ROLLBACK");
        return;
    }

    // Save allocation in emergency report
    snprintf(query, sizeof(query),
        "INSERT INTO emergency_reports "
        "(request_id, resource_id, person_name, emergency_type, "
        "priority, allocated_resource) "
        "SELECT e.request_id, r.resource_id, e.person_name, "
        "e.emergency_type, e.priority, r.resource_name "
        "FROM emergencies e, resources r "
        "WHERE e.request_id=%d AND r.resource_id=%d",
        current->request_id, allocated->resource_id);

    if (mysql_query(conn, query))
    {
        printf("Report insertion failed: %s\n", mysql_error(conn));
        mysql_query(conn, "ROLLBACK");
        return;
    }

    // Commit all database changes
    if (mysql_query(conn, "COMMIT"))
    {
        printf("Transaction commit failed: %s\n", mysql_error(conn));
        mysql_query(conn, "ROLLBACK");
        return;
    }

    // Update linked lists after successful database operations
    head = current->next;
    allocated->available = 0;

    printf("\n====================================\n");
    printf("       EMERGENCY PROCESSING\n");
    printf("====================================\n");

    printf("Request ID: %d\n", current->request_id);
    printf("Person: %s\n", current->person_name);
    printf("Emergency: %s\n", current->emergency_type);

    switch (current->priority)
    {
        case 1: printf("Priority: CRITICAL\n"); break;
        case 2: printf("Priority: HIGH\n"); break;
        case 3: printf("Priority: MEDIUM\n"); break;
        case 4: printf("Priority: LOW\n"); break;
    }

    printf("Allocated Resource: %s\n", allocated->resource_name);

    printf("\nEmergency Processed Successfully!\n");
    printf("====================================\n");

    // Store in stack before freeing emergency node
    pushProcessed(current, allocated->resource_name);

    free(current);
}

// Cancel emergency
void cancelEmergency()
{
    int id;

    printf("\n========== CANCEL EMERGENCY ==========\n");
    printf("Enter Request ID to cancel: ");
    scanf("%d", &id);

    struct Emergency *temp = head;
    struct Emergency *prev = NULL;

    // Search emergency in linked list
    while (temp != NULL && temp->request_id != id)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("\nEmergency not found in pending list!\n");
        return;
    }

    char query[200];

    snprintf(query, sizeof(query),
        "UPDATE emergencies SET status='Cancelled' "
        "WHERE request_id=%d AND status='Pending'", id);

    if (mysql_query(conn, query))
    {
        printf("Database Error: %s\n", mysql_error(conn));
        return;
    }

    if (mysql_affected_rows(conn) != 1)
    {
        printf("Emergency could not be cancelled!\n");
        return;
    }

    // Delete node from linked list
    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    printf("\nEmergency Cancelled Successfully!\n");
}

// Display next three emergencies
void displayNextThreeEmergencies()
{
    struct Emergency *temp = head;
    int count = 0;

    printf("\n========== NEXT 3 EMERGENCIES ==========\n");

    if (temp == NULL)
    {
        printf("No pending emergencies!\n");
        return;
    }

    while (temp != NULL && count < 3)
    {
        printf("\nRequest ID: %d", temp->request_id);
        printf("\nPerson Name: %s", temp->person_name);
        printf("\nEmergency Type: %s", temp->emergency_type);

        if (temp->priority == 1)
            printf("\nPriority: Critical");
        else if (temp->priority == 2)
            printf("\nPriority: High");
        else if (temp->priority == 3)
            printf("\nPriority: Medium");
        else
            printf("\nPriority: Low");

        printf("\n----------------------------------");

        temp = temp->next;
        count++;
    }
}

// Display recently processed emergencies
void displayRecentlyProcessed()
{
    struct ProcessedNode *temp = top;

    printf("\n====== RECENTLY PROCESSED EMERGENCIES ======\n");

    if (temp == NULL)
    {
        printf("No emergencies processed yet!\n");
        return;
    }

    while (temp != NULL)
    {
        printf("\nRequest ID: %d", temp->request_id);
        printf("\nPerson Name: %s", temp->person_name);
        printf("\nEmergency Type: %s", temp->emergency_type);
        printf("\nPriority: %d", temp->priority);
        printf("\nAllocated Resource: %s",
               temp->allocated_resource);

        printf("\n--------------------------------------");

        temp = temp->next;
    }
}

// Free pending emergency linked list
void freeEmergencyList()
{
    struct Emergency *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Free recently processed stack
void freeProcessedStack()
{
    struct ProcessedNode *temp;

    while (top != NULL)
    {
        temp = top;
        top = top->next;
        free(temp);
    }
}
