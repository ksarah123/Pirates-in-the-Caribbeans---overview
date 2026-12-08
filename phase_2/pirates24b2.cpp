#include "pirates24b2.h"

oceans_t::oceans_t() {
    deleted_fleets = new HashTable<Fleet>();
    pirates = new HashTable<Pirates>();
    union_find = new UnionFind();
}

oceans_t::~oceans_t() {
    delete deleted_fleets;
    delete pirates;
    delete union_find;
}


StatusType oceans_t::add_fleet(int fleetId)
{
    try{
        //check if the fleet already exist / was deleted & check if the id is invalid
        if (fleetId <= 0) { return StatusType::INVALID_INPUT; }
        if (union_find->FindFleet(fleetId) != nullptr || deleted_fleets->find(fleetId) != nullptr)
        { return StatusType::FAILURE; }

        //create new fleet & add it to the union find structure
        std::shared_ptr<Fleet> new_fleet;
        new_fleet = std::make_shared<Fleet>(fleetId);

        if ( !union_find->Add_Group(new_fleet) ) { return StatusType::FAILURE; }
        return StatusType::SUCCESS;

    } catch (const std::bad_alloc& e){
        return  StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error& e){
        return StatusType::FAILURE;
    }
}

StatusType oceans_t::add_pirate(int pirateId, int fleetId)
{
    try{
        //check the id's, & if the pirate and the fleet exist (fleet should, pirate should not)
        if (pirateId <= 0 || fleetId <= 0) { return StatusType::INVALID_INPUT;}
        if (union_find->FindFleet(fleetId) == nullptr ||
            pirates->find(pirateId) != nullptr) { return StatusType::FAILURE; }

        //creating the pirate
        std::shared_ptr<Pirates> new_pirate;
        new_pirate = std::make_shared<Pirates>(pirateId);

        //adding the pirate to the pirates hash table and the union-find structure
        if ( !pirates->insert(new_pirate,pirateId, true) ) { return StatusType::FAILURE;}
        union_find->Add_Pirate(new_pirate->node_ptr, fleetId);
        return StatusType::SUCCESS;

    } catch (const std::bad_alloc& e){
        return  StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error& e){
        return StatusType::FAILURE;
    }
}

StatusType oceans_t::pay_pirate(int pirateId, int salary)
{
    try{
        //check the id, the salary & if the pirate exists
        if (pirateId <= 0 || salary <= 0) { return StatusType::INVALID_INPUT; }

        std::shared_ptr<Pirates> the_pirate = pirates->find(pirateId);
        if (the_pirate == nullptr) { return StatusType::FAILURE; }

        //update the money
        the_pirate->money += salary;
        return StatusType::SUCCESS;

    } catch (const std::bad_alloc& e){
        return  StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error& e){
        return StatusType::FAILURE;
    }
}

output_t<int> oceans_t::num_ships_for_fleet(int fleetId)
{
    try{
        //check the id & if the fleet exists
        if (fleetId <= 0) { return StatusType::INVALID_INPUT; }

        std::shared_ptr<Fleet> the_fleet = union_find->FindFleet(fleetId);
        if (the_fleet == nullptr) { return StatusType::FAILURE; }

        return the_fleet->shipsNum;

    } catch (const std::bad_alloc& e){
        return  StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error& e){
        return StatusType::FAILURE;
    }
}

output_t<int> oceans_t::get_pirate_money(int pirateId)
{
    try{
        //check the id & if the pirate exists
        if (pirateId <= 0) { return StatusType::INVALID_INPUT; }

        std::shared_ptr<Pirates> the_pirate = pirates->find(pirateId);
        if (the_pirate == nullptr) { return StatusType::FAILURE; }

        return the_pirate->money;

    } catch (const std::bad_alloc& e){
        return  StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error& e){
        return StatusType::FAILURE;
    }
}

StatusType oceans_t::unite_fleets(int fleetId1, int fleetId2)
{
    try{
        //check id's & if the fleets exist & if one of the fleets is empty
        if (fleetId1 <= 0 || fleetId2 <= 0 || fleetId1 == fleetId2) { return StatusType::INVALID_INPUT;}

        std::shared_ptr<Fleet> the_fleet_1 = union_find->FindFleet(fleetId1);
        std::shared_ptr<Fleet> the_fleet_2 = union_find->FindFleet(fleetId2);

        if (the_fleet_1 == nullptr || the_fleet_2 == nullptr || the_fleet_1->piratesNum == 0
            || the_fleet_2->piratesNum == 0) { return StatusType::FAILURE; }

        int pirates_1 = the_fleet_1->piratesNum;
        int pirates_2 = the_fleet_2->piratesNum;

        //unite the fleets
        if ( !union_find->Union(fleetId1, fleetId2) ) { return StatusType::FAILURE;}

        //add the deleted fleet to the deleted fleets hash table
        if (pirates_1 >= pirates_2){
            deleted_fleets->insert(the_fleet_2, fleetId2, true);
            the_fleet_2->piratesNum = 0;
            the_fleet_2->shipsNum = 0;
            the_fleet_2->Head = nullptr;

        } else {
            deleted_fleets->insert(the_fleet_1, fleetId1, true);
            the_fleet_1->piratesNum = 0;
            the_fleet_1->shipsNum = 0;
            the_fleet_1->Head = nullptr;
        }

        return StatusType::SUCCESS;

    } catch (const std::bad_alloc& e){
        return  StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error& e){
        return StatusType::FAILURE;
    }
}

StatusType oceans_t::pirate_argument(int pirateId1, int pirateId2)
{
    try{
        //check the id's & make sure they are different pirates & check if they exist
        if (pirateId1 <= 0 || pirateId2 <= 0 || pirateId1 == pirateId2) { return StatusType::INVALID_INPUT; }

        std::shared_ptr<Pirates> pirate_1 = pirates->find(pirateId1);
        std::shared_ptr<Pirates> pirate_2 = pirates->find(pirateId2);

        if (pirate_1 == nullptr || pirate_2 == nullptr) { return StatusType::FAILURE;}

        //make sure they belong to the same fleet
        std::shared_ptr<Fleet> fleet_1 = union_find->Find(pirate_1->node_ptr);
        std::shared_ptr<Fleet> fleet_2 = union_find->Find(pirate_2->node_ptr);

        if (fleet_1 == nullptr || fleet_2 == nullptr || fleet_1->ID != fleet_2->ID) { return StatusType::FAILURE; }

        int rank_1 = union_find->getRank(pirate_1->node_ptr);
        int rank_2 = union_find->getRank(pirate_2->node_ptr);
        int diff = (rank_1 > rank_2) ? rank_1 - rank_2 : rank_2 - rank_1;

        if (rank_1 < rank_2){

            pirate_1->money += diff;
            pirate_2->money -= diff;
        } else{
            pirate_2->money += diff;
            pirate_1->money -= diff;
        }

        return  StatusType::SUCCESS;

    } catch (const std::bad_alloc& e){
        return  StatusType::ALLOCATION_ERROR;

    } catch (const std::runtime_error& e){
        return StatusType::FAILURE;
    }
}
