//
// Created by sondo on 7/15/2024.
//

#ifndef CODE_PIRATE_KEY_H
#define CODE_PIRATE_KEY_H


#include <stdexcept>
#include <iostream>

class Pirate_key { // sorted first by treasure then by ID

public:

    int treasure;
    int id;

    Pirate_key() : treasure(0), id(0) {}

    Pirate_key(int treasure, int id) : treasure(treasure), id(id) {}

    Pirate_key(const Pirate_key& other){

        this->treasure = other.treasure;
        this->id = other.id;
    }

    Pirate_key& operator= (const Pirate_key& other) {
        if (this != &other) {
            this->treasure = other.treasure;
            this->id = other.id;
        }
        return *this;
    }

    bool operator < (Pirate_key& other) {

        if (this->treasure < other.treasure){

            return true;
        }
        if (this->treasure == other.treasure){

            if (this->id > other.id){

                return true;
            }
        }
        return false;
    }

    bool operator > (Pirate_key& other) {

        if (this->treasure > other.treasure){

            return true;
        }
        if (this->treasure == other.treasure){

            if (this->id < other.id){

                return true;
            }
        }
        return false;
    }

    bool operator <= (Pirate_key& other) {

        return (!(*(this) > other));
    }

    bool operator >= (Pirate_key& other) {

        return (!(*(this) < other));
    }

    bool operator == (Pirate_key& other) {

        return (this->treasure == other.treasure && this->id == other.id);
    }


    friend std::ostream& operator << (std::ostream& os, const Pirate_key& str_key){

        os << " key: " << str_key.treasure << " , id: " << str_key.id;

        return os;
    }
};

#endif //CODE_PIRATE_KEY_H
