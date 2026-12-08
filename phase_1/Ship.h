#ifndef CODE_SHIP_H
#define CODE_SHIP_H
#include "avl_tree.h"
#include "List.h"
#include "wet1util.h"
#include <memory>

class Pirate;
class Ship {
public:
    AVLTree<Pirate_key, Pirate>* Ship_Pirates;
    int num_Pirates =0;
    int num_Cannons =0;
    int MaxPirate_id;
    List* List_Pirates; //the node has id, treasure feilds
    int winned_coins = 0;
    int shipID;

    Ship() = default;
    Ship(int id, int cannons);
    ~Ship();
    StatusType add_pirate_ToShip(int pirateId, int treasure, std::shared_ptr<Pirate> pir);
    StatusType Remove_pirate_FromShip(int pirateId, int treasure, std::shared_ptr<Pirate> pir);
};


class Pirate{
public:
    std::weak_ptr<Ship> ship;
    int treasure;
    int pirateId;
    list_node* node = nullptr; // DELETE THIS ITEM ONLY WHEN DELETING THE PIRATE - UPDATE THE NEXT/AS NEEDED

    Pirate(int treasure, int id, std::shared_ptr<Ship> ship) : ship(ship),treasure(treasure), pirateId(id), node(nullptr) {
        node = new list_node(id,treasure);
    }
    ~Pirate() {
        delete node;
        node = nullptr;
    }
};


#endif //CODE_SHIP_H
