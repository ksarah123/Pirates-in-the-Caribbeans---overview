
#ifndef LIST_HW1
#define LIST_HW1

#include <new>

typedef enum {
    List_success = 0,
    List_allocation_error = 1,

}LIst_status;


// list node class
class list_node {
public:
    int id;
    int treasure;
    list_node* next;
    list_node* prev;

    list_node(int id, int treasure) : id(id), treasure(treasure), next(nullptr), prev(nullptr) {}
    ~list_node() { next = nullptr; prev = nullptr; }
};


// list class
class List {
private:
    list_node* head;
    list_node* tail;
    int size;

public:

    List() : head(nullptr), tail(nullptr), size (0) {}
    ~List() { head = tail = nullptr; }

    LIst_status push_head (list_node* the_node){

        try {
            if (size == 0){
                head = tail = the_node;
                size++;
                head->prev = nullptr;
                tail->next = nullptr;
                return LIst_status::List_success;
            }

            if (size == 1){

                head = the_node;
                head->next = tail;
                tail->prev = head;
                size++;
                return LIst_status::List_success;
            }

            list_node* the_first = head;
            the_node->next = the_first;
            the_first->prev = the_node;
            head = the_node;
            size++;

            head->prev = nullptr;
            tail->next = nullptr;
            return LIst_status::List_success;

        } catch (std::bad_alloc& e){
            return List_allocation_error;
        }
    }

    LIst_status push_tail (list_node* the_node){

        try {
            if (size == 0){
                head = tail = the_node;
                size++;
                head->prev = nullptr;
                tail->next = nullptr;
                return LIst_status::List_success;
            }

            if (tail != nullptr){
                tail->next = the_node;
                the_node->prev = tail;
            }
            if (head == nullptr){
                head = the_node;
            }
            this->tail = the_node;
            size++;
            head->prev = nullptr;
            tail->next = nullptr;
            return List_success;

        } catch (std::bad_alloc& e){
            return List_allocation_error;
        }
    }

    list_node* pop_head (){

        if (this->size == 1){
            list_node* the_node = head;
            head = tail = nullptr;
            this->size--;
            return the_node;
        }

        if (head){
            list_node* to_return = head;
            if (head->next != nullptr) {
                head = head->next;
                head->prev = nullptr;
            } else {
                head = tail = nullptr;
            }
            size--;
            return to_return;
        }
        return nullptr;
    }

    list_node* pop_tail (){

        if (size == 0){
            return nullptr;
        }

        if (this->size == 1){
            list_node* the_node = head;
            head = tail = nullptr;
            this->size--;
            return the_node;
        }

        list_node* the_last = tail;
        list_node* new_tail = the_last->prev;
        new_tail->next = nullptr;
        the_last->prev = nullptr;
        the_last->next = nullptr;
        tail = new_tail;
        size--;

        if (size == 1){
            head = tail;
        }
        return the_last;
    }

    int get_size () { return this->size; }

    list_node* get_head () { return head; }

    list_node* get_tail () { return tail; }

    list_node* find_node (int id, int treasure) {

        list_node* current = head;
        while (current && (current->id != id || current->treasure != treasure)){
            current = current->next;
        }
        return current;
    }

    void remove_node (list_node* the_node){

        if (the_node == nullptr || size == 0) {
            return;
        }
        if (this->find_node(the_node->id, the_node->treasure) == nullptr){
            return;
        }

        if (this->size == 1){
            the_node->next = nullptr;
            the_node->prev = nullptr;
            tail = head = nullptr;
            size--;
            return;
        }

        list_node* prev_node = nullptr;
        list_node* next_node = nullptr;

        if (the_node->prev != nullptr){
            prev_node = the_node->prev;
        }
        if (the_node->next != nullptr){
            next_node = the_node->next;
        }

        if (prev_node) {
            prev_node->next = next_node;
        }
        if (next_node) {
            next_node->prev = prev_node;
        }
        if (prev_node == nullptr){
            head = next_node;
        }
        if (next_node == nullptr){
            tail = prev_node;
        }

        size--;
        the_node->next = nullptr;
        the_node->prev = nullptr;
        return;
    }
};


#endif //LIST_HW1
