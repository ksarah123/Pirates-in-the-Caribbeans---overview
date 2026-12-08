#include "pirates24b1.h"

using namespace std;

Ocean::Ocean()
{
    ships = new AVLTree<int,Ship>;
    Pirates = new AVLTree<int, Pirate>;
}

//_________________________________________________________
//AVL IS SUPPOSED TO DELETE THE NODES AND THE DATA
//_________________________________________________________
Ocean::~Ocean()
{
    delete this->ships;
    delete this->Pirates;
    this->ships = nullptr;
    this->Pirates = nullptr;
}

StatusType Ocean::add_ship(int shipId, int cannons)
{
    try {
        if(shipId<=0 || cannons<0) { return StatusType::INVALID_INPUT; }
        if(ships->Is_exist(shipId)) { return StatusType::FAILURE; }

        std::shared_ptr<Ship> ship_ptr;

        ship_ptr = std::make_shared<Ship>(shipId,cannons);
        ships->insert(ship_ptr, shipId);
        return StatusType::SUCCESS;
    }
    catch (const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;
    }
    catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}

StatusType Ocean::remove_ship(int shipId)
{
    try{
        if(shipId <=0) { return StatusType::INVALID_INPUT; }
        if(!ships->Is_exist(shipId)) { return StatusType::FAILURE; }

        shared_ptr<Ship> ship_ptr;
        ship_ptr = ships->find(shipId);
        if(ship_ptr->num_Pirates!=0) { return StatusType::FAILURE; }

        ships->remove(shipId);
        return StatusType::SUCCESS;

    } catch (const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;
    }
    catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}

