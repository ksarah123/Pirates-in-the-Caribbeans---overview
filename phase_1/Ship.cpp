//
// Created by sondo on 7/12/2024.
//

#include "Ship.h"

Ship:: Ship(int id, int cannons){

    num_Cannons = cannons;
    shipID = id;
    Ship_Pirates = new AVLTree<Pirate_key,Pirate>();
    num_Pirates = 0;
    List_Pirates = new List();
    winned_coins = 0;
    MaxPirate_id = 0;
}

Ship::~Ship(){

    delete this->Ship_Pirates;
    delete this->List_Pirates;
    this->Ship_Pirates = nullptr;
    this->List_Pirates = nullptr;
}


//the treasure value is the updated one regarding the ship
StatusType Ship:: add_pirate_ToShip(int pirateId, int treasure, std::shared_ptr<Pirate> pir){
    //FOR THE NODE IN THE LIST UPDATE THE NEXT AND THE PREV, DO NOT DELETE NOR MAKE A NEW ITEM
    try {

        std::shared_ptr<Pirate> pirate_ptr = pir;

        //create a new key for the node, add the pirate to the ships tree
        Pirate_key new_key = Pirate_key(treasure, pirateId);
        this->Ship_Pirates->insert(pirate_ptr, new_key);

        //update the number of the pirates, the richest pirate, and the list
        this->num_Pirates++;
        this->MaxPirate_id = this->Ship_Pirates->get_max()->key.id;
        this->List_Pirates->push_head(pirate_ptr->node);
        return StatusType::SUCCESS;

    } catch(const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}
//it returns the pir with correct treasure
StatusType Ship::Remove_pirate_FromShip(int pirateId, int treasure, std::shared_ptr<Pirate> pir){
    //FOR THE NODE IN THE LIST UPDATE THE NEXT ANF THE PREV, DO NOT DELETE NOR MAKE A NEW ITEM
    try {
        //creating a key to find the pirate
        Pirate_key key = Pirate_key(treasure, pirateId);
        this->Ship_Pirates->remove(key);
        //update the number of pirates, the richest pirate, and the list
        //also updating the pirates treasure (regarding the ships treasure)
        this->num_Pirates--;
        if (this->num_Pirates == 0){
            this->MaxPirate_id = 0;
        } else {
            this->MaxPirate_id = this->Ship_Pirates->get_max()->key.id;
        }
        //update the treasure
        pir->treasure = pir->treasure + this->winned_coins;
        pir->node->treasure = pir->treasure;
        this->List_Pirates->remove_node(pir->node);

        return StatusType::SUCCESS;

    } catch(const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}
