#pragma once
#include <iostream>
#include <sstream>

template <typename Key, typename Info>
class bi_ring{


    struct Node{
        Key key;
        Info info;
        Node* next;
        Node* prev;

        Node(const Key& k, const Info& i) : key(k), info(i), next(nullptr), prev(nullptr){}
    };    
    Node* sentinel = nullptr;
    
    public:
        template <typename K, typename I>
        class Iterator{ 
            private:
                
                Node* curr;
                Iterator(Node* node) : curr(node){}

            public:
                friend class bi_ring<Key, Info>;
                
                Iterator() : curr(nullptr){}

                Iterator(const Iterator& src) : curr(src.curr){}

                Iterator<Key, Info>& operator++(){ //pre increment
                    if(curr){
                        curr = curr->next;
                    }
                    return *this;
                }

                Iterator<Key, Info> operator++(int){ //post incremnt
                    
                    Iterator<Key, Info> temp = *this;
                    if(curr){
                        curr = curr->next;
                    }
                    return temp;
                }

                Iterator<Key, Info>& operator--(){
                    if(curr){
                        curr = curr->prev;
                    }
                    return *this;

                }

                Iterator<Key, Info> operator--(int){
                    
                    Iterator<Key, Info> temp = *this;
                    if(curr){
                        curr = curr->prev;
                    }
                    return temp;
                }

                bool operator==(const Iterator<Key, Info>& src){
                    return curr == src.curr;
                }

                bool operator!=(const Iterator<Key, Info>& src) const{
                    return curr != src.curr;
                }

                Info& operator*() const{ // const qualified version of dereference operator 
                    return curr->info;
                }
                
                Iterator<Key, Info>& operator=(const Iterator<Key, Info>& src){
                    if(this != &src){
                        curr = src.curr;
                    }
                    return *this;
                }

                Iterator<Key, Info> operator+(unsigned int goForward){
                    Iterator<Key, Info> temp = *this;
                    while(goForward-- && temp.curr){
                        temp.curr = temp.curr->next;
                    }
                    return temp;
                }

                Iterator<Key, Info> operator-(unsigned int goBackward){
                    Iterator<Key, Info> temp = *this;
                    while(goBackward-- && temp.curr){
                        temp.curr = temp.curr->prev;
                    }
                    return temp;

                }

                Key& getKey(){
                    return curr->key;
                }   

                Info& getInfo(){
                    return curr->info;
                }

                Info operator+(const Info& other) const {
                    return curr->info + other;
                }


                
        };
        
        typedef Iterator<Key, Info> iterator;

        iterator begin(){
            if(sentinel){
                return iterator(sentinel->next);
            }
            else{
                return iterator(nullptr);
            }
        }

        iterator end(){
            if(sentinel){
                return iterator(sentinel);
            }
            else{
                return iterator(nullptr);
            }

        }

        iterator const_begin() const{
            if(sentinel){
                return iterator(sentinel->next);
            }
            else{
                return iterator(nullptr);
            }
        }

        iterator const_end() const{
            if(sentinel){
                return iterator(sentinel);
            }
            else{
                return iterator(nullptr);
            }

        }

        bi_ring(){
            sentinel = new Node(Key(), Info());
            sentinel->prev = sentinel;
            sentinel->next = sentinel;
            
        }

        bi_ring(const bi_ring<Key, Info>& src){
            sentinel = new Node(Key(), Info());
                sentinel->prev = sentinel;
                sentinel->next = sentinel;
            *this = src;
        }

        ~bi_ring(){
            clearList();
            delete sentinel;
        }

        bi_ring<Key, Info>& operator=(const bi_ring<Key, Info>& src){
            if (this != &src) {
                clearList();

                for (auto it = src.const_begin(); it != src.const_end(); ++it) {
                    push_back(it.getKey(), it.getInfo());
                }
            }
            return *this;
        }
        
        const iterator get_sentinel() const{
            return iterator(sentinel);
        }
        iterator push_front(const Key& key, const Info& info){

            Node* newNode = new Node(key, info);
            if(sentinel->next == sentinel){
                sentinel->next = newNode;
                sentinel->prev = newNode;
                newNode->next = sentinel;
                newNode->prev = sentinel;
            }
            else{
                newNode->next = sentinel->next;
                newNode->prev = sentinel;
                sentinel->next->prev = newNode;
                sentinel->next = newNode;
            }
            return iterator(newNode);
        }

