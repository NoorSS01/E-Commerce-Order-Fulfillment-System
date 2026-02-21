E-Commerce Order Fulfillment System

This mini-project is my submission for UE24CS252A (DSA Lab). It ties together the required data structures—queue, graph, linked list, and stack—to simulate how a warehouse moves an order from placement to final packing validation.

Project Snapshot
- Language: C (tested with GCC 13 on Windows)
- Entry point: 'main.c'
- Supporting module: 'functions.c'
- Shared header: 'ecommerce.h'
- Build output: 'ecommerce.exe'

Functionalities Covered
1 'PlaceOrder()' Circular queue Enqueue a new order and initialize its linked list
2  DispatchPicker() Queue + graph Dequeue the next order and compute a BFS-based optimal picking route 
3 'PickItem()' Linked list + stack Log a picked item and push it onto the packing stack
 4 UnpackBox() Stack Pop the most recent item for QC
5 TrackOrderFlow() Linked list Show the pick history (most recent first)
6 RouteOptimizer() Graph Greedy nearest-neighbour pass using BFS distances for all remaining locations
 7 PackingValidation() Linked list + stack Cross-check stack contents against the original order before sealing

 Building the Project :
1. Make sure GCC is available (MinGW or WSL works). The commands below assume PowerShell on Windows.
2. From the project root, run:
   ```powershell
   cd "c:/Users/mdnoo/OneDrive/Desktop/DSA-miniproject"
   gcc -o ecommerce.exe main.c functions.c
   ```
3. The executable `ecommerce.exe` will appear next to the source files.

Running the Program :-
Launch the binary and follow the on-screen menu:
```powershell
cd "c:/Users/mdnoo/OneDrive/Desktop/DSA-miniproject"
./ecommerce.exe
```
Keep inputs within the printed limits ('MAX_ITEMS_PER_ORDER', 'MAX_QUEUE_SIZE'). Every prompt is guarded with validation and 'clear_input_buffer()' cleans up stray characters.

Typical Workflow for Review Day
1.Place an order option 1 by entering the order ID, number of items, and item/location details.
2 Dispatch the picker (Option2). This prints the BFS route and moves the order into the processing state.
3 Pick items option 3 until the linked-list count matches the order size. Each pick also pushes to the packing stack.
4 Unpack (option 4) if you want to simulate QC; otherwise skip to tracking or validation.
5 Track order flow(Option 5) for the audit trail.
6 Run RouteOptimizer (option 6) if the reviewer wants the stand-alone route calculation.
7 Perform PackingValidation (option 7) before sealing. It compares counts and IDs between the original request, linked list, and stack.
8 Exit (option  0). The program frees all allocated nodes before closing.

Troubleshooting Notes :
- If you enter an invalid value, the program prints '[ERROR]' and reprompts. Press Enter to continue when asked.
- The graph currently has five locations (Packing Station + four aisles). Distances are symmetric and stored in 'initialize_graph()'.
- You can tweak limits such as 'MAX_ITEMS_PER_ORDER' in 'ecommerce.h' if your reviewers request bigger demos.

That’s everything the evaluation form asked for: full source, this README (with run instructions), and the compiled binary if they need it.
