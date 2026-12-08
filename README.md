# Pirates in the Caribbeans

## 1. Project Overview

**Pirates in the Caribbeans** is a two-phase project developed as part of the Data Structures course at the Technion – Israel Institute of Technology in 2024.

The project uses a variety of data structures, including AVL trees, doubly linked lists, dynamic hash tables, and Union-Find, to implement a system that manages information about pirates, ships, fleets, and treasure in the Caribbean.

The main focus of the project is designing and implementing data structures that support the required operations while meeting specified time and space complexity requirements.

## 2. Project Purpose

The project was designed to provide an implementation of a defined API for managing pirates, ships, and fleets. It demonstrates how different data structures can be combined and extended with additional information and functionality to support complex operations efficiently.

The project is divided into two phases:

- **Phase 1 – Ships and Pirates:** Manages ships and their pirates using AVL trees and doubly linked lists.
- **Phase 2 – Fleets and Union-Find:** Manages fleets and their pirates using dynamic hash tables and a ranked Union-Find structure.

---

## 3. Data Structures and Implementation

### Phase 1 – Ships and Pirates

The first phase manages an ocean containing ships and pirates. The implementation uses AVL trees and doubly linked lists to maintain the data and support the required operations efficiently.

#### Ocean

The `Ocean` structure contains two AVL trees:

- A tree of ships, sorted by their unique ship IDs.
- A tree of pirates, sorted by their unique pirate IDs.

#### PirateKey

`PirateKey` stores a pirate's coin count and unique ID. It is used as the key for the AVL tree that stores the pirates belonging to a ship.

The structure implements comparison methods with two levels of ordering:

1. Primary comparison by the number of coins.
2. Secondary comparison by the pirate's unique ID.

#### AVLNode and AVLTree

- **AVLNode:** Represents a node in an AVL tree. Each node contains pointers to its left and right children, a key, a pointer to the stored information, and its height.
- **AVLTree:** Implements an AVL tree, as studied in the course. It maintains a root pointer and the tree size, and supports insertion, removal, and search operations.

**Time Complexity:**

- Insertion, search, and removal: \(O(\log n)\), based on the height of the AVL tree.

#### ListNode and List

- **ListNode:** Represents a node in a doubly linked list. Each node contains pointers to the previous and next nodes, as well as the pirate's coin count and unique ID.
- **List:** Implements a doubly linked list that supports inserting and removing elements at both ends, searching for an element, and removing a specific element. The list maintains the order of pirates on a ship.

**Time Complexity:**

- Insertion or removal at the beginning or end: \(O(1)\), using pointers to the head and tail.
- Search: \(O(n)\), where \(n\) is the number of elements in the list.
- Removal of a specific element: \(O(1)\), given a pointer to the node.

#### Ship

The `Ship` structure provides methods for adding and removing pirates, in addition to its constructor and destructor.

It contains:

- An AVL tree of pirates, using `PirateKey` objects as keys.
- The number of pirates currently on the ship.
- The number of cannons.
- The ID of the richest pirate on the ship.
- A doubly linked list of pirates, using `ListNode` objects.
- A numeric field representing the accumulated treasure earned by the ship during battles, for an individual pirate on board.
- The ship's unique ID.

#### Pirate

The `Pirate` structure has a trivial constructor and destructor and contains:

- A pointer to the ship the pirate currently belongs to.
- The pirate's coin count.
- The pirate's unique ID.
- A pointer to the pirate's corresponding node in the doubly linked list of its ship.

#### Ocean Operations

The following operations are implemented by the `Ocean` structure. \(n\) represents the number of pirates, and \(m\) represents the number of ships.

| Operation | Description | Time Complexity |
|---|---|---|
| `Ocean()` | Initializes two empty AVL trees: one for ships and one for pirates. | \(O(1)\) |
| `~Ocean()` | Destroys both trees using postorder traversal. | \(O(n+m)\) |
| `add_ship(shipId, cannons)` | Validates the parameters, creates a ship, and inserts it into the ocean's ship AVL tree. | \(O(\log m)\) |
| `remove_ship(shipId)` | Searches for the ship and removes it only if it exists and has no pirates on board. | \(O(\log m)\) |
| `add_pirate(pirateId, shipId, treasure)` | Validates the parameters and checks that the pirate and ship IDs are valid. Inserts the pirate into the ocean's pirate tree and the relevant ship's data structures. Updates the ship's pirate count and richest pirate. | \(O(\log n+\log m)\) |
| `remove_pirate(pirateId)` | Finds the pirate, removes it from the ocean's pirate tree, its ship's AVL tree, and its ship's linked list. Updates the ship's pirate count and richest pirate. | \(O(\log n)\) |
| `treason(sourceShipId, destShipId)` | Moves the last pirate in the source ship's linked list to the destination ship. Updates the pirate's treasure to account for the accumulated treasure earned while aboard the source ship. | \(O(\log n+\log m)\) |
| `update_pirate_treasure(pirateId, change)` | Updates a pirate's treasure. The pirate is removed from its ship's AVL tree and reinserted with the updated key. The ship's richest pirate is updated accordingly. | \(O(\log n)\) |
| `get_treasure(pirateId)` | Returns the pirate's current treasure, including the treasure accumulated by its ship during battles. | \(O(\log n)\) |
| `get_cannons(shipId)` | Returns the number of cannons belonging to the specified ship. | \(O(\log m)\) |
| `get_richest_pirate(shipId)` | Returns the ID of the richest pirate on the specified ship. | \(O(\log m)\) |
| `ships_battle(shipId1, shipId2)` | Compares the ships according to the assignment's battle rules and updates their accumulated treasure fields according to the result. | \(O(\log m)\) |

