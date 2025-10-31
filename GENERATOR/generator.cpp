#include "list.h"
#include <assert.h>
#include <string.h>

#define DEBUG
#include "DEBUG.h"

static size_t number_graph = 0;

ListErr_t GenHTML()
{
    FILE *GraphsHTML = fopen("GENERATOR/GraphsHTML.html", "w");
    assert(GraphsHTML);

    fprintf(GraphsHTML, "<!DOCTYPE html>\n"
                        "<html>\n"
                        "<head>\n"
                        "\t<title>ListDump</title>\n"
                        "\t<style>\n"
                        "\t\tbody {\n"
                        "\t\t\tfont-family: Arial;\n"
                        "\t\t\tdisplay: flex;\n"
                        "\t\t\tflex-direction: column;\n"
                        "\t\t\talign-items: center;\n"
                        "\t\t\tpadding: 20px;\n"
                        "\t\t\tbackground-color: #f5f5f5;\n"
                        "\t\t}\n"
                        "\n"
                        "\t\t.graph-container {\n"
                        "\t\t\tmargin-top: 20px;\n"
                        "\t\t\tbackground: white;\n"
                        "\t\t\tpadding: 20px;\n"
                        "\t\t\tborder-radius: 8px;\n"
                        "\t\t\tbox-shadow: 0 2px 10px rgba(0,0,0,0.1);\n"
                        "\t\t\tmax-width: auto;\n"
                        "\t\t}\n"
                        "\n"
                        "\t\t.graph-container img {\n"
                        "\t\t\tmax-width: 100%%;\n"
                        "\t\t\theight: auto;\n"
                        "\t\t\tborder-radius: 4px;\n"
                        "\t\t}\n"
                        "\n"
                        "\t\t.graph-row {\n"
                        "\t\t\talign-items: center;\n"
                        "\t\t\tgap: 10px;\n"
                        "\t\t}\n"
                        "\t</style>\n"
                        "</head>\n"
                        "<body>\n"
                        "\t<h1 text-align: center;>ListDump</h1>\n");

    for (size_t i = 0; i < number_graph; ++i)
    {
        fprintf(GraphsHTML, "\t<div class=\"graph-container\" id=\"graph%zu\">\n", i);
        fprintf(GraphsHTML, "\t<h3>%s;</h3>\n", "HUuUUUUUIIIIII");
        fprintf(GraphsHTML, "\t<div class=\"graph-row\">\n");
        fprintf(GraphsHTML, "\t\t<h4>data:</h4>\n");
        fprintf(GraphsHTML, "\t\t<img src=\"graphs/graph%zu/graph_data.dot.png\">\n", i);
        fprintf(GraphsHTML, "\t\t</div>\n");
        fprintf(GraphsHTML, "\t<div class=\"graph-row\">\n");
        fprintf(GraphsHTML, "\t\t<h4>next:</h4>\n");
        fprintf(GraphsHTML, "\t\t<img src=\"graphs/graph%zu/graph_next.dot.png\">\n", i);
        fprintf(GraphsHTML, "\t\t</div>\n");
        fprintf(GraphsHTML, "\t<div class=\"graph-row\">\n");
        fprintf(GraphsHTML, "\t\t<h4>prev:</h4>\n");
        fprintf(GraphsHTML, "\t\t<img src=\"graphs/graph%zu/graph_prev.dot.png\">\n", i);
        fprintf(GraphsHTML, "\t\t</div>\n");
        fprintf(GraphsHTML, "\t</div>\n");
    }

    fprintf(GraphsHTML, "</body>\n"
                        "</html>");

    fclose(GraphsHTML);

    return SUCCESS;
}

