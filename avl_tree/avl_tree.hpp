#pragma once

/*line 334 throw an exception

*/
#include <iostream>
#include <iomanip>

using namespace std;

template <typename Key, typename Info>
class avl_tree
{
    private:
        struct Node{
            Key _key;
            Info _info;
            Node* llink;
            Node* rlink;
            Node* parent;
            int height; 
            int bFactor;

            Node(const Key& K, const Info& I): _key(K), _info(I), llink(nullptr)
                                            , rlink(nullptr), parent(nullptr), height(1), bFactor(0){}
        };

        Node* _root = nullptr;


        Node* balanceTheTree(Node* root){
            
            if(!root) return nullptr;

            int balFac = root->bFactor;

            // left weighs more
            if(balFac > 1){
                if(root->llink->bFactor < 0){
                    root->llink = rotateLeft(root->llink);
                }
                return rotateRight(root);
            }
            // right weighs more
            if(balFac < -1){
                if(root->rlink->bFactor > 0){
                    root->rlink = rotateRight(root->rlink);
                }
                return rotateLeft(root);
            }
            
            return root;
        }

        Node* rotateLeft(Node* root){
            if(!root || !root->rlink){
                cerr << "Error in the tree, cannot perform rotateLEft\n";

                return root;
            }
            Node* nodePtr = root->rlink;
            root->rlink = nodePtr->llink;
            
            if(nodePtr->llink){
                nodePtr->llink->parent = root;
            }
            nodePtr->llink = root;

            nodePtr->parent = root->parent;
            root->parent = nodePtr;

            updateTreeAttributes(root);
            updateTreeAttributes(nodePtr);

            if(root == _root){
                _root = nodePtr;
            }
            return nodePtr;
        }
        
        Node* rotateRight(Node* root){
            if(!root || !root->llink){
                cerr << "Error in the tree, cannot perform rotateRight\n";

                return root;
            }
            Node* nodePtr = root->llink;
            root->llink = nodePtr->rlink;
            
            if(nodePtr->rlink){
                nodePtr->rlink->parent = root;
            }

            nodePtr->rlink = root;

            nodePtr->parent = root->parent;
            root->parent = nodePtr;

            updateTreeAttributes(root);
            updateTreeAttributes(nodePtr);
            
            
            if(root == _root){
                _root = nodePtr ;
            }
            return nodePtr;
        }


        Node* insertNode(Node* root, const Key& key, const Info& info){
            if(!root){
                return new Node(key, info);
            }
            if(key < root->_key){
                root->llink = insertNode(root->llink, key, info);
                if(root->llink){
                    root->llink->parent = root;
                }
            } else if(key > root->_key){
                root->rlink = insertNode(root->rlink, key, info);
                if(root->rlink){
                    root->rlink->parent = root;
                }
            } else {
                
                return root;
            }
            
            root = updateTreeAttributes(root);
            return balanceTheTree(root);
        }



        Node* cpy(Node* src, Node* parent = nullptr){
            if(!src) 
                return nullptr;
            
            Node* newNode = new Node(src->_key, src->_info);
            newNode->parent = parent;
            newNode->height = src->height;
            newNode->bFactor = src->bFactor;
            newNode->llink = cpy(src->llink, newNode);
            newNode->rlink = cpy(src->rlink, newNode);

            return newNode;
        }

        void print(Node* node, int level = 0, bool isLeft = false) const{
            int space = 11;

            if (node) {

                print(node->rlink, level + 2, false);

                cout << setw(space * level);
                if(node != _root){
                    if (isLeft) {
                        cout << " \\";
                    } else {
                        cout << " /";
                    }
                }
                cout << "h" << node->height << "b"<< node->bFactor << " [" << node->_key << "," << node->_info << "]";
                if (node->parent) {
                    cout << " (h" << node->parent->height << "b" << node->parent->bFactor << " P:[" << node->parent->_key << "," << node->parent->_info << "])";
                }

                if (node->rlink || node->llink) {
                    cout  << "---->";
                }
                else{
                    cout  << "----x";

                }

                cout << endl << endl;
                
                print(node->llink, level + 2, true);
            }
        }

