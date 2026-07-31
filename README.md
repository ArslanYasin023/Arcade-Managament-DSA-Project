# Game Arcade Token & Session Management System

A console-based C++ application that manages an arcade's zones, machines, token requests, and game sessions using custom-built data structures — a binary search tree, a priority queue, and a stack.

## Overview

This project simulates the backend operations of a game arcade: organizing machines into zones, handling player token requests with priority-based queuing, assigning machines to players, and tracking session history. It's built from the ground up using linked data structures rather than the C++ Standard Library containers, making it a strong demonstration of core data structures and algorithms concepts.

## Features

- **Zone & Machine Management**
  - Arcade zones are organized in a Binary Search Tree (BST), sorted alphabetically by zone name
  - Each zone holds its own linked list of machines
  - View all machines of a specific game type across all zones
  - Display real-time machine status (Available / In Use) per zone

- **Token Request Handling**
  - Players submit token requests specifying game type, duration, and priority (Regular or VIP)
  - Requests are managed in a **priority queue**, with VIP requests served before Regular ones
  - View the full pending request queue at any time

- **Machine Assignment**
  - Processes the top request in the queue and searches the zone tree for the first available machine matching the requested game type
  - Automatically marks the machine "In Use" and starts a session upon successful assignment

- **Session Management**
  - Active/completed sessions are tracked in a **stack** (most recent session on top)
  - Start a session directly, cancel the most recent session, or view full session history

- **Head Admin Panel**
  - Password-protected admin menu for extending the system
  - Add new machines to existing zones
  - Add new zones to the arcade

## Architecture & Design

| Component | Data Structure | Purpose |
|---|---|---|
| `Tree` / `Tree_Node` | Binary Search Tree | Organizes arcade zones by name; each node holds a linked list of machines |
| `Machine` | Singly Linked List node | Represents an individual arcade machine (ID, game type, token type, status) |
| `Queue` / `TokenReq` | Priority Queue (sorted linked list) | Manages pending token requests, prioritizing VIP over Regular |
| `Stack` / `Session` | Stack (linked list, LIFO) | Tracks game session history; supports push (start), pop (cancel), and display |

**Concepts demonstrated:**
- Binary Search Trees (insertion, in-order traversal, recursive search)
- Priority Queues (custom insertion-order logic based on priority)
- Stacks (LIFO session tracking)
- Linked Lists (used internally within tree nodes and other structures)
- Recursion (BST traversal and recursive machine assignment)


**Typical workflow:**
1. Add a token request for a player (option 3), specifying game type, duration, and priority
2. Process the request (option 4) — the system finds and assigns an available matching machine
3. View the session history (option 8) to confirm the session was recorded
4. Cancel a session if needed (option 7)
5. Use the Head Admin panel (option 9) to add new machines or zones as the arcade grows

### Head Admin Access
Option 9 requires a password (hardcoded in the source) to add machines or zones from the admin submenu.

## Limitations

- Admin password is hardcoded in source code (not secure for real-world use)
- No data persistence between program runs — all zones, machines, requests, and sessions reset on exit
- No removal of zones or machines once added
- No validation preventing duplicate zone names or machine IDs
- Manual "Start Game Session" (option 6) bypasses the token request/assignment flow entirely


## Author

Arsalan Yasin

## License

This project is provided as-is for educational purposes.
