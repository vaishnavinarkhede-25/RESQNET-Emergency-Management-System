
#include <stdio.h>
#include "db_connect.h"
#include "emergency.h"
#include "resource.h"
#include "reports.h"

int main()
{
    int choice;

    // Connect to MySQL database
    if (!connectDB())
    {
        printf("Unable to start RESQNET!\n");
        return 1;
    }

    // Load existing records from database
    loadPendingEmergencies();
    loadResources();

    do
    {
        printf("\n========================================\n");
        printf("                 RESQNET\n");
        printf("       SMART EMERGENCY RESOURCE\n");
        printf("             ALLOCATION SYSTEM\n");
        printf("========================================\n");

        printf("\n1. Register Emergency\n");
        printf("2. Display Pending Emergencies\n");
        printf("3. Register Resources\n");
        printf("4. Display Available Resources\n");
        printf("5. Process Next Emergency\n");
        printf("6. Display Emergency Report\n");
        printf("7. Cancel Emergency\n");
        printf("8. Display Next 3 Emergencies\n");
        printf("9. Recently Processed Emergencies\n");
        printf("10. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice)
        {
            case 1:
                registerEmergency();
                break;

            case 2:
                displayPendingEmergencies();
                break;

            case 3:
                registerResource();
                break;

            case 4:
                displayResources();
                break;

            case 5:
                processNextEmergency();
                break;

            case 6:
                displayEmergencyReports();
                break;

            case 7:
                cancelEmergency();
                break;

            case 8:
                displayNextThreeEmergencies();
                break;

            case 9:
                displayRecentlyProcessed();
                break;

            case 10:
                printf("\nThank you for using RESQNET!\n");
                printf("Emergency Resource Allocation System Closed.\n");
                break;

            default:
                printf("\nInvalid Choice! Please select 1-10.\n");
        }

    } while (choice != 10);

    // Release allocated memory
    freeEmergencyList();
    freeResourceList();
    freeProcessedStack();

    // Close MySQL connection
    closeDB();

    return 0;
}
