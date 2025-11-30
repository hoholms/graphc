/**
 * @file dijkstra.c
 * @brief Implementation of Dijkstra's algorithm for shortest paths
 */

#include "algorithms/dijkstra.h"
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Priority queue entry for Dijkstra's algorithm
 */
typedef struct PQEntry {
    int node_id;   /**< Node ID */
    int distance;  /**< Distance from source */
} PQEntry;

/**
 * @brief Min-heap based priority queue
 */
typedef struct PriorityQueue {
    PQEntry *entries;
    int count;
    int capacity;
} PriorityQueue;

static PriorityQueue *pq_create(int capacity) {
    PriorityQueue *pq = malloc(sizeof(PriorityQueue));
    if (!pq)
        return NULL;

    pq->entries = malloc(capacity * sizeof(PQEntry));
    if (!pq->entries) {
        free(pq);
        return NULL;
    }

    pq->count = 0;
    pq->capacity = capacity;
    return pq;
}

static void pq_free(PriorityQueue *pq) {
    if (pq) {
        free(pq->entries);
        free(pq);
    }
}

static bool pq_is_empty(const PriorityQueue *pq) {
    return pq->count == 0;
}

static void pq_swap(PQEntry *a, PQEntry *b) {
    PQEntry temp = *a;
    *a = *b;
    *b = temp;
}

static void pq_heapify_up(PriorityQueue *pq, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (pq->entries[parent].distance > pq->entries[idx].distance) {
            pq_swap(&pq->entries[parent], &pq->entries[idx]);
            idx = parent;
        } else {
            break;
        }
    }
}

static void pq_heapify_down(PriorityQueue *pq, int idx) {
    while (true) {
        int smallest = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;

        if (left < pq->count && pq->entries[left].distance < pq->entries[smallest].distance)
            smallest = left;

        if (right < pq->count && pq->entries[right].distance < pq->entries[smallest].distance)
            smallest = right;

        if (smallest != idx) {
            pq_swap(&pq->entries[idx], &pq->entries[smallest]);
            idx = smallest;
        } else {
            break;
        }
    }
}

static bool pq_insert(PriorityQueue *pq, int node_id, int distance) {
    if (pq->count >= pq->capacity) {
        /* Check for potential overflow before multiplying */
        if (pq->capacity > INT_MAX / 2)
            return false;
        int new_capacity = pq->capacity * 2;
        PQEntry *new_entries = realloc(pq->entries, new_capacity * sizeof(PQEntry));
        if (!new_entries)
            return false;
        pq->entries = new_entries;
        pq->capacity = new_capacity;
    }

    pq->entries[pq->count].node_id = node_id;
    pq->entries[pq->count].distance = distance;
    pq_heapify_up(pq, pq->count);
    pq->count++;
    return true;
}

static PQEntry pq_extract_min(PriorityQueue *pq) {
    PQEntry min = pq->entries[0];
    pq->entries[0] = pq->entries[--pq->count];
    pq_heapify_down(pq, 0);
    return min;
}

