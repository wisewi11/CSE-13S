#include "graph.h"
#include "path.h"
#include "vertices.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define HELP_MESSAGE                                                                               \
    "Usage: tsp [options]\n"                                                                       \
    "\n"                                                                                           \
    "-i infile    Specify the input file path containing the cities and edges\n"                   \
    "             of a graph. If not specified, the default input should b\n"                      \
    "             set as stdin\n"                                                                  \
    "\n"                                                                                           \
    "-o outfile   Specify the output file path to print to. If not specified,\n"                   \
    "             the default output should be set as stdout.\n"                                   \
    "\n"                                                                                           \
    "-d           Specifies the graph to be directed.\n"                                           \
    "\n"                                                                                           \
    "-h           Prints out a help message describing the purpose of the\n"                       \
    "             graph and the command-line options it accepts, exiting the\n"                    \
    "             program afterwards.\n"

#define NO_PATH "No path found! Alissa is lost!\n"

void dfs(Path **o_path, Path *path, Graph *g, uint32_t city) {
    uint32_t num_cities = graph_vertices(g);

    Path *l_path = path_create(num_cities + 1);
    path_copy(l_path, path);
    path_add(l_path, city, g);

    graph_visit_vertex(g, city);
    bool recusive = false;

    // loop through all neighbors
    for (uint32_t i = 0; i < num_cities; i++) {
        if (i != city && graph_get_weight(g, city, i) != 0) {
            if (i == START_VERTEX && path_vertices(l_path) == num_cities) {
                path_add(l_path, i, g);
                recusive = true;
            } else if (!graph_visited(g, i)) {
                dfs(o_path, l_path, g, i);
            }
        }
    }

    graph_unvisit_vertex(g, city);

    if (recusive && (!*o_path || path_distance(*o_path) > path_distance(l_path))) {
        if (*o_path != NULL)
            path_free(o_path);

        *o_path = path_create(num_cities + 1);
        path_copy(*o_path, l_path);
    }

    path_free(&l_path);
}

int main(int argc, char **argv) {
    char *infile_name = NULL;
    char *outfile_name = NULL;

    bool is_directed_graph = false;
    bool help = false;

    int opt;
    while ((opt = getopt(argc, argv, "dhi:o:")) != -1) {
        switch (opt) {
        case 'h': help = true; break;
        case 'i': infile_name = optarg; break;
        case 'o': outfile_name = optarg; break;
        case 'd': is_directed_graph = true; break;
        }
    }

    if (help) {
        printf(HELP_MESSAGE);
        return 0;
    }

    FILE *infile = stdin;
    FILE *outfile = stdout;

    if (infile_name) {
        infile = fopen(infile_name, "r");
        if (!infile) {
            fprintf(stderr, "cant open in file\n");
            exit(1);
        }
    }

    if (outfile_name) {
        outfile = fopen(outfile_name, "w");
        if (!outfile) {
            fprintf(stderr, "cant open out file\n");
            exit(1);
        }
    }

    uint32_t num_cities;
    uint32_t num_edges;

    if (fscanf(infile, "%u\n", &num_cities) != 1) {
        fprintf(stderr, "cannot read num citiies\n");
        exit(1);
    }

    Graph *cities = graph_create(num_cities, is_directed_graph);

    for (uint32_t i = 0; i < num_cities; i++) {
        char *name = calloc(50, sizeof(char));
        if (fscanf(infile, "%[^\n]\n", name) != 1) {
            fprintf(stderr, "could not read city name\n");
            exit(1);
        }

        graph_add_vertex(cities, name, i);
        free(name);
    }

    if (fscanf(infile, "%u\n", &num_edges) != 1) {
        fprintf(stderr, "could not read num edges\n");
        exit(1);
    }

    for (uint32_t i = 0; i < num_edges; i++) {
        uint32_t v1;
        uint32_t v2;
        uint32_t w;

        if (fscanf(infile, "%u %u %u\n", &v1, &v2, &w) != 3) {
            fprintf(stderr, "could not read edges\n");
            exit(1);
        }

        graph_add_edge(cities, v1, v2, w);
    }

    Path *path = path_create(num_cities + 1);
    Path *o_path = NULL;

    dfs(&o_path, path, cities, START_VERTEX);

    if (o_path != NULL) {
        path_print(o_path, outfile, cities);
        path_free(&o_path);
    } else {
        printf(NO_PATH);
    }

    path_free(&path);
    graph_free(&cities);

    if (infile_name)
        fclose(infile);

    if (outfile_name)
        fclose(outfile);

    return 0;
}
