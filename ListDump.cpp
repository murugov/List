#include "list.h"


void ListDump(list_t *list, const char */*file*/, const char */*func*/, size_t /*line*/)
{
    if (GenGraphs(list)) 
        perror("ListDump failed!!!");
}