ListErr_t GenGraphs(list_t *list)
{
    ON_DEBUG( if (IS_BAD_PTR(list)) return BAD_LIST_PTR; )

    char folder[64] = {0};
    snprintf(folder, sizeof(folder), "mkdir -p GENERATOR/graphs/graph%zu", number_graph);
    system(folder);

    char data_addr[64] = {0};
    snprintf(data_addr, sizeof(data_addr), "GENERATOR/graphs/graph%zu/graph_data.dot", number_graph);
    char next_addr[64] = {0};
    snprintf(next_addr, sizeof(next_addr), "GENERATOR/graphs/graph%zu/graph_next.dot", number_graph);
    char prev_addr[64] = {0};
    snprintf(prev_addr, sizeof(prev_addr), "GENERATOR/graphs/graph%zu/graph_prev.dot", number_graph);

    FILE *graph_data = fopen(data_addr, "w");
    if (IS_BAD_PTR(graph_data)) return BAD_FILE_PTR;
    FILE *graph_next = fopen(next_addr, "w");
    if (IS_BAD_PTR(graph_next)) return BAD_FILE_PTR;
    FILE *graph_prev = fopen(prev_addr, "w");
    if (IS_BAD_PTR(graph_prev)) return BAD_FILE_PTR;

    size_t *new_data = (size_t*)calloc(list->capacity, sizeof(size_t));
    if (IS_BAD_PTR(new_data)) return BAD_DATA_PTR;

    new_data[0] = list->first_free;
    for (size_t i = 1; i < list->size + 1; ++i)
        new_data[i] = (size_t)list->data[i];

    if (GenDot(graph_data, new_data, list->size, list->capacity, "free", "#B22222", "#FFCCCC")) return GEN_DOT_FAIL;
    if (GenDot(graph_next, list->next, list->size, list->capacity, "head", "#006400", "#CCFFCC")) return GEN_DOT_FAIL;
    if (GenDot(graph_prev, list->prev, list->size, list->capacity, "tail", "#00008B", "#CCCCFF")) return GEN_DOT_FAIL;
    
    free(new_data);
    fclose(graph_data);
    fclose(graph_next);
    fclose(graph_prev);
    
    char dot_cmd[128] = {0};
    snprintf(dot_cmd, sizeof(dot_cmd), "dot -Tpng %s -o %s.png", data_addr, data_addr);
    system(dot_cmd);
    snprintf(dot_cmd, sizeof(dot_cmd), "dot -Tpng %s -o %s.png", next_addr, next_addr);
    system(dot_cmd);
    snprintf(dot_cmd, sizeof(dot_cmd), "dot -Tpng %s -o %s.png", prev_addr, prev_addr);
    system(dot_cmd);

    number_graph++;
    return SUCCESS;
}

ListErr_t GenDot(FILE *src, size_t *arr, size_t size, size_t capacity, const char *null_arg, const char *color, const char *light_color)
{
    ON_DEBUG(
        if (IS_BAD_PTR(src))         return BAD_FILE_PTR;
        if (IS_BAD_PTR(arr))         return BAD_LIST_PTR;
        if (IS_BAD_PTR(color))       return BAD_COLOR_PTR;
        if (IS_BAD_PTR(light_color)) return BAD_COLOR_PTR;
    )

    fprintf(src,"digraph G {\n"
                "\trankdir=LR;\n"
                "\tnode[fontsize=9, shape=box, width=0.7, height=0.4, style=filled, fontname=\"Arial\"];"
                "\n"
                "\tedge[color=\"%s\"]\n"
                "\n", color);

    fprintf(src, "\tn%d [label=\"%s = %zu\", fillcolor=\"%s\", color=\"%s\"]\n", 0, null_arg, arr[0], light_color, color);
    for (size_t i = 1; i < size + 1; ++i)
        fprintf(src, "\tn%zu [label=\"%zu\", fillcolor=\"%s\", color=\"%s\"]\n", i, arr[i], light_color, color);
    for (size_t i = size + 1; i < capacity; ++i)
        fprintf(src, "\tn%zu [label=\"%zu\"]\n", i, arr[i]);
    fprintf(src, "\n");

    fprintf(src, "\t");
    for (size_t i = 0; i < capacity - 1; ++i)
        fprintf(src, "n%zu -> ", i);
    fprintf(src, "n%zu [style=invis];\n", capacity - 1);
    fprintf(src, "\n");

    if (strcmp(null_arg, "head") == 0)
    {
        for (size_t i = 1; i < size + 1; ++i)
        {
            if (arr[i] != 0)
                fprintf(src, "\tn%zu -> n%zu [constraint=false];\n", i, arr[i]);
        }
        fprintf(src, "\n\tedge[label=\"free\", fontsize=\"10\", fontcolor=\"%s\", color=\"%s\"]\n", "#B22222", "#B22222");
        for (size_t i = size + 1; i < capacity; ++i)
        {
            if (arr[i] != 0)
                fprintf(src, "\tn%zu -> n%zu [constraint=false];\n", i, arr[i]);
        }
    }
    // if (strcmp(null_arg, "tail") == 0)
    // {
    //     for (size_t i = 1; i < capacity; ++i)
    //     {
    //         if (arr[i] != 0)
    //             fprintf(src, "\tn%zu -> n%zu [constraint=false];\n", i, arr[i]);
    //     }
    // }
    fprintf(src, "}");

    return SUCCESS;
}