#### Implementation Details

- Each ship maintains its own AVL tree of pirates, ordered by their adjusted treasure and unique ID. The adjusted treasure is calculated by subtracting the treasure accumulated by the ship from the pirate's original treasure.
- Each ship also maintains a doubly linked list representing the order in which pirates joined it. This allows the `treason` operation to identify and remove the last pirate efficiently.
- The richest pirate is maintained using the rightmost node of the ship's AVL tree, which represents the maximum key according to the comparison rules.
- When a pirate moves between ships, its accumulated treasure is incorporated into its personal treasure before it is added to the destination ship.

---

### Phase 2 – Fleets and Union-Find

The second phase extends the system to manage fleets and their pirates. It introduces dynamic hash tables and a ranked Union-Find structure to efficiently manage fleet membership and operations between fleets.

#### Oceans

The `Oceans` structure contains:

- A dynamic hash table storing fleets that have been removed from the system.
- A Union-Find structure in which the sets represent fleets and the elements represent pirates.

Two additional dynamic hash tables are maintained by the Union-Find implementation: one for pirates and one for fleets.

#### Fleet

Each `Fleet` object contains:

- A unique ID.
- The number of pirates belonging to the fleet.
- The number of ships belonging to the fleet.
- A pointer to the root of its corresponding tree in the Union-Find forest.

#### Pirate

Each `Pirate` object contains:

- A unique ID.
- The pirate's coin count.
- A pointer to its corresponding node in the Union-Find forest.

#### Dynamic Hash Table

The dynamic hash table uses a single hash function with uniform distribution. It stores elements in array buckets using AVL trees, implementing a variation of **chain hashing**.

Elements within each AVL tree are sorted by their unique IDs. Separate tables are maintained for fleets and pirates.

The table is dynamic and uses a predefined load factor \(\alpha\). After each insertion, the load factor, the total number of elements in the table, and the number of elements in the relevant bucket are checked. If necessary, the array is resized and its elements are rehashed.

The structure also maintains a numeric field representing the total number of elements currently stored in the table.

**Supported Operations:**

Insertion, removal, and search are performed by applying the hash function, accessing the corresponding bucket, and performing the required operation on its AVL tree.

**Time Complexity:**

- Insertion and removal: \(O(1)\) amortized on average over the input, including possible resizing and rehashing.
- Search: \(O(1)\) on average over the input, assuming uniform hash distribution and tree-based chaining.

#### Union-Find Node

Each Union-Find node represents a pirate and contains:

- The pirate's unique ID.
- A rank field.
- A pointer to its parent node.

Each tree in the Union-Find forest represents a fleet.

#### Ranked Union-Find

The Union-Find structure follows the fourth implementation studied in the course: a forest of rooted trees with path compression and union by size.

The implementation uses:

- Two dynamic hash tables: one for pirates and one for fleets.
- A forest of Union-Find nodes representing the relationship between pirates and fleets.

The implementation follows the Union-Find structure studied in the lectures and tutorials.

**Supported Operations:**

- **Adding a Set (Fleet):** A fleet is inserted into the fleet hash table with its unique ID, one ship, and zero pirates. Its corresponding Union-Find set is initially empty, represented by a null root pointer.

- **Union – Merging Fleets:** The two fleets are located through the fleet hash table. Their corresponding Union-Find trees are merged by making the root of the second tree point to the root of the first. The root's rank and the number of pirates belonging to the resulting fleet are updated accordingly.

- **Union – Adding an Element (Pirate):** A pirate is inserted into the pirate hash table with its unique ID and initial coin count of zero. A new Union-Find node is created for the pirate with an initial rank of one. The new singleton set is then merged with the set representing the fleet to which the pirate belongs.

- **Find – Retrieving a Pirate's Fleet:** The pirate is located in the pirate hash table, and its corresponding Union-Find node is accessed. The algorithm follows parent pointers until it reaches the root, which identifies the pirate's fleet. Path compression is then performed along the traversed path, making each node point directly to the root.

  The path compression implementation updates the ranks while traversing the path:

  1. Initialize a variable `curr` to the rank of the starting node, calculated during the initial upward traversal.
  2. Set `curr_node` to the pirate's node.
  3. Update the current node's rank using `degree = degree - 1 + curr`, and update `curr = curr - degree`.
  4. Save the current parent in a temporary pointer, update the current node's parent to the root, and continue traversing using the saved parent.

**Time Complexity:**

