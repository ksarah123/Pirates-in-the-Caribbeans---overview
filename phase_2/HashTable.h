//
// Created by sondo on 8/8/2024.
//

#ifndef CODE_HASHTABLE_H
#define CODE_HASHTABLE_H

#include "avl_tree.h"


template<class T>
class HashTable {
public:
    int TableLen;
    int Num_objects;
    AVLTree<int,T>** hashTable;

    static const int INITIAL_LENGTH = 7;
    static constexpr double GOLDEN = 0.6180339887498948482; // Approximation of (sqrt(5) - 1) / 2

    HashTable():TableLen(INITIAL_LENGTH),Num_objects(0) {
        hashTable = new AVLTree<int,T>*[TableLen];
        for (int i = 0; i < TableLen; ++i) {
            hashTable[i] = new AVLTree<int,T>();
        }
    }
    ~HashTable() {
        for(int i=0;i<TableLen;i++){
            delete hashTable[i];
        }
        delete[] hashTable;
    }
    //int getNum() { return Num_objects; }

    int HashFunction(int id) {
        double num;
        return   ((int)(floor(TableLen*modf(GOLDEN*id,&num))))%TableLen ;
    }
    std::shared_ptr<T> find(int id) {
        if(id < 0) return nullptr;
        int index = HashFunction(id);
        return hashTable[index]->find(id);
    }
    bool insert(std::shared_ptr<T> object, int key,bool checkHash) {// if adding to the hash table and want to check fot hashing then
        // checkHash = true,otherwise false
        if(object == nullptr || find(key) != nullptr) return false;
        int index = HashFunction(key);
        hashTable[index]->insert(object,key);//that is insert for the AVLTREE
        Num_objects++;
        if(checkHash) Rehash();
        return true;
    }
    void remove(int key) {
        int index = HashFunction(key);
        hashTable[index]->remove(key);
        Num_objects--;
        Rehash();
    }
    void Rehash() {
        int newLen = 0;
        if(TableLen == Num_objects) {
            newLen = TableLen*2;
        } else
        if(TableLen/4 > Num_objects) {
            if(TableLen != INITIAL_LENGTH) {
                newLen = TableLen/2;
            }
        }
        if(newLen != 0) {
            AVLTree<int,T>** NewArray = new AVLTree<int,T>*[newLen];
            AVLTree<int,T>** oldHash = hashTable;
            int LEN_OLD = TableLen;
            Num_objects = 0;
            hashTable = NewArray;
            TableLen = newLen;//UPDATE THE TABLE LENGTH

            // what I should do?
            // the main goal is to create a new table
            // so how should I do that in an organized way without errors?
            // 1. I should create a new hash table and each cell there is a new AVLTREE
            for (int i = 0; i < newLen; ++i) {
                NewArray[i] = new AVLTree<int,T>();
            }
            //2. moving all the objects from the old hashTable to the new hashTable using the HashFunction
            //3. making the pointers to the objects in old  hashTable nullptr
            for(int index =0 ; index <LEN_OLD;index++){
                AVLTree<int,T>* currTree = oldHash[index];
                MoveObjects_FromTree(currTree->root);
            }
            //4.deleting the old HashTable
            for(int i=0;i<LEN_OLD;i++){
                delete oldHash[i];
            }
            delete[] oldHash;
            oldHash = nullptr;
        }
    }
    void MoveObjects_FromTree(AVLNode<int,T>* root){
        if (root == nullptr)
            return;
        // Traverse left subtree
        MoveObjects_FromTree(root->left_son);
        //add to the hashTable
        insert(root->info,root->key,false);
        root->info = nullptr;
        // Traverse right subtree
        MoveObjects_FromTree(root->right_son);
    }


};
#endif //CODE_HASHTABLE_H