StatusType Ocean::add_pirate(int pirateId, int shipId, int treasure) // I recommend  to use add pirate to ship
{
    try {
        //check input, if the ship exists, if the pirate exists
        if (pirateId <= 0 || shipId <= 0) { return StatusType::INVALID_INPUT; }
        if(!ships->Is_exist(shipId)) { return StatusType::FAILURE; }

        shared_ptr<Pirate> pirate_ptr;
        shared_ptr<Ship> ship_ptr;
        ship_ptr = ships->find(shipId);
        if (Pirates->Is_exist(pirateId)) { return StatusType::FAILURE; }

        //create new pirate *updated treasure*
        pirate_ptr = make_shared<Pirate>(treasure-ship_ptr->winned_coins ,pirateId, ship_ptr);
        pirate_ptr->ship = ship_ptr;
        //add pirate to the oceans tree
        this->Pirates->insert(pirate_ptr ,pirateId);
        //add pirate to the ship
        StatusType status = ship_ptr->add_pirate_ToShip(pirateId, treasure-ship_ptr->winned_coins, pirate_ptr);
        return status;

    } catch(const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}

//in this function the pirate is deleted
StatusType Ocean::remove_pirate(int pirateId)
{
    try {
        //check input, if the pirate exists in the oceans tree
        if (pirateId <= 0) { return StatusType::INVALID_INPUT; }
        if (!this->Pirates->Is_exist(pirateId)) { return StatusType::FAILURE; }

        //get the pirate before deleted
        std::shared_ptr<Pirate> pirate_ptr;
        pirate_ptr = this->Pirates->find(pirateId);
        //remove from the oceans tree
        this->Pirates->remove(pirateId);
        //remove from the ships tree
        shared_ptr<Ship> locked_ship = pirate_ptr->ship.lock();
        Pirate_key key = Pirate_key(pirate_ptr->treasure, pirateId);
        if (!locked_ship->Ship_Pirates->Is_exist(key)) { return StatusType::FAILURE; }
        StatusType status = locked_ship->Remove_pirate_FromShip(pirateId, pirate_ptr->treasure, pirate_ptr);
        if (status != StatusType::SUCCESS) { return status; }

        return StatusType::SUCCESS;

    } catch(const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}



StatusType Ocean::treason(int sourceShipId, int destShipId)
{
    try{
        //check input, if the ships exist
        if(sourceShipId <=0 ||destShipId <=0 || destShipId == sourceShipId)
            return  StatusType::INVALID_INPUT;
        if(!ships->Is_exist(sourceShipId) || !ships->Is_exist(destShipId)){
            return StatusType::FAILURE;
        }

        //get the ships, make sure that source ship is not empty
        shared_ptr<Ship> source_ship = ships->find(sourceShipId);
        shared_ptr<Ship> Dest_ship = ships->find(destShipId);
        if(source_ship->num_Pirates == 0)
            return StatusType::FAILURE;

        //get the node, and the pirate, remove the pirate from source ship
        list_node* to_move = source_ship->List_Pirates->pop_tail();
        shared_ptr<Pirate> curr_pir = Pirates->find(to_move->id);
        StatusType st = source_ship->Remove_pirate_FromShip(to_move->id,to_move->treasure, curr_pir);
        if(st!=StatusType::SUCCESS)
            return st;

        //move the pirate to dist ship (update the related feilds)
        curr_pir->ship = Dest_ship;
        curr_pir->treasure = curr_pir->treasure- Dest_ship->winned_coins;
        curr_pir->node->treasure = curr_pir->treasure;
        st = Dest_ship->add_pirate_ToShip(curr_pir->pirateId,curr_pir->treasure,curr_pir);

        if(st!=StatusType::SUCCESS)
            return st;

        return StatusType::SUCCESS;
    }
    catch (const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;
    }catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}

StatusType Ocean::update_pirate_treasure(int pirateId, int change)
{
    try{
        //check input
        if(pirateId <=0) { return StatusType::INVALID_INPUT; }
        if(!Pirates->Is_exist(pirateId)) { return StatusType::FAILURE; }

        //get the pirate from the oceans tree
        shared_ptr<Pirate> curr_pir = Pirates->find(pirateId);
        Pirate_key key = Pirate_key(curr_pir->treasure, pirateId);
        shared_ptr<Ship> curr_ship = curr_pir->ship.lock();

        //remove the pirate from the ship, then add it with changed treasure
        curr_ship->Ship_Pirates->remove(key);
        //update treasure
        curr_pir->treasure = curr_pir->treasure + change;
        curr_pir->node->treasure = curr_pir->treasure;
        //add the pirate again to the tree
        key.treasure = curr_pir->treasure;
        curr_ship->Ship_Pirates->insert(curr_pir,key);

        //update the richest pirate
        curr_ship->MaxPirate_id = curr_ship->Ship_Pirates->get_max()->key.id;

        return StatusType::SUCCESS;

    }catch(const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;
    }catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}

output_t<int> Ocean::get_treasure(int pirateId)
{
    try{
        //check input, if the pirate exists
        if(pirateId <=0) { return StatusType::INVALID_INPUT; }
        if(!Pirates->Is_exist(pirateId)) { return StatusType::FAILURE; }

        //get the pirate from the oceans tree, and return its treasure (with the ships treasure)
        shared_ptr<Pirate> curr_pir = Pirates->find(pirateId);
        shared_ptr<Ship> locked_ship = curr_pir->ship.lock();
        return curr_pir->treasure + locked_ship->winned_coins;

    }catch(const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;
    }catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}

output_t<int> Ocean::get_cannons(int shipId)
{
    try{
        //check input, if the ship exists
        if(shipId <=0) { return StatusType::INVALID_INPUT; }
        if(!ships->Is_exist(shipId)) { return StatusType::FAILURE; }

        //get the ship from the oceans tree, and return the cannons
        shared_ptr<Ship> curr_ship = ships->find(shipId);
        return curr_ship->num_Cannons;
    }
    catch(const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;
    }catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}

output_t<int> Ocean::get_richest_pirate(int shipId)
{
    try{
        //check the input, if the ship exists
        if(shipId <=0) { return StatusType::INVALID_INPUT; }
        if(!ships->Is_exist(shipId)) { return StatusType::FAILURE; }

        //get the ship from the oceans tree, check if there are no pirates, return richest pirate
        shared_ptr<Ship> curr_ship = ships->find(shipId);
        if (curr_ship->num_Pirates == 0 ) { return StatusType::FAILURE; }
        return curr_ship->MaxPirate_id;

    }catch(const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;
    }catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}

StatusType Ocean::ships_battle(int shipId1,int shipId2)
{
    try{
        //check input
        if(shipId1 <=0 || shipId2 <=0 ||shipId1==shipId2) { return StatusType::INVALID_INPUT; }
        if(!ships->Is_exist(shipId1) || !ships->Is_exist(shipId2)) { return StatusType::FAILURE; }

        //get the ships
        shared_ptr<Ship> ship1 = ships->find(shipId1);
        shared_ptr<Ship> ship2 = ships->find(shipId2);
        // first we should determine who is the winner, if it is a tie, do nothing
        int min1 = ship1->num_Pirates < ship1->num_Cannons ? ship1->num_Pirates : ship1->num_Cannons;
        int min2 = ship2->num_Pirates < ship2->num_Cannons ? ship2->num_Pirates : ship2->num_Cannons;
        if(min1 == min2) { return StatusType::SUCCESS; }

        // then we should update the field "winned_coins" in the winner ship
        if(min1 > min2){
            ship1->winned_coins += ship2->num_Pirates;
            ship2->winned_coins -= ship1->num_Pirates;}
        else{ ship2->winned_coins += ship1->num_Pirates;
            ship1->winned_coins -= ship2->num_Pirates;}
        return StatusType::SUCCESS;

    }catch(const std::bad_alloc& e){
        return StatusType::ALLOCATION_ERROR;
    }catch (const std::runtime_error&e) {
        return StatusType::FAILURE;
    }
}
