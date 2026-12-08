//
// Created by sondo on 8/9/2024.
//

#ifndef CODE_FLEET_H
#define CODE_FLEET_H

class node;

class Fleet {
public:
    int ID;
    int piratesNum;
    int shipsNum;
    node* Head;

    Fleet(int id) : ID(id), piratesNum(0), shipsNum(1), Head(nullptr) {}
    ~Fleet() { Head = nullptr; }
};

#endif //CODE_FLEET_H