        Node* searchNode(Node* root, const Key& key) const{
            if(root){
                if(key < root->_key){
                    return searchNode(root->llink, key);
                }
                else if(key > root->_key){
                    return searchNode(root->rlink, key);
                }
                else{
                    return root;
                }

            }
            return nullptr;

        }

        Node* updateTreeAttributes(Node* node){ // updates both height and balance factor
            if(node){

                int left_Height = getHeight(node->llink);
                int right_Height = getHeight(node->rlink);

                node->height = 1 + std::max(left_Height, right_Height);
                node->bFactor = left_Height - right_Height;
                return node;
            }

            return nullptr;

        }

        Node* getMaxNode(Node* root) const{
            if(root){
                while(root->rlink)
                    root = root->rlink;
                return root;
            }
            return nullptr;
        }
        Node* getMinNode(Node* root) const{
            if(root){
                while(root->llink)
                    root = root->llink;
                return root;
            }
            return nullptr;
        }
        Node* deleteNodebyKey(Node* root, const Key& key) {
            if (!root) {
                return nullptr;  // could not  found
            }

            Node* balanceNode = nullptr;

            if (key < root->_key) {
                root->llink = deleteNodebyKey(root->llink, key);
                balanceNode = root;
            } else if (key > root->_key) {
                root->rlink = deleteNodebyKey(root->rlink, key);
                balanceNode = root;
            } else {
                // key foun!
                // node with only right child
                if (!root->llink) {
                    Node* temp = root->rlink;
                    if (temp) {
                        temp->parent = root->parent;
                    }
                    delete root;
                    return temp;

                // node with only left child
                } else if (!root->rlink) {
                    Node* temp = root->llink;
                    if (temp) {
                        temp->parent = root->parent;
                    }
                    delete root;
                    return temp;
                } else {
                    // node with 2 children
                    // inorder predecesor
                    Node* maxNode = getMaxNode(root->llink);

                    root->_key = maxNode->_key;
                    root->_info = maxNode->_info;
                    root->llink = deleteNodebyKey(root->llink, maxNode->_key);
                    balanceNode = root;
                    
                    // if (!temp) return nullptr;  // could not found

                    // temp->parent = root->parent;
                    // if (root->rlink) {
                    //     temp->rlink = root->rlink;
                    //     temp->rlink->parent = temp;
                    // } else {
                    //     temp->rlink = nullptr;
                    // }

                    // if (balanceNode) balanceTheTree(balanceNode);  // rearranging pointers

                    // delete root;
                }
            }

            updateTreeAttributes(root);
            return balanceNode;
        }

        void destroy(Node* node){
            if(node){
                destroy(node->llink);
                destroy(node->rlink);
                delete node;
            }
        }

// PUBLIC METHODS------------------------------------------------
    public:
        avl_tree() = default;
        avl_tree (const avl_tree& src) {
            _root = cpy(src._root);
        }
        ~avl_tree(){
            destroy(_root);
        }

        avl_tree& operator=(const avl_tree& src){

            destroy(_root);
            _root = cpy(src._root);
            return *this;
        }

        // insert (key, info) pair
        void insert(const Key& key, const Info& info){
            _root = insertNode(_root, key, info);
        }
        

        
        // check if given key is present
        bool isKeyPresent(const Key& key) const{
            return searchNode(_root, key) != nullptr;
        }
        

        
        bool deleteNodebyKey(const Key& key){
            return deleteNodebyKey(_root, key);
        }

        Info& operator[](const Key& key){
            Node* node = searchNode(_root, key);

            if(!node){
                _root = insertNode(_root, key, Info());
                node = searchNode(_root, key);
            }
            return node->_info;

        }
        const Info& operator[](const Key& key) const{
            Node* node = searchNode(_root, key);
            if(!node){ // key not found, return default info val
                return Info();
            }
            return node->_info;
        }
        // what else can be useful in such a collection?

        int calc_BF(Node* node) const{
            if (!node) return 0;
            else 
                return getHeight(node->llink) - getHeight(node->rlink); 
        }

        int getHeight(Node* nodeptr) const{
            return nodeptr ? nodeptr->height : 0;
        }

        friend ostream& operator<<(ostream& os, const avl_tree<Key, Info>& src){
            src.print(src._root);
            return os;
        }

        // void max_info()

};

