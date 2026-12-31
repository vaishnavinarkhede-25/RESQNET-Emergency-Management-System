
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "resource.h"
#include "db_connect.h"

struct Resource *resourceHead = NULL;

// Insert resource into linked list
void insertResource(struct Resource *newNode)
{
    newNode->next = NULL;

    if (resourceHead == NULL)
    {
        resourceHead = newNode;
        return;
    }

    struct Resource *temp = resourceHead;

    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = newNode;
}

// Load resources from MySQL
void loadResources()
{
    char query[] = "SELECT resource_id, resource_name, available FROM resources";

    if (mysql_query(conn, query))
    {
        printf("Error loading resources: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row;

    if (result == NULL)
        return;

    while ((row = mysql_fetch_row(result)))
    {
        struct Resource *newNode =
            malloc(sizeof(struct Resource));

        if (newNode == NULL)
        {
            printf("Memory allocation failed!\n");
            break;
        }

        newNode->resource_id = atoi(row[0]);
        snprintf(newNode->resource_name, 50, "%s", row[1]);
        newNode->available = atoi(row[2]);
        newNode->next = NULL;

        insertResource(newNode);
    }

    mysql_free_result(result);
}

// Register a new resource
void registerResource()
{
    struct Resource *newNode =
        malloc(sizeof(struct Resource));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("\n========== REGISTER RESOURCE ==========\n");

    printf("Enter Resource ID: ");
    scanf("%d", &newNode->resource_id);
    getchar();

    printf("Enter Resource Name: ");
    fgets(newNode->resource_name, 50, stdin);

    newNode->resource_name[
        strcspn(newNode->resource_name, "\n")] = '\0';

    printf("\nAvailability:\n");
    printf("1. Available\n");
    printf("0. Not Available\n");

    printf("Enter Availability: ");
    scanf("%d", &newNode->available);
    getchar();

    if (newNode->resource_id <= 0 ||
        strlen(newNode->resource_name) == 0 ||
        (newNode->available != 0 && newNode->available != 1))
    {
        printf("Invalid input!\n");
        free(newNode);
        return;
    }

    char safeName[100];
    char query[250];

    mysql_real_escape_string(
        conn,
        safeName,
        newNode->resource_name,
        strlen(newNode->resource_name)
    );

    snprintf(query, sizeof(query),
        "INSERT INTO resources "
        "(resource_id, resource_name, available) "
        "VALUES (%d, '%s', %d)",
        newNode->resource_id,
        safeName,
        newNode->available
    );

    if (mysql_query(conn, query))
    {
        printf("Database Error: %s\n", mysql_error(conn));
        free(newNode);
        return;
    }

    insertResource(newNode);

    printf("\nResource Registered Successfully!\n");
}

// Display all resources
void displayResources()
{
    struct Resource *temp = resourceHead;

    printf("\n========== RESOURCE DETAILS ==========\n");

    if (temp == NULL)
    {
        printf("No resources registered!\n");
        return;
    }

    while (temp != NULL)
    {
        printf("\nResource ID: %d\n", temp->resource_id);
        printf("Resource Name: %s\n", temp->resource_name);

        if (temp->available == 1)
            printf("Availability: Available\n");
        else
            printf("Availability: Not Available\n");

        temp = temp->next;
    }
}

// Free resource linked list
void freeResourceList()
{
    struct Resource *temp;

    while (resourceHead != NULL)
    {
        temp = resourceHead;
        resourceHead = resourceHead->next;
        free(temp);
    }
}

#include <strings.h>

// Search for an available resource by name
struct Resource *findAvailableResource(const char *name)
{
    struct Resource *temp = resourceHead;

    while (temp != NULL)
    {
        if (temp->available == 1 &&
            strcasecmp(temp->resource_name, name) == 0)
        {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}
