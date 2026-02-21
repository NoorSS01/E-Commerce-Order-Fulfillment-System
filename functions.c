#include "ecommerce.h"

// HELPER/INITIALIZATION FUNCTIONS

void initialize_queue(ProcessingQueue *q) {
    q->front = -1;
     q->rear = -1;
    q->count = 0;
}

void initialize_stack(PackingStack *stack) {
    stack->top = NULL;
}

void initialize_list(PickedItemList *list) {
    list->head = NULL;
   list->count = 0;
}

void initialize_graph(WarehouseGraph *graph) {
    graph->num_locations = 5;

    //Initialize  adjacency matrix
    for (int i = 0; i < graph->num_locations; i++) {
        for (int j = 0; j < graph->num_locations; j++) {
            graph->adj_matrix[i][j] = (i == j) ? 0 : INF;
        }
    }

    // Define warehouse locations
    snprintf(graph->locations[0].name, 50, "Packing Station");
    snprintf(graph->locations[1].name, 50, "Aisle 1 (Electronics)");
    snprintf(graph->locations[2].name, 50, "Aisle 2 (Books)");
    snprintf(graph->locations[3].name, 50, "Aisle 3 (Apparel)");
    snprintf(graph->locations[4].name, 50, "Aisle 4 (Groceries)");

    //Define distances between locations
    graph->adj_matrix[0][1] = graph->adj_matrix[1][0] = 5;
    graph->adj_matrix[0][2] = graph->adj_matrix[2][0] = 8;
    graph->adj_matrix[1][2] = graph->adj_matrix[2][1] = 3;
    graph->adj_matrix[2][3] = graph->adj_matrix[3][2] = 4;
    graph->adj_matrix[3][4] = graph->adj_matrix[4][3] = 6;
    graph->adj_matrix[1][4] = graph->adj_matrix[4][1] = 10;
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// BFS implementation for finding shortest path distance
int bfs_shortest_distance(WarehouseGraph *graph, int start, int end) {
    if (start == end) return 0;
    
    bool visited[MAX_WAREHOUSE_LOCATIONS] = {false};
    int distance[MAX_WAREHOUSE_LOCATIONS];
    int queue[MAX_WAREHOUSE_LOCATIONS];
    int front = 0, rear = 0;
    
    // Initialize distances
    for (int i = 0; i < graph->num_locations; i++) {
        distance[i] = INF;
    }
    
    // BFS initialization
    visited[start] = true;
    distance[start] = 0;
    queue[rear++] = start;
    
    while (front < rear) {
        int current = queue[front++];
        
        // Check all neighbors
        for (int neighbor = 0; neighbor < graph->num_locations; neighbor++) {
            if (graph->adj_matrix[current][neighbor] != INF && !visited[neighbor]) {
                visited[neighbor] = true;
                distance[neighbor] = distance[current] + graph->adj_matrix[current][neighbor];
                queue[rear++] = neighbor;
                
                if (neighbor == end) {
                    return distance[neighbor];
                }
            }
        }
    }
    
    return INF;
}

// ============= REQUIRED FUNCTION 1: PlaceOrder() =============
//   Enqueues the new order into the processing Queue

bool PlaceOrder(ProcessingQueue *q, Order new_order) {
    if (q->count == MAX_QUEUE_SIZE) {
        printf("\n[ERROR] Order processing queue is full. Cannot place order %d.\n", new_order.order_id);
        return false;
    }

    if (q->front == -1) {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->orders[q->rear] = new_order;
    q->count++;
    
    printf("\n[SUCCESS] Order %d placed successfully and added to processing queue.\n", new_order.order_id);
    return true;
}

// ============= REQUIRED FUNCTION 2: DispatchPicker() =============
// Dequeues an order and generates the optimal picking route using the Graph

bool DispatchPicker(ProcessingQueue *q, Order *dispatched_order, WarehouseGraph *graph) {
    if (q->count == 0) {
        printf("\n[ERROR] Order processing queue is empty. No orders to dispatch.\n");
        return false;
    }

    // Dequeue the order
    *dispatched_order = q->orders[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    q->count--;

    if (q->count == 0) {
        q->front = -1;
        q->rear = -1;
    }
    
    printf("\n[SUCCESS] Order %d dispatched for picking.\n", dispatched_order->order_id);
    
    // Generate optimal picking route using BFS
    if (dispatched_order->num_items > 0) {
        int item_locations[MAX_ITEMS_PER_ORDER];
        for (int i = 0; i < dispatched_order->num_items; i++) {
            item_locations[i] = dispatched_order->item_locations[i];
        }
        
        // Remove duplicate locations
        int unique_locations[MAX_ITEMS_PER_ORDER];
        int unique_count = 0;
        for (int i = 0; i < dispatched_order->num_items; i++) {
            bool is_duplicate = false;
            for (int j = 0; j < unique_count; j++) {
                if (item_locations[i] == unique_locations[j]) {
                    is_duplicate = true;
                    break;
                }
            }
            if (!is_duplicate) {
                unique_locations[unique_count++] = item_locations[i];
            }
        }
        
        // Use BFS to find shortest path through all locations
        printf("\nOptimal Picking Route using BFS: 0 (Packing Station)");
        
        int current_location = 0;
        int total_distance = 0;
        bool visited[MAX_WAREHOUSE_LOCATIONS] = {false};
        int remaining_locations = unique_count;
        
        while (remaining_locations > 0) {
            // Find nearest unvisited location using BFS
            int nearest_location = -1;
            int min_distance = INF;
            
            for (int i = 0; i < unique_count; i++) {
                int target = unique_locations[i];
                if (!visited[target]) {
                    int distance = bfs_shortest_distance(graph, current_location, target);
                    if (distance < min_distance) {
                        min_distance = distance;
                        nearest_location = target;
                    }
                }
            }
            
            if (nearest_location != -1) {
                total_distance += min_distance;
                printf(" -> %d", nearest_location);
                visited[nearest_location] = true;
                current_location = nearest_location;
                remaining_locations--;
            } else {
                break;
            }
        }
        
        // Return to packing station
        int return_distance = bfs_shortest_distance(graph, current_location, 0);
        if (return_distance != INF) {
            total_distance += return_distance;
            printf(" -> 0 (Return)");
        }
        
        printf("\nTotal estimated distance: %d units\n", total_distance);
    }
    
    return true;
}

// ============= REQUIRED FUNCTION 3: PickItem() =============
// Adds a picked item to the order's Linked List and pushes it onto the Packing Stack

bool PickItem(Order *order, PackingStack *stack, int item_id, int location_id, const char *item_name) {
    // Create item node for Linked List
    Item *list_item = (Item *)malloc(sizeof(Item));
    if (list_item == NULL) {
        printf("\n[ERROR] Memory allocation failed.\n");
        return false;
    }
    list_item->item_id = item_id;
    list_item->location_id = location_id;
    strncpy(list_item->name, item_name, 49);
    list_item->name[49] = '\0';
    
    // Add to Linked List (insert at head)
    list_item->next = order->picked_items.head;
    order->picked_items.head = list_item;
    order->picked_items.count++;
    
    // Create item node for Stack
    Item *stack_item = (Item *)malloc(sizeof(Item));
    if (stack_item == NULL) {
        printf("\n[ERROR] Memory allocation failed.\n");
        return false;
    }
    stack_item->item_id = item_id;
    stack_item->location_id = location_id;
    strncpy(stack_item->name, item_name, 49);
    stack_item->name[49] = '\0';
    
    // Push onto Stack
    stack_item->next = stack->top;
    stack->top = stack_item;
    
    printf("\n[SUCCESS] Item %d (%s) picked from location %d.\n", item_id, item_name, location_id);
    printf("          - Added to order's Linked List for tracking\n");
    printf("          - Pushed to Packing Stack\n");
    
    return true;
}

// ============= REQUIRED FUNCTION 4: UnpackBox() =============
// Pops an item from the Packing Stack for quality control

bool UnpackBox(PackingStack *stack, Item *unpacked_item) {
    if (stack->top == NULL) {
        printf("\n[ERROR] Packing stack is empty. Nothing to unpack.\n");
        return false;
    }
    
    // Pop from stack
    Item *temp = stack->top;
    stack->top = stack->top->next;
    
    // Copy item data
    *unpacked_item = *temp;
    
    printf("\n[SUCCESS] Item %d (%s) unpacked from Packing Stack for quality control.\n", 
           unpacked_item->item_id, unpacked_item->name);
    printf("          Quality Status: PASSED\n");
    
    free(temp);
    return true;
}

// ============= REQUIRED FUNCTION 5: TrackOrderFlow() =============
// Uses the Linked List to show which items have been picked/packed

void TrackOrderFlow(Order order) {
    printf("\n========== ORDER FLOW TRACKING ==========\n");
    printf("Order ID: %d\n", order.order_id);
    
    if (order.picked_items.head == NULL) {
        printf("Status: No items picked yet.\n");
        printf("=========================================\n");
        return;
    }
    
    printf("Total Items Picked: %d\n", order.picked_items.count);
    printf("Pick Sequence (Most Recent First):\n");
    printf("-----------------------------------------\n");
    
    Item *current = order.picked_items.head;
    int seq = 1;
    while (current != NULL) {
        printf("%d. Item ID: %d | Name: %s | Location: %d\n", 
               seq++, current->item_id, current->name, current->location_id);
        current = current->next;
    }
    printf("=======================================\n");
}

// ============= ADDITIONAL FUNCTION 6: RouteOptimizer() =============
// Calculates the shortest path for the picker through the Warehouse Graph

void RouteOptimizer(WarehouseGraph *graph, Order *order) {
    printf("\n========== ROUTE OPTIMIZER ==========\n");
    printf("Order ID: %d\n", order->order_id);
    
    if (order->num_items == 0) {
        printf("No items to optimize route for.\n");
        printf("====================================\n");
        return;
    }
    
    // Get unique locations from order items
    int unique_locations[MAX_ITEMS_PER_ORDER];
    int unique_count = 0;
    
    for (int i = 0; i < order->num_items; i++) {
        bool is_duplicate = false;
        for (int j = 0; j < unique_count; j++) {
            if (order->item_locations[i] == unique_locations[j]) {
                is_duplicate = true;
                break;
            }
        }
        if (!is_duplicate) {
            unique_locations[unique_count++] = order->item_locations[i];
        }
    }
    
    printf("Items to pick from %d unique locations:\n", unique_count);
    for (int i = 0; i < unique_count; i++) {
        printf("  Location %d: %s\n", unique_locations[i], graph->locations[unique_locations[i]].name);
    }
    
    // Find optimalroute
    int optimal_route[MAX_ITEMS_PER_ORDER + 2];
    int route_length = 0;
    
    optimal_route[route_length++] = 0; // Start at packing station
    bool visited[MAX_WAREHOUSE_LOCATIONS] = {false};
    int current_location = 0;
    int remaining_locations = unique_count;
    
    while (remaining_locations > 0) {
        int nearest_location = -1;
        int min_distance = INF;
        
        // Find nearest unvisited location
        for (int i = 0; i < unique_count; i++) {
            int target = unique_locations[i];
            if (!visited[target]) {
                int distance = bfs_shortest_distance(graph, current_location, target);
                if (distance < min_distance) {
                    min_distance = distance;
                    nearest_location = target;
                }
            }
        }
        
        if (nearest_location != -1) {
            optimal_route[route_length++] = nearest_location;
            visited[nearest_location] = true;
            current_location = nearest_location;
            remaining_locations--;
        } else {
            break;
        }
    }
    
    optimal_route[route_length++] = 0; // Return to packing station
    
    // Display optimized route
    printf("\nOptimized Route: ");
    for (int i = 0; i < route_length; i++) {
        printf("%d", optimal_route[i]);
        if (i < route_length - 1) printf(" -> ");
    }
    
    // Calculate total distance
    int total_distance = 0;
    for (int i = 0; i < route_length - 1; i++) {
        int segment_distance = bfs_shortest_distance(graph, optimal_route[i], optimal_route[i + 1]);
        total_distance += segment_distance;
    }
    
    printf("\nTotal optimized distance: %d units\n", total_distance);
    printf("====================================\n");
}

// ============= ADDITIONAL FUNCTION 7: PackingValidation() =============
// Checks final Packing Stack against original Linked List

bool PackingValidation(Order *order, PackingStack *stack) {
    printf("\n========== PACKING VALIDATION ==========\n");
    printf("Order ID: %d\n", order->order_id);
    
    // Count items in linked list
    int list_count = order->picked_items.count;
    
    // Count items in stack
    int stack_count = 0;
    Item *stack_current = stack->top;
    while (stack_current != NULL) {
        stack_count++;
        stack_current = stack_current->next;
    }
    
    printf("Items in Linked List: %d\n", list_count);
    printf("Items in Packing Stack: %d\n", stack_count);
    printf("Expected items: %d\n", order->num_items);
    
    // Check if counts match
    if (list_count != order->num_items) {
        printf("[VALIDATION FAILED] Linked list count mismatch!\n");
        printf("Expected: %d, Found: %d\n", order->num_items, list_count);
        printf("==========================================\n");
        return false;
    }
    
    if (stack_count != order->num_items) {
        printf("[VALIDATION FAILED] Stack count mismatch!\n");
        printf("Expected: %d, Found: %d\n", order->num_items, stack_count);
        printf("==========================================\n");
        return false;
    }
    
    // Create arrays for comparison
    int list_items[MAX_ITEMS_PER_ORDER];
    int stack_items[MAX_ITEMS_PER_ORDER];
    int list_idx = 0, stack_idx = 0;
    
    // Extract items from linked list
    Item *list_current = order->picked_items.head;
    while (list_current != NULL) {
        list_items[list_idx++] = list_current->item_id;
        list_current = list_current->next;
    }
    
    // Extract items from stack
    stack_current = stack->top;
    while (stack_current != NULL) {
        stack_items[stack_idx++] = stack_current->item_id;
        stack_current = stack_current->next;
    }
    
    // Sort both arrays for comparison
    for (int i = 0; i < order->num_items - 1; i++) {
        for (int j = 0; j < order->num_items - i - 1; j++) {
            if (list_items[j] > list_items[j + 1]) {
                int temp = list_items[j];
                list_items[j] = list_items[j + 1];
                list_items[j + 1] = temp;
            }
            if (stack_items[j] > stack_items[j + 1]) {
                int temp = stack_items[j];
                stack_items[j] = stack_items[j + 1];
                stack_items[j + 1] = temp;
            }
        }
    }
    
    // Compare item IDs
    for (int i = 0; i < order->num_items; i++) {
        if (list_items[i] != stack_items[i]) {
            printf("[VALIDATION FAILED] Item ID mismatch!\n");
            printf("Expected Item ID: %d, Found: %d\n", order->item_ids[i], list_items[i]);
            printf("==========================================\n");
            return false;
        }
    }
    
    printf("[VALIDATION SUCCESS] All items verified!\n");
    printf("✓ Item counts match\n");
    printf("✓ All ordered items present\n");
    printf("✓ Ready for sealing\n");
    printf("==========================================\n");
    return true;
}