#include "list.h"

#define DEBUG
#include "DEBUG.h"


ListErr_t InsrtItemAfter(list_t *list, size_t index, arg_t item) // if (arg_t == double) : do int
{
    ON_DEBUG(if (IS_BAD_PTR(list)) ERR_DUMP(BAD_LIST_PTR))

    if (list->size >= list->capacity - 1)
    {
        if (ListRealloc(list)) return REALLOC_FAIL;
    }

    size_t temp_val_free = list->first_free;

    list->data[temp_val_free] = item;
    list->prev[list->next[index]] = temp_val_free;
    list->prev[temp_val_free] = index;
    list->first_free = list->next[temp_val_free];
    list->next[temp_val_free] = list->next[index];
    list->next[index] = temp_val_free;

    list->size++;
    return SUCCESS;
}


ListErr_t DeleteItemAfter(list_t *list, size_t index)
{
    ON_DEBUG(if (IS_BAD_PTR(list)) ERR_DUMP(BAD_LIST_PTR))

    size_t temp_val_free = list->first_free;
    size_t temp_val_next_index = list->next[index];

    list->data[temp_val_next_index] = 0;
    list->first_free = temp_val_next_index;
    list->prev[temp_val_next_index] = 0;
    list->prev[list->next[temp_val_next_index]] = index;
    list->next[index] = list->next[temp_val_next_index];
    list->next[temp_val_next_index] = temp_val_free;

    list->size--;
    return SUCCESS;
}


ListErr_t ListRealloc(list_t *list)
{
    size_t new_capacity = list->capacity << 1;
    arg_t *new_data = (arg_t*)realloc(list->data, new_capacity * sizeof(arg_t));
    if (IS_BAD_PTR(new_data)) ERR_DUMP(REALLOC_FAIL)

    size_t *new_next = (size_t*)realloc(list->next, new_capacity * sizeof(size_t));
    if (IS_BAD_PTR(new_next)) ERR_DUMP(REALLOC_FAIL)

    size_t *new_prev = (size_t*)realloc(list->prev, new_capacity * sizeof(size_t));
    if (IS_BAD_PTR(new_prev)) ERR_DUMP(REALLOC_FAIL)

    list->data = new_data;
    list->next = new_next;
    list->prev = new_prev;
    
   for (size_t i = list->capacity; i < new_capacity; ++i)
    {
        list->data[i] = 0;
        list->prev[i] = 0;
        list->next[i] = (i == new_capacity - 1) ? 0 : i + 1;
    }
    
    if (list->first_free == 0)
        list->first_free = list->capacity;
    
    else
    {
        size_t last_free = list->first_free;
        while (list->next[last_free] != 0)
            last_free = list->next[last_free];
        
        list->next[last_free] = list->capacity;
    }

    list->capacity = new_capacity;
    return SUCCESS;
}