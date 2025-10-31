#include "list.h"


int main() // print real list
{
    list_t list = {0};

    ListCtor(&list);

    InsrtItemAfter(&list, 0, 1);
    InsrtItemAfter(&list, 1, 2);
    InsrtItemAfter(&list, 2, 3);
    DUMP(&list);
    DeleteItemAfter(&list, 1);
    InsrtItemAfter(&list, 1, 4);
    // InsrtItemAfter(&list, 2, 5);
    DUMP(&list);
    
    printf("data:\n");
    for (size_t i = 0; i < list.capacity; ++i)
        printf("%d ", list.data[i]);
    printf("\n");

    printf("next:\n");
    for (size_t i = 0; i < list.capacity; ++i)
        printf("%zu ", list.next[i]);
    printf("\n");

    printf("prev:\n");
    for (size_t i = 0; i < list.capacity; ++i)
        printf("%zu ", list.prev[i]);
    printf("\n");

    ListDtor(&list);
    
    GenHTML();
    return 0;
}