#ifndef ECOMMERCE_H
#define ECOMMERCE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define bool type for C
#ifndef __cplusplus
typedef enum { false = 0, true = 1 } bool;
#endif

// --- Constants ---
#define MAX_ITEMS_PER_ORDER 5
#define MAX_QUEUE_SIZE 10
#define MAX_WAREHOUSE_LOCATIONS 10
#define INF 9999

// --- Data Structures ---

// Item Structure (for Linked List and Stack)
typedef struct Item {
    int item_id;
    int location_id;
    char name[50];
    struct Item *next;
} Item;

// Linked List (to track picked items for an order)
typedef struct {
    Item *head;
    int count;
} PickedItemList;

// Stack (for the Packing Station)
typedef struct {
    Item *top;
} PackingStack;

// Order Structure
typedef struct {
    int order_id;
    int num_items;
    int item_ids[MAX_ITEMS_PER_ORDER];
    int item_locations[MAX_ITEMS_PER_ORDER];
    char item_names[MAX_ITEMS_PER_ORDER][50];
    PickedItemList picked_items;
} Order;

// Queue (for the Processing Queue)
typedef struct {
    Order orders[MAX_QUEUE_SIZE];
    int front;
    int rear;
    int count;
} ProcessingQueue;

// Location structure for warehouse graph
typedef struct {
    int location_id;
    char name[50];
} Location;

// Warehouse Graph (Adjacency Matrix representation)
typedef struct {
    int num_locations;
    int adj_matrix[MAX_WAREHOUSE_LOCATIONS][MAX_WAREHOUSE_LOCATIONS];
    Location locations[MAX_WAREHOUSE_LOCATIONS];
} WarehouseGraph;

// --- REQUIRED 5 FUNCTIONS (As per assessment) ---

// 1. PlaceOrder(): Enqueues the new order ID into the processing Queue
bool PlaceOrder(ProcessingQueue *q, Order new_order);

// 2. DispatchPicker(): Dequeues an order and generates the optimal picking route using the Graph
bool DispatchPicker(ProcessingQueue *q, Order *dispatched_order, WarehouseGraph *graph);

// 3. PickItem(): Adds a picked item to the order's Linked List and pushes it onto the Packing Stack
bool PickItem(Order *order, PackingStack *stack, int item_id, int location_id, const char *item_name);

// 4. UnpackBox(): Pops an item from the Packing Stack for quality control
bool UnpackBox(PackingStack *stack, Item *unpacked_item);

// 5. TrackOrderFlow(): Uses the Linked List to show which items have been picked/packed
void TrackOrderFlow(Order order);

// --- Additional Functions ---

// 6. RouteOptimizer(): Calculates the shortest path for the picker through the Warehouse Graph
void RouteOptimizer(WarehouseGraph *graph, Order *order);

// 7. PackingValidation(): Checks final Packing Stack against original Linked List
bool PackingValidation(Order *order, PackingStack *stack);

// --- Helper Functions (Internal use only) ---
void initialize_queue(ProcessingQueue *q);
void initialize_graph(WarehouseGraph *graph);
void initialize_stack(PackingStack *stack);
void initialize_list(PickedItemList *list);
void clear_input_buffer();
int bfs_shortest_distance(WarehouseGraph *graph, int start, int end);

#endif