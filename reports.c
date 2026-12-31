
#include <stdio.h>
#include <mysql.h>
#include "reports.h"
#include "db_connect.h"
#include <stdlib.h>

void displayEmergencyReports()
{
    char query[] =
        "SELECT report_id, request_id, person_name, "
        "emergency_type, priority, allocated_resource, processed_at "
        "FROM emergency_reports ORDER BY report_id ASC";

    if (mysql_query(conn, query))
    {
        printf("Error fetching reports: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row;

    if (result == NULL)
    {
        printf("Unable to retrieve reports.\n");
        return;
    }

    printf("\n========== EMERGENCY REPORT ==========\n");

    if (mysql_num_rows(result) == 0)
    {
        printf("No processed emergencies found!\n");
        mysql_free_result(result);
        return;
    }

    while ((row = mysql_fetch_row(result)))
    {
        printf("\nReport ID: %s\n", row[0]);
        printf("Request ID: %s\n", row[1]);
        printf("Person Name: %s\n", row[2]);
        printf("Emergency Type: %s\n", row[3]);

        switch (atoi(row[4]))
        {
            case 1: printf("Priority: CRITICAL\n"); break;
            case 2: printf("Priority: HIGH\n"); break;
            case 3: printf("Priority: MEDIUM\n"); break;
            case 4: printf("Priority: LOW\n"); break;
        }

        printf("Allocated Resource: %s\n", row[5]);
        printf("Processed At: %s\n", row[6]);
        printf("--------------------------------------\n");
    }

    mysql_free_result(result);
}
