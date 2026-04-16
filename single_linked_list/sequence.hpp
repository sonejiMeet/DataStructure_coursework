#pragma once

#include <iostream>
#include <sstream>
template<typename Key, typename Info>
class Sequence{
    // implemented as singly linked list

private:
    struct Node{
        Key key;
        Info info;
        Node* next;
        
        Node(const Key& k, const Info& i):key(k), info(i), next(nullptr){};
    };
    Node* Head = nullptr;

public:

    
    class Iterator {
    private:
        Node* current;

        Iterator(Node* node) : current(node) {}

    public:
        friend class Sequence;

        Iterator() : current(nullptr){};
        Iterator(const Iterator& src): current(src.current){};
        
        Iterator& operator++() {
            if (current) {
                current = current->next;
            }
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }

        Node* operator*() {
            return current;
        }
    };

    Iterator begin() {
        return Iterator(Head);
    }

    Iterator end() {
        return Iterator(nullptr);
    }

    Sequence() = default;

    Sequence(const Sequence<Key, Info>& src) {
        *this= src;
    }

    ~Sequence(){
        clear();
    }
    Sequence<Key, Info>& operator=(const Sequence<Key, Info>& src){
        //if self reference , do nothign
        if(this != &src){ 
            clear();

            Node* sourceNode = src.Head;
            while(sourceNode){

                push_end(sourceNode->key, sourceNode->info);
                sourceNode = sourceNode->next;
        
            }
        }
        return *this;
    }

    Node* getNode_by_keyOcc(const Key& key, unsigned int occ=1){
        if(isEmpty()) return nullptr;
        Node* current = Head;
        unsigned int count_occ = 0;
        while(current){
            if(current->key == key){
                count_occ++;
                if(count_occ == occ)
                    return current;
            }
            current = current->next;
        }
        return nullptr; //key not found at occ

    }
    Node* getNode_by_startPos(int startPos){
        if(isEmpty()) return nullptr;
        Node* current = Head;
        int pos = 0;
        while (current && pos < startPos) {
            if(current->next)
                current = current->next;
            else return current; // reached the end 
            pos++;
        }
        return current;

    }

    bool pop_Node(Node* node_to_pop){
        if(!isEmpty()){
            if(node_to_pop){
                Node* prev = nullptr;
                Node* current = Head;

                while(current != node_to_pop){ // getting the previous node of to-be-deleted node
                    prev = current;
                    current = current->next;
                }
                if(prev) prev->next = current->next; // if this prev non-null, assign node after to-be-deleted node to be the next node of prev node (detaching)
                else Head = current->next; // to-be-deleted node is Head node  

                delete current;
                return true;
            }
        }
        return false;
    } 
    unsigned int size() const{ // returns number of elements in the list
        unsigned int cnt = 0;
        
        Node* current = Head;
        while(current){
            cnt++;
            current = current->next;
        }
        return cnt;
    }

    void push_front(const Key& key, const Info& info){ // keys are not unique!
        if(isEmpty()) 
            Head = new Node(key, info);
        else{
            Node* newNode = new Node(key, info);
            newNode->next = Head;
            Head = newNode;
        }
    }
    bool pop_front(){
        if(isEmpty()) return false;

        Node* temp = Head;
        Head = Head->next;

        delete temp;
        return true;
    }

    void push_end(const Key& key, const Info& info){
        Node* newNode = new Node(key, info);
        if(isEmpty()) 
            Head = newNode; // since list is empty, insert at head node
        else{
            Node* current = Head;
            while(current->next){
                current = current->next;
            }
            current->next = newNode;
        }
    }
    bool pop_end(){
        if(isEmpty()) 
            return false;
        if(!Head->next){
            delete Head;
            Head = nullptr;
        }
        else{
        
            Node* current = Head;
            while(current->next->next){
                current = current->next;
            }
            delete current->next;
            current->next = nullptr;
        }   
            return true;
    }

    int num_of_key_occ(const Key& key){
        if(isEmpty()) return 0; // list empty so no key
        int num_keys = 0;
        Node* current = Head;
        while(current){
            if(current->key == key)
                num_keys++;
            current = current->next;
        }
        return num_keys; // if 0 then no key found
    }
    
    bool is_key(const Key& key, unsigned int occ=1){
        
        if(getNode_by_keyOcc(key, occ) != nullptr){
            return true;
        }
        return false;
    }

    bool is_key_at_Head(const Key& key){
        if(!isEmpty()){
            if(Head->key == key) return true;
        }
        return false;
    }

    bool is_key_at_End(const Key& key){
        if(!isEmpty()){
            Node* current = Head;
            while(current->next){
                current = current->next;
            }
            return (current->key == key);
        }
        return false;
    }
    bool getInfo(Info& info, const Key& key, unsigned int occ = 1){
        if(!isEmpty()){ 
            Node* node = getNode_by_keyOcc(key, occ);
            if(node){
                info = node->info;
                return true;
            }
        }
        return false; // no such key at occ, so cant get info

    }

    bool insertAfter(const Key& key, const Info& info, const Key& keyWhat, unsigned int occ=1){ // inserts after a specific key what info where and which key
       
        Node* insertAfter_node = getNode_by_keyOcc(keyWhat, occ);

        if(!isEmpty() && insertAfter_node){ // non-empty and non-null
                Node* newNode = new Node(key, info);
                newNode->next = insertAfter_node->next;
                insertAfter_node->next = newNode;
                return true;
        }
        return false;
    }
    
    bool popNode_by_keyOcc(const Key& key, unsigned int occ=1){
         
        // Node* nodeByKeyOcc = getNode_by_keyOcc(key, occ);
        
        // return pop_Node(nodeByKeyOcc);

        if(!isEmpty()){
            Node* prev = nullptr;
            Node* current = Head;

            unsigned int count_occ = 0;
            while (count_occ != occ){
                if(current){
                    if(current->key == key){
                        count_occ++;
                        if(count_occ == occ){
                            break;
                        }
                    }
                    prev = current;
                    current = current->next;
                }
            }

            if(prev) prev->next = current->next; // get previous node of to-be-deleted node
            else Head = current->next;
            
            delete current;
            return true;
        }
        return false;
    }

    bool isEmpty(){
        return !Head;
    }

    void clear(){
        while(Head != nullptr){
            pop_front();
        }
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Sequence<Key, Info>& src){
        Node* current = src.Head;
        while (current) {
            os << "{" << current->key << ", " << current->info << "}";
            current = current->next;
        }
        return os;
    }
    
    // bool pop_Node_byKey_All(const Key& key){
    //     if(!isEmpty()){
            
    //     }   
    //     return false;
    // }
    
    void print(){
        Node* current = Head;
        while (current) {
            std::cout << "{" << current->key << ", " << current->info << "}";
            current = current->next;
        }
    }
    
    // // and the rest of the interface

};

template<typename Key, typename Info>
bool checkListContent(const Sequence<Key, Info>& seq, const std::string& expected) {
    std::stringstream ss;
    ss << seq;

    if (ss.str() != expected) {
        std::cerr << "Invalid stream content: " << ss.str() << '\n';
        std::cerr << "              Expected: " << expected << '\n';
        return false;
    }
    return true;
}