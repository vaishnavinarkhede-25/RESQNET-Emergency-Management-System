
#include <stdio.h>
#include "db_connect.h"

MYSQL *conn = NULL;

int connectDB()
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return 0;
    }

    if (mysql_real_connect(
        conn,
        "localhost",
        "root",
        "van@2505",
        "resqnet_db",
        3306,
        NULL,
        0) == NULL)
    {
        printf("Connection Failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        conn = NULL;
        return 0;
    }

    printf("Connected to MySQL successfully!\n");
    printf("Database: resqnet_db\n");

    return 1;
}

void closeDB()
{
    if (conn != NULL)
    {
        mysql_close(conn);
        conn = NULL;
        printf("MySQL connection closed.\n");
    }
}
