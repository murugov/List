#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "IsBadPtr.h"

#define MIN_LIST_LEN 8

typedef int arg_t;

enum ListErr_t
{
    SUCCESS            = 0,
    ERROR              = 1,
    BAD_LIST_PTR       = 2,
    BAD_DATA_PTR       = 3,
    BAD_NEXT_PTR       = 4,
    BAD_PREV_PTR       = 5,
    BAD_INDEX_PTR      = 11,
    BAD_FILE_PTR       = 12,
    BAD_COLOR_PTR      = 15,
    INVALID_INDEX      = 6,
    REALLOC_FAIL       = 7,
    INIT_FREELIST_FAIL = 9,
    GEN_GRAPH_FAIL     = 14,
    GEN_DOT_FAIL       = 13,
    NO_FREE_SLOT_FOUND = 8,
    ACCESS_EMPTY_DATA  = 10
};


struct list_id
{
    const char *name;
    const char *file;
    const char *func;
    size_t line;
};

struct list_t
{
    arg_t   *data;
    size_t  *next;
    size_t  *prev;
    size_t  size;
    size_t  capacity;
    size_t  first_free;
    list_id id;
};


ListErr_t ListCtor(list_t *list);
ListErr_t ListDtor(list_t *list);

ListErr_t InsrtItemAfter(list_t *list, size_t index, arg_t item);
// ListErr_t InsrtItemBefore(list_t *list, size_t index, arg_t item);
ListErr_t DeleteItemAfter(list_t *list, size_t index);
// ListErr_t DeleteItemBefore(list_t *list, size_t index);
// ListErr_t InsrtItemToBegin(list_t *list, arg_t item);
// ListErr_t InsrtItemToEnd(list_t *list, arg_t item);
ListErr_t ListRealloc(list_t *list);

void ListDump(list_t *list, const char *file, const char *func, size_t line);
ListErr_t GenHTML();
ListErr_t GenGraphs(list_t *list);
ListErr_t GenDot(FILE *src, size_t *arr, size_t size, size_t capacity, const char *null_arg, const char *color, const char *light_color);

#define IS_BAD_PTR(ptr) IsBadPtr((void*)ptr)
#define LIST_INIT(list) ListInit(list, #list, __FILE__, __func__, __LINE__); ListCor(list)
#define DUMP(list) ListDump(list, __FILE__, __func__, __LINE__)
#define ERR_DUMP(error) { DUMP(list); return error;}

#endif