        iterator pop_front(){
            if(sentinel->next != sentinel){
                Node* old_front = sentinel->next;
                Node* new_front = old_front->next;

                sentinel->next = new_front;
                new_front->prev = sentinel;
                
                delete old_front;

                return iterator(new_front);
            }
            return iterator(sentinel);
        }
        
        iterator push_back(const Key& key, const Info& info){
            Node* newNode = new Node(key, info);

            if(sentinel->prev == sentinel){
                sentinel->next = newNode;
                sentinel->prev = newNode;
                newNode->next = sentinel;
                newNode->prev = sentinel; 
            }
            else{
                newNode->prev = sentinel->prev;
                sentinel->prev->next = newNode;
                newNode->next = sentinel;
                sentinel->prev = newNode;
            }
            return iterator(newNode);

        }

        iterator pop_back(){
            if(sentinel->prev != sentinel){
                Node* old_back = sentinel->prev;
                Node* new_back = old_back->prev;

                sentinel->prev = new_back;
                new_back->next = sentinel;

                delete old_back;
                return iterator(new_back);
            }
            return iterator(sentinel);
        }


        bool is_empty(){
            return !(sentinel->next == sentinel);
        }


        iterator insert(iterator itrPos, const Key& key, const Info& info){
            Node* newNode = new Node(key, info);
            
            newNode->next = itrPos.curr;
            newNode->prev = itrPos.curr->prev;
            itrPos.curr->prev->next = newNode;
            itrPos.curr->prev = newNode;
            
            return iterator(newNode);
        }
        
        iterator erase(iterator itrPos){
            if(itrPos == end()){
                return end();
            }
            Node* nodeToDel = itrPos.curr;
            Node* nodeToReturn = nodeToDel->prev;

            nodeToDel->next->prev = nodeToDel->prev;
            nodeToDel->prev->next = nodeToDel->next;

            delete nodeToDel;
            return iterator(nodeToReturn);
        
        }

        
        int size(){
            int count = 0;
            for (auto it = begin(); it != end(); ++it) {
                ++count;
            }
            return count;
        }

        void clearList(){
            Node* current = sentinel->next;
            while (current != sentinel) {
                Node* next = current->next;
                delete current;
                current = next;
            }

            // After clearing the list, update sentinel pointers
            sentinel->next = sentinel;
            sentinel->prev = sentinel;

        }



        bool getInfo(const Key& key, Info& info,unsigned int occurence = 1) {
            unsigned int cnt = 1;

            for(auto it = const_begin(); it != const_end(); ++it){
                if(it.getKey() == key){
                    if(cnt == occurence){
                        info = it.getInfo();
                        return true; 
                    }
                    cnt++;
                }

            }
            return false;
        }

        friend std::ostream& operator<<(std::ostream& os, const bi_ring<Key, Info>& src){
            Node* current = src.sentinel->next;
            while (current != src.sentinel) {
                os << "{" << current->key << ", " << current->info << "}";
                current = current->next;
            }
            return os;
        }

        void reverseList(){
            if (sentinel->next == sentinel)
                return;
        
            Node* current = sentinel->next;
            Node* temp;

            do {
                temp = current->next;
                current->next = current->prev;
                current->prev = temp;
                current = temp;
            } while (current != sentinel);

            sentinel->next = sentinel->prev;
            sentinel->prev = current->prev;
        }

        bool does_key_exist(const Key& key) const{
            for(auto it = const_begin(); it != const_end(); ++it){
                if(it.getKey() == key){
                    return true;
                }
            }
            return false;
        }

};

template<typename Key, typename Info>
bool checkListContent(const bi_ring<Key, Info>& src, const std::string& expected) {
    std::stringstream ss;
    ss << src;

    if (ss.str() != expected) {
        std::cerr << "Invalid stream content: " << ss.str() << '\n';
        std::cerr << "              Expected: " << expected << '\n';
        return false;
    }
    return true;
}