//
// Created by sondo on 7/15/2024.
//

#ifndef CODE_AVL_TREE_H
#define CODE_AVL_TREE_H
#include <iostream>
#include <cmath>
#include <memory>


class Pirate_key { // sorted first by treasure then by ID

public:

    int treasure;
    int id;

    Pirate_key() : treasure(0), id(0) {}

    Pirate_key(int treasure, int id) : treasure(treasure), id(id) {}

    ~Pirate_key() = default;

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

            if (this->id < other.id){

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

            if (this->id > other.id){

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


template<class K, class T> // DATA = T, KEY = K
class AVLNode {
public:
    K key;
    int height;
    std::shared_ptr<T> info;
    AVLNode<K, T> *parent;
    AVLNode<K, T> *right_son;
    AVLNode<K, T> *left_son;

    AVLNode(K key, std::shared_ptr<T> data, AVLNode<K, T> *parent = nullptr):key(key),height(0),info(data)
            ,parent(parent),right_son(nullptr),left_son(nullptr){}

    ~AVLNode() = default;

    void height_update() {
        int leftHeight = (left_son == nullptr) ? -1 : left_son->height;
        int rightHeight = (right_son == nullptr) ? -1 : right_son->height;
        height = 1 + std::max(leftHeight, rightHeight);
    }

    int BF() const {
        int rightHeight = (right_son == nullptr) ? -1 : right_son->height;

        int leftHeight = (left_son == nullptr) ? -1 : left_son->height;
        return leftHeight - rightHeight;
    }


    AVLNode<K, T>* find_Successor() {
        AVLNode<K, T>* node = right_son;
        while (node->left_son != nullptr) {
            node = node->left_son;
        }
        return node;
    }

};

template<class K, class T>
class AVLTree {
public:
    int size;
    AVLNode<K, T> * root;


    AVLTree():size(0),root(nullptr) {}

    ~AVLTree() {
        RemoveTree(root);
    }

    void RemoveTree(AVLNode<K, T> *node) {
        if (node != nullptr) {
            RemoveTree(node->right_son);
            RemoveTree(node->left_son);
            delete node;
        }
    }

    void insert(std::shared_ptr<T> info,K k) {
        auto node= new AVLNode<K, T>(k, info);
        if (root == nullptr) {
            root = node;
        } else {
            AVLNode<K, T> *p = root;
            AVLNode<K, T> *curr = root;
            while (curr != nullptr) {
                p = curr;
                if (node->key < curr->key) {
                    curr = curr->left_son;
                } else {
                    curr = curr->right_son;
                }
            }
            node->parent = p;
            if (node->key < p->key) {
                p->left_son = node;
            } else {
                p->right_son = node;
            }
            p->height_update();
            // RE - BALANCE THE TREE
            rebalance(p);

        }
        size++;
    }


    AVLNode<K, T> *lookFOR(AVLNode<K, T> *root,  K key) {
        if(root == nullptr)
            return nullptr;
        if (root->key == key) {
            return root;
        }
        if (key > root->key) {
            return lookFOR(root->right_son, key);
        }
        return lookFOR(root->left_son, key);
    }


    std::shared_ptr<T> find( K key){
        AVLNode<K, T> * ptr = lookFOR(root,key);
        if(ptr == nullptr)
            return nullptr;
        return ptr->info;
    }


    bool Is_exist(K key){
        AVLNode<K, T> * ptr = lookFOR(root,key);
        if(ptr == nullptr)
            return false;
        return true ;
    }

    void remove( K key) {
        Delete_node(lookFOR(root, key));
        size--;
    }


    void Delete_node(AVLNode<K, T> *node) {
        if (node == nullptr) {
            //todo should return status or should we ? no
            return;
        }
        // the case of being a leaf
        if (node->left_son == nullptr && node->right_son == nullptr) {
            if (node == root) {
                root = nullptr;
                delete node;
            } else {
                AVLNode<K, T> *p = node->parent;
                if (p->left_son == node) {
                    p->left_son = nullptr;
                } else {
                    p->right_son = nullptr;
                }
                delete node;
                //
                node = nullptr;
                rebalance(p);
            }
            // have one child
        } else if (node->left_son == nullptr && node->right_son != nullptr) {
            replaceNode(node, node->right_son);
            delete node;
            //
            node = nullptr;
        } else if (node->right_son == nullptr && node->left_son != nullptr) {
            replaceNode(node, node->left_son);
            delete node;
            //
            node = nullptr;
            //have both children then we need to find the replacement
        } else {
            AVLNode<K, T> *successor = node->find_Successor();
            node->key = successor->key;
            node->info = successor->info;
            // we now have shared pointer don't need this successor->m_data= nullptr;
            Delete_node(successor);
        }
    }


    void replaceNode(AVLNode<K, T> *node, AVLNode<K, T> *child) {
        child->parent = node->parent;
        if (node == root) {
            root = child;
        } else {
            if (node->parent->left_son == node) {
                node->parent->left_son = child;
            } else {
                node->parent->right_son = child;
            }
        }
        rebalance(child->parent);
    }


    void rebalance(AVLNode<K, T> *node) {
        while (node != nullptr) {
            node->height_update();
            int bf = node->BF();

            if (bf == -2) {
                if (node->right_son->BF() > 0) {
                    rl(node);
                }
                else{
                    rr(node);
                }
            } else if (bf == 2) {
                if (node->left_son->BF() < 0) {
                    lr(node);
                }
                else{
                    ll(node);
                }
            }

            node = node->parent;
        }
    }

    void SWITCH(AVLNode<K, T> *node, AVLNode<K, T> *child) {
        child->parent = node->parent;
        if (node == root) {
            root = child;
        } else {
            if (node->parent->left_son == node) {
                node->parent->left_son = child;
            } else {
                node->parent->right_son = child;
            }
        }
        // RE - BALANCE THE TREE
        AVLNode<K, T> *curr_node = child->parent;
        while (curr_node != nullptr) {
            curr_node->height_update();
            int bf = curr_node->BF();

            if (bf == -2) {
                if (curr_node->right_son->BF() > 0) {
                    rl(curr_node);
                }
                else{
                    rr(curr_node);
                }
            } else if (bf == 2) {
                if (curr_node->left_son->BF() < 0) {
                    lr(curr_node);
                }
                else{
                    ll(curr_node);
                }
            }

            curr_node = curr_node->parent;
        }
    }


    void rr(AVLNode<K, T> *node) {
        AVLNode<K, T> *rightChild = node->right_son;
        AVLNode<K,T> *parent = node->parent;

        if (rightChild->left_son != nullptr) {
            rightChild->left_son->parent = node;
        }

        node->right_son = rightChild->left_son;
        node->parent = rightChild;
        rightChild->left_son = node;
        rightChild->parent = parent;

        if (parent != nullptr) {
            if (parent->left_son == node) {
                parent->left_son = rightChild;
            } else {
                parent->right_son = rightChild;
            }
        } else {
            root = rightChild;
        }

        node->height_update();
        rightChild->height_update();
    }

    void ll(AVLNode<K, T> *node) {
        AVLNode<K, T> *leftChild = node->left_son;
        AVLNode<K, T> *parent = node->parent;

        if (leftChild->right_son != nullptr) {
            leftChild->right_son->parent = node;
        }

        node->left_son = leftChild->right_son;
        node->parent = leftChild;
        leftChild->right_son = node;
        leftChild->parent = parent;

        if (parent != nullptr) {
            if (parent->left_son == node) {
                parent->left_son = leftChild;
            } else {
                parent->right_son = leftChild;
            }
        } else {
            root = leftChild;
        }

        node->height_update();
        leftChild->height_update();
    }

    void lr(AVLNode<K, T> *node) {
        rr(node->left_son);
        ll(node);
    }

    void rl(AVLNode<K, T> *node) {
        ll(node->right_son);
        rr(node);
    }

    AVLNode<K,T>* get_max(){
        if(root== nullptr){
            return nullptr;
        }
        AVLNode<K,T>* max=root;
        while(max->right_son!= nullptr){
            max=max->right_son;
        }
        return max;
    }

};
#endif //CODE_AVL_TREE_H
