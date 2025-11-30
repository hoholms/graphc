/**
 * @file dijkstra.h
 * @brief Dijkstra's algorithm for finding shortest paths
 */

#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

/**
 * @brief Structure to hold the shortest path result from Dijkstra's algorithm
 */
typedef struct DijkstraResult {
    int *distances;     /**< Array of shortest distances from source */
    int *predecessors;  /**< Array of predecessor nodes in shortest paths */
    int node_count;     /**< Number of nodes */
    int source_id;      /**< Source node ID */
} DijkstraResult;

/**
 * @brief Finds shortest paths from a source node using Dijkstra's algorithm
 *
 * @param graph The graph to analyze
 * @param source_id The starting node ID
 * @return Pointer to DijkstraResult structure (caller must free with dijkstra_result_free)
 */
DijkstraResult *dijkstra(const Graph *graph, int source_id);

/**
 * @brief Frees memory associated with DijkstraResult
 *
 * @param result The result to free
 */
void dijkstra_result_free(DijkstraResult *result);

/**
 * @brief Formats the Dijkstra result as a string
 *
 * @param graph The graph (for context)
 * @param result The result to format
 * @return Formatted string (caller must free), or NULL on failure
 */
char *format_dijkstra_result(const Graph *graph, const DijkstraResult *result);

#endif /* DIJKSTRA_H */