DijkstraResult *dijkstra(const Graph *graph, int source_id) {
    if (!graph || graph->node_count == 0)
        return NULL;

    /* Find source node index */
    int source_idx = graph_find_node_index(graph, source_id);
    if (source_idx < 0) {
        fprintf(stderr, "Error: Source node %d not found in graph\n", source_id);
        return NULL;
    }

    /* Allocate result structure */
    DijkstraResult *result = malloc(sizeof(DijkstraResult));
    if (!result)
        return NULL;

    result->node_count = graph->node_count;
    result->source_id = source_id;

    result->distances = malloc(graph->node_count * sizeof(int));
    result->predecessors = malloc(graph->node_count * sizeof(int));
    if (!result->distances || !result->predecessors) {
        free(result->distances);
        free(result->predecessors);
        free(result);
        return NULL;
    }

    /* Initialize distances and predecessors */
    for (int i = 0; i < graph->node_count; i++) {
        result->distances[i] = INT_MAX;
        result->predecessors[i] = -1;
    }
    result->distances[source_idx] = 0;

    /* Create visited array */
    bool *visited = calloc(graph->node_count, sizeof(bool));
    if (!visited) {
        free(result->distances);
        free(result->predecessors);
        free(result);
        return NULL;
    }

    /* Create priority queue */
    PriorityQueue *pq = pq_create(graph->node_count * 2);
    if (!pq) {
        free(visited);
        free(result->distances);
        free(result->predecessors);
        free(result);
        return NULL;
    }

    /* Add source node to priority queue */
    pq_insert(pq, source_id, 0);

    /* Main Dijkstra's algorithm loop */
    while (!pq_is_empty(pq)) {
        PQEntry current = pq_extract_min(pq);
        int current_idx = graph_find_node_index(graph, current.node_id);

        if (current_idx < 0 || visited[current_idx])
            continue;

        visited[current_idx] = true;

        /* Examine all neighbors */
        Edge *edge = graph->nodes[current_idx].edges;
        while (edge) {
            int neighbor_idx = graph_find_node_index(graph, edge->dest);
            if (neighbor_idx < 0 || visited[neighbor_idx]) {
                edge = edge->next;
                continue;
            }

            /* Calculate new distance with overflow check */
            if (result->distances[current_idx] != INT_MAX) {
                /* Check for potential overflow before addition */
                if (edge->weight > INT_MAX - result->distances[current_idx]) {
                    edge = edge->next;
                    continue; /* Skip this edge to avoid overflow */
                }
                int new_distance = result->distances[current_idx] + edge->weight;

                /* Relaxation step */
                if (new_distance < result->distances[neighbor_idx]) {
                    result->distances[neighbor_idx] = new_distance;
                    result->predecessors[neighbor_idx] = current.node_id;
                    pq_insert(pq, edge->dest, new_distance);
                }
            }

            edge = edge->next;
        }
    }

    pq_free(pq);
    free(visited);

    return result;
}

void dijkstra_result_free(DijkstraResult *result) {
    if (result) {
        free(result->distances);
        free(result->predecessors);
        free(result);
    }
}

char *format_dijkstra_result(const Graph *graph, const DijkstraResult *result) {
    if (!graph || !result)
        return NULL;

    /* Estimate buffer size more conservatively for large graphs */
    /* Allow for: header + node_count * (max line length including path) */
    size_t buf_size = 1024 + result->node_count * 256;
    char *buffer = malloc(buf_size);
    if (!buffer)
        return NULL;

    int offset = 0;
    offset += sprintf(buffer + offset, "Shortest paths from node %d (Dijkstra's Algorithm):\n",
                      result->source_id);

    /* Print distances for each node */
    for (int i = 0; i < result->node_count; i++) {
        int node_id = graph->nodes[i].id;
        
        if (result->distances[i] == INT_MAX) {
            offset += sprintf(buffer + offset, "Node %d: unreachable\n", node_id);
        } else {
            offset += sprintf(buffer + offset, "Node %d: distance = %d", 
                            node_id, result->distances[i]);

            /* Reconstruct path */
            if (node_id != result->source_id) {
                /* Count path length */
                int path_len = 0;
                int temp_id = node_id;
                while (temp_id != result->source_id) {
                    path_len++;
                    int temp_idx = graph_find_node_index(graph, temp_id);
                    if (temp_idx < 0 || result->predecessors[temp_idx] == -1)
                        break;
                    temp_id = result->predecessors[temp_idx];
                }

                /* Build path array */
                int *path = malloc((path_len + 1) * sizeof(int));
                if (path) {
                    path[path_len] = node_id;
                    int pos = path_len - 1;
                    temp_id = node_id;
                    while (temp_id != result->source_id && pos >= 0) {
                        int temp_idx = graph_find_node_index(graph, temp_id);
                        if (temp_idx < 0 || result->predecessors[temp_idx] == -1)
                            break;
                        temp_id = result->predecessors[temp_idx];
                        path[pos--] = temp_id;
                    }

                    /* Print path */
                    offset += sprintf(buffer + offset, ", path: ");
                    for (int j = 0; j <= path_len; j++) {
                        offset += sprintf(buffer + offset, "%d", path[j]);
                        if (j < path_len)
                            offset += sprintf(buffer + offset, " -> ");
                    }

                    free(path);
                }
            }
            offset += sprintf(buffer + offset, "\n");
        }
    }

    return buffer;
}
