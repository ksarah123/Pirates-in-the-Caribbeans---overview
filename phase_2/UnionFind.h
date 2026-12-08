//
// Created by sondo on 8/8/2024.
//

#ifndef CODE_UNIONFIND_H
#define CODE_UNIONFIND_H

#include "HashTable.h"
#include "Fleet.h"
#include <memory>

class node{
public:
    int ID;
    int rank;
    node* parent;
    int groupID ;

    explicit node(int ID): ID(ID),rank(1),parent(nullptr),groupID(-1){}
    ~node() { parent = nullptr; }
};


class UnionFind{
    int GroupsNum;
    int ObjectsNum;
    HashTable<Fleet>* groups;

public:

    UnionFind(): GroupsNum(0), ObjectsNum(0), groups(new HashTable<Fleet>()) {}
    ~UnionFind() {delete groups; }

    //adding a fleet
    bool Add_Group(std::shared_ptr<Fleet> fleet){
        if(groups->find(fleet->ID) !=  nullptr) return false;
        bool flag = groups->insert(fleet,fleet->ID, true);
        if(!flag) return flag;
        GroupsNum++;
        return true;
    }

    //adding a pirate (union a fleet of the new pirate and the fleet it will belong to)
    void Add_Pirate(node* ptr,int fleetId){//this function assumes that there is a fleet with this ID,and no pirate with the same ID
        /////////should Update Rank//////// -> UPDATED
        std::shared_ptr<Fleet> currFleet = groups->find(fleetId);
        if (currFleet == nullptr) { return; }
        if(currFleet->piratesNum > 0){
            ptr->groupID = currFleet->ID;
            ptr->parent = currFleet->Head;
            ptr->rank = ptr->rank + currFleet->piratesNum - 1;
        }else{//THIS THE FIRST ELEMENT IN THE FLEET
            ptr->groupID = currFleet->ID;
            ptr->parent = nullptr;
            currFleet->Head = ptr;
            ptr->rank = 1;
        }
        ObjectsNum++;
        currFleet->piratesNum++;
    }

    //returns a fleet object when given fleet id
    std::shared_ptr<Fleet>  FindFleet(int fleetId){
        return groups->find(fleetId);//if fleet does not exist it will return nullptr
    }

    //returns a fleet given a node of a pirate (supposed to send the node itself)
    std::shared_ptr<Fleet> Find(node* element){//find the element using the PIRATES HASH TABLE and send it to the function as a parameter
        if(element->parent == nullptr) return  FindFleet(element->groupID);
        node* curr = element;
        /////////should Update Rank//////// -> UPDATED
        int old_height = element->rank;
        while (element->parent){
            element = element->parent;
            old_height += element->rank;
        }
        node* head = element, *temp = curr;
        int head_rank = element->rank, temp_h = old_height;
        while(curr->parent){
            temp = curr;
            curr = curr ->parent;
            temp->parent = head;
            temp_h -= temp->rank;
            temp->rank = old_height - head_rank;
            old_height = temp_h;
        }

        return FindFleet(head->groupID);
    }

    //unite 2 fleets given their id's
    bool Union(int ID1,int ID2){
        /////////should Update Rank//////// -> updated
        std::shared_ptr<Fleet> fleet1 = groups->find(ID1);
        if(!fleet1) return false;
        std::shared_ptr<Fleet> fleet2 = groups->find(ID2);
        if(!fleet2) return false;
        int size1 = fleet1->piratesNum;
        int size2 = fleet2->piratesNum;
        node* head1 = fleet1->Head;
        node* head2 = fleet2->Head;
        if(size1 == 0 && size2==0){
            fleet1->shipsNum += fleet2->shipsNum;
            GroupsNum--;
            fleet2->Head = nullptr;
            fleet1->Head = nullptr;
            groups->remove(ID2);
            return true;
        }
        if(size2 > size1){//should remove fleet1
            if(head1) head1->parent = head2;
            fleet2->shipsNum += fleet1->shipsNum;
            GroupsNum--;
            if(head1) { head1->groupID = ID2; head1->rank = head1->rank + fleet2->piratesNum - 1;}
            //-------------------------------------------------------------------------
            fleet2->piratesNum = fleet2->piratesNum + fleet1->piratesNum;
            head1 = nullptr;
            groups->remove(ID1);
        }else{//should remove fleet2
            if(head2) head2->parent = head1;
            fleet1->shipsNum += fleet2->shipsNum;
            GroupsNum--;
            //-------------------------------------------------------------------------
            if(head2) { head2->groupID = ID1; head2->rank = head2->rank + fleet1->piratesNum - 1;}
            fleet1->piratesNum += fleet2->piratesNum;
            if(head2) head2 = nullptr;
            groups->remove(ID2);
        }
        return true;
    }

    //returns the rank of a node given the node
    int getRank(node* element){//find the element using the PIRATES HASH TABLE and send it to the function as a parameter
        int height = element ? element->rank : 0;
        while (element && element->parent){
            element = element->parent;
            height += element->rank;
        }
        return height;
    }
};
#endif //CODE_UNIONFIND_H
