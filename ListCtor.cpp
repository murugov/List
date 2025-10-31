#include "list.h"

#define DEBUG
#include "DEBUG.h"


ListErr_t StackInit(list_t *list, const char *name, const char *file, const char *func, size_t line)
{
    ON_DEBUG(if (IS_BAD_PTR(list)) return BAD_LIST_PTR;)
    
    (*list).id.name = name;
    (*list).id.file = file;
    (*list).id.func = func;
    (*list).id.line = line;

    return SUCCESS;
}

ListErr_t ListCtor(list_t *list)
{
    ON_DEBUG(if (IS_BAD_PTR(list)) ERR_DUMP(BAD_LIST_PTR))

    list->data = (arg_t*)calloc(MIN_LIST_LEN, sizeof(arg_t));
    if (IS_BAD_PTR(list->data)) ERR_DUMP(BAD_DATA_PTR)

    list->next = (size_t*)calloc(MIN_LIST_LEN, sizeof(size_t));
    if (IS_BAD_PTR(list->next)) ERR_DUMP(BAD_NEXT_PTR)

    list->prev = (size_t*)calloc(MIN_LIST_LEN, sizeof(size_t));
    if (IS_BAD_PTR(list->prev)) ERR_DUMP(BAD_PREV_PTR)

    list->first_free = 1;
    list->next[0] = 0;

    for (size_t i = 1; i < MIN_LIST_LEN - 1; ++i)
        list->next[i] = i + 1;
    list->next[MIN_LIST_LEN - 1] = 0;

    list->size = 0;
    list->capacity = MIN_LIST_LEN;
    return SUCCESS;
}


ListErr_t ListDtor(list_t *list)
{
    ON_DEBUG(if (IS_BAD_PTR(list)) ERR_DUMP(BAD_LIST_PTR))
    
    free(list->data);
    free(list->next);
    free(list->prev);
    list->size = 0;
    list->capacity = 0;
    list->first_free = 0;
    
    return SUCCESS;
}