- `find` and `union`: \(O(\log^* n)\) amortized on average over the input, as studied in the course.
- Adding a set: \(O(1)\) amortized on average over the input, due to insertion into the dynamic hash table.

#### AVLNode and AVLTree

The dynamic hash table uses AVL trees to store elements within its buckets.

- **AVLNode:** Contains pointers to its left and right children, a key, a pointer to the stored information, and its height.
- **AVLTree:** Maintains a root pointer and tree size, and supports insertion, removal, and search.

**Time Complexity:**

- Insertion, search, and removal: \(O(\log n)\), based on the height of the AVL tree.

#### Oceans Operations

The following operations are implemented by the `Oceans` structure. \(n\) represents the number of pirates, and \(m\) represents the number of fleets.

| Operation | Description | Time Complexity |
|---|---|---|
| `Oceans()` | Initializes an empty Union-Find structure and empty dynamic hash tables. | \(O(1)\) |
| `~Oceans()` | Destroys the Union-Find structure and dynamic hash tables. Tree nodes are destroyed using postorder traversal. | \(O(n+m)\) |
| `add_fleet(fleetId)` | Adds a new fleet as an empty set in the Union-Find structure. | \(O(1)\) amortized, on average |
| `add_pirate(pirateId, fleetId)` | Adds a pirate as an element to the Union-Find structure and associates it with the specified fleet. | \(O(\log^* m)\) amortized, on average |
| `pay_pirate(pirateId, salary)` | Finds the pirate in the dynamic hash table and updates its coin count. | \(O(1)\) average |
| `num_ships_for_fleet(fleetId)` | Finds the fleet in the dynamic hash table and returns its number of ships. | \(O(1)\) average |
| `get_pirate_money(pirateId)` | Finds the pirate in the dynamic hash table and returns its coin count. | \(O(1)\) average |
| `unite_fleets(fleetId1, fleetId2)` | Merges the two fleets using Union-Find. The fleet with the larger ID becomes the representative fleet. Its ship and pirate counts are updated, and the fleet with the smaller ID is removed from the active fleet hash table and inserted into the hash table of removed fleets. | \(O(\log^* m)\) amortized, on average |
| `pirate_argument(pirateId1, pirateId2)` | Finds the fleets to which the two pirates belong. If they belong to the same fleet, their ranks are compared and their coin counts are updated: the pirate with the higher rank receives the difference between the ranks, while the other pirate loses the same amount. | \(O(\log^* m)\) amortized, on average |

### Space Complexity

At any given time, the implementation maintains:

- A dynamic hash table for pirates.
- A dynamic hash table for active fleets.
- A dynamic hash table for removed fleets.
- A Union-Find forest whose nodes represent the partition of pirates into fleets.

For \(n\) pirates and \(m\) fleets, the total space complexity is:

\[
O(2n+m)=O(n+m)
\]

---

## 4. Team and Personal Contribution

Developed collaboratively with **Sondos Taha** ([GitHub](https://github.com/SondosAhmedTaha)).

We designed the overall structure of both phases together and collaborated on the implementation, debugging, and testing of the project.

The project was implemented as an API interface: the provided header exposes the functions that another team can use to integrate the implementation into its own code.

## 5. Technologies

- **Programming language:** C++
- **Data structures:** Custom implementations of AVL trees, doubly linked lists, dynamic hash tables, and Union-Find.
- **Libraries and frameworks:** No STL data structures were used; the required data structures were implemented as part of the project.
- **External services and databases:** None.

## 6. Technical Challenges

One of the main challenges was selecting the appropriate data structures and determining which additional information each structure needed to maintain. We also had to design algorithms that satisfied the assignment's time and space complexity requirements. This required brainstorming, discussing alternative approaches, and carefully choosing the most suitable data structures and algorithms.

Another challenge was implementing the data structures ourselves. Rather than using simple, generic implementations, we had to extend them with additional fields and functionality to meet the project's specific requirements. This required understanding how the structures work internally and adapting them to support the required operations efficiently.

## 7. Testing and Results

The project was tested through both manual testing and automated tests.

We also performed performance testing to evaluate the implementation against the required time and space complexity constraints. The project passed all the tests and performance requirements alongside the official course tests.

## 8. Development and Build

The project implements an API interface. The header file (`.h`) can be included by another program to access the functions exposed by the implementation.

The project is intended to be integrated with another team's code through this interface, rather than serving as a standalone application.

## 9. Publication and Ownership

The code in the repository consists of code implemented and developed by me and my teammate.


## 10. Portfolio Goals and Skills Demonstrated

This project strengthened my understanding of how data structures work internally and of the implementation effort required to make them functional and efficient.

It also provided experience in:

- Implementing data structures rather than relying on existing library implementations.
- Combining multiple data structures to support complex operations.
- Designing algorithms with explicit time and space complexity requirements.
- Maintaining additional information within data structures to support efficient queries and updates.
- Collaborating with a teammate on design, implementation, debugging, and testing.
- Developing an API interface intended to be integrated into another team's code.

One aspect I particularly valued was working on a component that was designed to serve as an interface for another team. This provided experience in developing a well-defined implementation that other developers could integrate into their own work.
