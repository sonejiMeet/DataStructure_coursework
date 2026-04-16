#include <iostream>
#include "sequence.hpp"
//Function #1 - create two sequences by splitting the existing one
//(move selected elements from the source collection seq
// to target collections: seq1, seq2)

template <typename Key, typename Info>
void split_pos(Sequence <Key, Info>& seq, int start_pos,
               int len1, int len2, int count,
               Sequence <Key, Info>& seq1, Sequence <Key, Info>& seq2)
{
    // init iterator
    // typename Sequence<Key, Info>::Iterator 
     
    typename Sequence<Key, Info>::Iterator it = seq.begin();
    
    for (int i = 0; i < start_pos; i++) {
        if (it != seq.end()) {
            ++it;
        }
    }

    for (int i = 0; i < count; i++){
        for (int i = 0; i < len1; ++i) {
            if (it != seq.end()) {
                seq1.push_end((*it)->key, (*it)->info);
                seq.pop_Node((*it));
                ++it;
            }
        }
        for (int i = 0; i < len2; i++) {
            if (it != seq.end()) {
                seq2.push_end((*it)->key, (*it)->info);
                seq.pop_Node((*it));
                ++it;
            }
        }
    }
}

template <typename Key, typename Info>
void split_key(Sequence <Key, Info>& seq, const Key& start_key, int start_occ,
               int len1, int len2, int count,
               Sequence <Key, Info>& seq1, Sequence <Key, Info>& seq2)
{

    auto it = seq.begin();

    int count_occ = 0;    
    while(*it && it != seq.end()){
        if((*it)->key == start_key){
            count_occ++;
            if(count_occ == start_occ) break;
        }
        ++it;
    }

    for (int i = 0; i < count; i++){
        for (int i = 0; i < len1; i++) {
            if (it != seq.end()) {
                seq1.push_end((*it)->key, (*it)->info);
                seq.pop_Node((*it));
                ++it;
            }
        }
        for (int i = 0; i < len2; i++) {
            if (it != seq.end()) {
                seq2.push_end((*it)->key, (*it)->info);
                seq.pop_Node((*it));
                ++it;
            }
        }
    }
}

// ----Implementation of split functions without iterators-----

// template <typename Key, typename Info>
// void split_pos(Sequence <Key, Info>& seq, int start_pos,
//                int len1, int len2, int count,
//                Sequence <Key, Info>& seq1, Sequence <Key, Info>& seq2)
// {
//     auto* node = seq.getNode_by_startPos(start_pos);
//     seq1.clear();
//     seq2.clear();
    
//     for (int i = 0; i < count; i++){
//         if(node){
//             for (int j = 0; j < len1; j++) {
//                 seq1.push_end(node->key, node->info);
//                 seq.pop_Node(node);
                
//                 node = node->next;
//             }
//             for (int k = 0; k < len2; k++) {
//                 seq2.push_end(node->key, node->info);
//                 seq.pop_Node(node);
                
//                 node = node->next;
//             }
//         }
        
//     }
// }
//function 2
// template <typename Key, typename Info>
// void split_key(Sequence <Key, Info>& seq, const Key& start_key, int start_occ,
//                int len1, int len2, int count,
//                Sequence <Key, Info>& seq1, Sequence <Key, Info>& seq2)
// {
//     auto* node = seq.getNode_by_keyOcc(start_key, start_occ);
//     seq1.clear();
//     seq2.clear();
//     for (int i = 0; i < count; i++){
//         if(node){
//             for (int j = 0; j < len1; j++) {
//                 seq1.push_end(node->key, node->info);
//                 seq.pop_Node(node);
                
//                 node = node->next;
//             }
//             for (int k = 0; k < len2; k++) {
//                 seq2.push_end(node->key, node->info);
//                 seq.pop_Node(node);
                
//                 node = node->next;
//             }
//         }
//     }
    
// }
