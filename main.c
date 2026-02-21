#include "ecommerce.h"

// Global data structures
ProcessingQueue order_queue;
WarehouseGraph warehouse_graph;
PackingStack packing_stack;
Order current_processing_order;
bool order_in_processing = false;

void display_menu() {
    printf("\n========================================================\n");
    printf("   E-COMMERCE ORDER FULFILLMENT SYSTEM (DSA)          \n");
    printf("========================================================\n");
    printf("  1. PlaceOrder() - Add order to Queue                \n");
    printf("  2. DispatchPicker() - Dequeue & Generate Route      \n");
    printf("  3. PickItem() - Add to List & Stack                 \n");
    printf("  4. UnpackBox() - Pop from Stack (Quality Control)   \n");
    printf("  5. TrackOrderFlow() - Display Linked List           \n");
    printf("  6. RouteOptimizer() - Calculate Optimal Path        \n");
    printf("  7. PackingValidation() - Verify Order Completeness  \n");
    printf("  0. Exit                                             \n");
    printf("========================================================\n");
    printf("Enter choice: ");
}

int main() {
    // Initialize data structures
    initialize_queue(&order_queue);
    initialize_graph(&warehouse_graph);
    initialize_stack(&packing_stack);
    order_in_processing = false;
    
    printf("\n========================================================\n");
    printf("                    WELCOME TO                         \n");
    printf("   E-COMMERCE ORDER FULFILLMENT SYSTEM (DSA)          \n");
    printf("                                                       \n");
    printf("   Course: UE24CS252A - DSA Mini-Project              \n");
    printf("   Program: B.Tech CSE, 3rd Semester                  \n");
    printf("=====================================================\n");
    
    int choice;
    while (1) {
        display_menu();
        
        if (scanf("%d", &choice) != 1) {
            printf("\n[ERROR] Invalid input!\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();
        
        switch (choice) {
            case 1: { // PlaceOrder()
                printf("\n========== FUNCTION 1: PlaceOrder() ==========\n");
                
                Order new_order;
                printf("Enter Order ID: ");
                scanf("%d", &new_order.order_id);
                clear_input_buffer();
                
                printf("Enter number of items (max %d): ", MAX_ITEMS_PER_ORDER);
                scanf("%d", &new_order.num_items);
                clear_input_buffer();
                
                if (new_order.num_items < 1 || new_order.num_items > MAX_ITEMS_PER_ORDER) {
                    printf("[ERROR] Invalid number of items!\n");
                    break;
                }
                
                initialize_list(&new_order.picked_items);
                
                printf("\nAvailable Locations:\n");
                for (int i = 1; i < warehouse_graph.num_locations; i++) {
                    printf("  %d - %s\n", i, warehouse_graph.locations[i].name);
                }
                
                for (int i = 0; i < new_order.num_items; i++) {
                    printf("\n--- Item %d ---\n", i + 1);
                    printf("Item ID: ");
                    scanf("%d", &new_order.item_ids[i]);
                    clear_input_buffer();
                    
                    printf("Item Name: ");
                    fgets(new_order.item_names[i], 50, stdin);
                    new_order.item_names[i][strcspn(new_order.item_names[i], "\n")] = 0;
                    
                    printf("Location ID (1-%d): ", warehouse_graph.num_locations - 1);
                    scanf("%d", &new_order.item_locations[i]);
                    clear_input_buffer();
                }
                
                PlaceOrder(&order_queue, new_order);
                break;
            }
            
            case 2: { // DispatchPicker()
                printf("\n========== FUNCTION 2: DispatchPicker() ==========\n");
                
                if (order_in_processing) {
                    printf("\n[WARNING] Order %d is already being processed!\n", 
                           current_processing_order.order_id);
                    printf("Please complete current order first.\n");
                    break;
                }
                
                if (DispatchPicker(&order_queue, &current_processing_order, &warehouse_graph)) {
                    order_in_processing = true;
                    printf("\nOrder Details:\n");
                    printf("  Order ID: %d\n", current_processing_order.order_id);
                    printf("  Total Items: %d\n", current_processing_order.num_items);
                    printf("\nItems to Pick:\n");
                    for (int i = 0; i < current_processing_order.num_items; i++) {
                        printf("  %d. %s (ID: %d) at Location %d\n", 
                               i + 1, 
                               current_processing_order.item_names[i],
                               current_processing_order.item_ids[i],
                               current_processing_order.item_locations[i]);
                    }
                }
                break;
            }
            
            case 3: { // PickItem()
                printf("\n========== FUNCTION 3: PickItem() ==========\n");
                
                if (!order_in_processing) {
                    printf("\n[ERROR] No order is being processed!\n");
                    printf("Please use DispatchPicker() first (Option 2).\n");
                    break;
                }
                
                printf("Order ID: %d\n", current_processing_order.order_id);
                printf("Items already picked: %d / %d\n", 
                       current_processing_order.picked_items.count,
                       current_processing_order.num_items);
                
                printf("\nRemaining Items:\n");
                for (int i = 0; i < current_processing_order.num_items; i++) {
                    printf("  %d. %s (ID: %d) at Location %d\n", 
                           i + 1,
                           current_processing_order.item_names[i],
                           current_processing_order.item_ids[i],
                           current_processing_order.item_locations[i]);
                }
                
                printf("\nEnter item number to pick (1-%d): ", current_processing_order.num_items);
                int item_choice;
                scanf("%d", &item_choice);
                clear_input_buffer();
                
                if (item_choice < 1 || item_choice > current_processing_order.num_items) {
                    printf("[ERROR] Invalid selection!\n");
                    break;
                }
                
                int idx = item_choice - 1;
                PickItem(&current_processing_order, &packing_stack,
                        current_processing_order.item_ids[idx],
                        current_processing_order.item_locations[idx],
                        current_processing_order.item_names[idx]);
                break;
            }
            
            case 4: { // UnpackBox()
                printf("\n========== FUNCTION 4: UnpackBox() ==========\n");
                
                if (!order_in_processing) {
                    printf("\n[ERROR] No order is being processed!\n");
                    break;
                }
                
                Item unpacked_item;
                if (UnpackBox(&packing_stack, &unpacked_item)) {
                    printf("\n--- Item Details ---\n");
                    printf("Item ID: %d\n", unpacked_item.item_id);
                    printf("Name: %s\n", unpacked_item.name);
                    printf("Location: %d\n", unpacked_item.location_id);
                    
                    // Check if all items are processed
                    if (packing_stack.top == NULL && 
                        current_processing_order.picked_items.count == current_processing_order.num_items) {
                        printf("\n[INFO] All items processed for Order %d!\n", 
                               current_processing_order.order_id);
                        printf("Order fulfillment complete.\n");
                        
                        // Cleanup
                        Item *curr = current_processing_order.picked_items.head;
                        while (curr != NULL) {
                            Item *temp = curr;
                            curr = curr->next;
                            free(temp);
                        }
                        order_in_processing = false;
                    }
                }
                break;
            }
            
            case 5: { // TrackOrderFlow()
                printf("\n========== FUNCTION 5: TrackOrderFlow() ==========\n");
                
                if (!order_in_processing) {
                    printf("\n[ERROR] No order is being processed!\n");
                    break;
                }
                
                TrackOrderFlow(current_processing_order);
                break;
            }
            
            case 6: { // RouteOptimizer()
                printf("\n========== FUNCTION 6: RouteOptimizer() ==========\n");
                
                if (!order_in_processing) {
                    printf("\n[ERROR] No order is being processed!\n");
                    printf("Please use DispatchPicker() first (Option 2).\n");
                    break;
                }
                
                RouteOptimizer(&warehouse_graph, &current_processing_order);
                break;
            }
            
            case 7: { // PackingValidation()
                printf("\n========== FUNCTION 7: PackingValidation() ==========\n");
                
                if (!order_in_processing) {
                    printf("\n[ERROR] No order is being processed!\n");
                    printf("Please use DispatchPicker() first (Option 2).\n");
                    break;
                }
                
                bool validation_result = PackingValidation(&current_processing_order, &packing_stack);
                if (validation_result) {
                    printf("\n[INFO] Order validation passed. Ready for shipping!\n");
                } else {
                    printf("\n[WARNING] Order validation failed. Please check items.\n");
                }
                break;
            }
            
            case 0:
                printf("\n========================================================\n");
                printf("         Thank you for using the system!                \n");
                printf("              Exiting program...                        \n");
                printf("========================================================\n\n");
                
                // Cleanup
                if (order_in_processing) {
                    Item *curr = current_processing_order.picked_items.head;
                    while (curr != NULL) {
                        Item *temp = curr;
                        curr = curr->next;
                        free(temp);
                    }
                    
                    curr = packing_stack.top;
                    while (curr != NULL) {
                        Item *temp = curr;
                        curr = curr->next;
                        free(temp);
                    }
                }
                
                return 0;
                
            default:
                printf("\n[ERROR] Invalid choice! Please select 0-7.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
    }
    
    return 0;
}