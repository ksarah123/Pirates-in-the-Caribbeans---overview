//
// Created by sondo on 8/9/2024.
//

#ifndef CODE_PIRATES_H
#define CODE_PIRATES_H
#include "UnionFind.h"

class Pirates {
public:
    node* node_ptr;
    int ID;
    int money;

    Pirates(int ID):ID(ID),money(0){
        node_ptr = new node(ID);//each pirate has his own node,delete it only when deleting the pirate
    }
    ~Pirates() { delete node_ptr; }
};


#endif //CODE_PIRATES_H
