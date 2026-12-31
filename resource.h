
#ifndef RESOURCE_H
#define RESOURCE_H

struct Resource
{
    int resource_id;
    char resource_name[50];
    int available;
    struct Resource *next;
};

void loadResources();
void registerResource();
void displayResources();
void freeResourceList();
struct Resource *findAvailableResource(const char *name);
#endif
