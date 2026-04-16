#include <iostream>
#include "avl_tree.hpp"
#include <fstream>
#include <map>
#include <unordered_map>
#include <chrono>

using namespace std;

avl_tree<string, int> count_words(istream& is) {
    avl_tree<string, int> wcnt;
    string word;
    while (is >> word) {
        wcnt[word]++;
    }

    return wcnt;
}


int main(void){

    // {  
    //     avl_tree<int, int> avl;
    //     srand(420);
    //     int c = 0;
    //     while(c < 24){
    //         int random = rand() % 1000;
    //         avl.insert(random, 68);
    //         c++;
    //     }

    //     cout << avl;   
    //     cout << endl << endl << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n";

    //     avl.deleteNodebyKey(611);
    //     cout << avl;   
    //     cout << endl << endl << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n";

    // }


    // {  
        // avl_tree<int, int> avl;
        // srand(420);
        // int c = 0;
        // while(c < 10){
        //     int random = rand() % 100;
        //     avl.insert(random, 10);
        //     c++;
        // }

        // cout << avl;   
        // cout << endl << endl << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n";

        // avl.deleteNodebyKey(611);
        // cout << avl;   
        // cout << endl << endl << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n";

    // }


    // { // insert() different cases

    //     //case1
    //     cout << "-------case1---\n";
    //     avl_tree<int, int> avl1;
        
    //     avl1[20];
    //     avl1[4];
        
    //     cout << avl1;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     avl1[15];
    //     cout << avl1;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     //case2
    //     cout << "-------case2---\n";
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
    //     avl_tree<int, int> avl2;
        
    //     avl2.insert(20, 1);
    //     avl2.insert(4, 1);
    //     avl2.insert(3, 1);
    //     avl2.insert(9, 1);
    //     avl2.insert(26, 1);

    //     cout << avl2;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     avl2.insert(15, 1);
    //     cout << avl2;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     //case3
    //     cout << "-------case3---\n";
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
    //     avl_tree<int, int> avl3;

    //     avl3.insert(20, 1);
    //     avl3.insert(4, 1);
    //     avl3.insert(3, 1);
    //     avl3.insert(9, 1);
    //     avl3.insert(26, 1);
    //     avl3.insert(2, 1);
    //     avl3.insert(7, 1);
    //     avl3.insert(11, 1);
    //     avl3.insert(21, 1);
    //     avl3.insert(30, 1);

    //     cout << avl3;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
        
    //     avl3.insert(15, 1);

    //     cout << avl3;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
  
    // }



    // { // operator[]
    //     avl_tree<int, char> avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
    //     cout << "checking if operator[] inserts properly\n";
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
    //     avl[4] = 'a';
    //     cout << avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
        
    //     avl[5] = 'b';
    //     cout << avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
        
    //     avl[10] = 'c';
    //     cout << avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
        
    //     avl[1] = 'd';
    //     cout << avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
        
    //     avl[3] = 'e';
    //     cout << avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     cout << "changing info of keys\n\n";
    //     cout << "(4, 'a') -> (4, 'f')\n";
    //     cout << "(5, 'b') -> (5, 'g')\n";
    //     cout << "(10, 'c') -> (10, 'h')\n";
    //     cout << "(1, 'd') -> (1, 'i')\n";
    //     cout << "(3, 'e') -> (3, 'j')\n";
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
        
    //     avl[4] = 'f';
    //     avl[5] = 'g';
    //     avl[10] = 'h';
    //     avl[1] = 'i';
    //     avl[3] = 'j';
    //     cout << avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    // }



    // { // const operator[]
    //     avl_tree<int, char> avl;

    //     avl[46] = 'a';
    //     avl[24] = 'b';
    //     avl.insert(81, 'c');
    //     avl.insert(53, 'd');

    //     const char& info1 = avl[46];
    //     const char& info2 = avl[24];
    //     const char& info3 = avl[81];
    //     const char& info4 = avl[53];

    //     const char& info5 = avl[14]; // this key doesnt exist in the tree
    //     const char& info6 = avl[75]; // this key doesnt exist in the tree
    //     const char& info7 = avl[57]; // this key doesnt exist in the tree

    //     if(info1 != 'a'){
    //         cerr << "error un incorrect info tied to key value 46\n";
    //     }
    //     if(info2 != 'b'){
    //         cerr << "error un incorrect info tied to key value 24\n";
    //     }
    //     if(info3 != 'c'){
    //         cerr << "error un incorrect info tied to key value 81\n";
    //     }
    //     if(info4 != 'd'){
    //         cerr << "error un incorrect info tied to key value 53\n";
    //     }

    //     //checking if info of key that doesnt exist is properly set to default
    //     if(info5 != '\0'){
    //         cerr << "error info of key that doesnt exist is not default\n";
    //     }

    //     if(info6 != '\0'){
    //         cerr << "error info of key that doesnt exist is not default\n";
    //     }
    //     if(info7 != '\0'){
    //         cerr << "error info of key that doesnt exist is not default\n";
    //     }

    // }



    // { // operator= 
    //     avl_tree<int, int> avl_first;
    //     avl_tree<int, int> avl_second;

    //     // inserting data to avl_second
    //     avl_second.insert(1, 1);
    //     avl_second.insert(2, 2);
    //     avl_second.insert(2, 2);
    //     avl_second.insert(3, 3);
    //     avl_second.insert(4, 4);
    //     avl_second.insert(5, 5);
    //     avl_second.insert(5, 5);
    //     avl_second.insert(6, 6);
    //     avl_second.insert(7, 7);
    //     avl_second.insert(7, 7);
        
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
        
    //     cout << "avl_second\n";
    //     cout << avl_second;

    //     // assigning populated object to an empty object
    //     cout << "avl_first = avl_second\n";
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
    //     avl_first = avl_second;

    //     cout << avl_first;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
    
    //     avl_tree<int, int> avl1;
    //     avl_tree<int, int> avl2;

    //     //empty = empty list
    //     cout << "empty = empty list\n";
    //     avl1 = avl2;
    //     cout << avl1;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     avl_tree<int, int> avl_first2;
    //     avl_tree<int, int> avl_second2;

    //     avl_first2.insert(1, 1);
    //     avl_first2.insert(2, 2);
    //     avl_first2.insert(2, 2);
    //     avl_first2.insert(3, 3);
    //     avl_first2.insert(4, 4);
    //     avl_first2.insert(5, 5);

    //     // populated = empty object
    //     cout << "avl_first2 = avl_second2\n";
    //     avl_first2 = avl_second2;
    //     cout << avl1;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    // }



    // { // isKeyPresent()
    //     avl_tree<int, int> avl2;

    //     avl2.insert(1, 1);
    //     avl2.insert(2, 2);
    //     avl2.insert(2, 2);
    //     avl2.insert(3, 3);
    //     avl2.insert(4, 4);
    //     avl2.insert(5, 5);

    //     if(avl2.isKeyPresent(6) == true){
    //         cerr << "error key found that shouldnt exist\n";
    //     }
    //     if(avl2.isKeyPresent(5) == false){
    //         cerr << "error key that should exist wasnt found\n";
    //     }
    // }
    
    // { // different deleting cases
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
    //     cout << "deleting left side to check rebalance\n";

    //     avl_tree<int, int> avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
        
    //     avl[2];
    //     avl[1];
    //     avl[4];
    //     avl[5];
    //     avl[3];

    //     cout << avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     avl.deleteNodebyKey(1);

    //     cout << avl;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";


    //     // deleting the root node
    //     cout << "deleting the root node\n";
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";
    //     avl_tree<int, int> avl1;

    //     avl1[5];
    //     avl1[12];
    //     avl1[7];
    //     avl1[15];
    //     avl1[10];
    //     avl1[20];
    //     avl1[25];
    //     avl1[30];

    //     cout << avl1;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     avl1.deleteNodebyKey(12);
    //     cout << avl1;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";


    //     cout << "deleting a node with two child\n";
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     avl_tree<int, int> avl2;

    //     int arr[14] = {5, 8,7,9,6,15,18,10,50,30,45,58,47,65};
    //     for(size_t i=0; i< sizeof(arr)/sizeof(arr[0]); ++i){
    //         avl2[arr[i]]; 
    //     }

    //     cout << avl2;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    //     avl2.deleteNodebyKey(45);
    //     cout << avl2;
    //     cout << "_ _ _ _ __  _ _ _ _ _ _ _ __ _ _ ___ _ _ __ _ __  _ _  _ _ _  _ _ _ _ _  _ __ _ _ __ _ __  _ _ __ _ _ __ _ _ _ __ _   _    __ _ __ _ _ _ _ _ _ _\n\n";

    // }


    //  { //deleteNodebykey() deleting nodes from one side of the root node to check rebalancing 
    //     avl_tree<int, int> avl2;
    //     cout << endl << endl << "____________________________________________________________________\n";

    //     int arr[19] = {289, 429, 114, 180, 204, 144, 16, 92, 183, 173, 112, 184, 12, 264, 54, 422, 217, 279, 495};
    //     for(size_t i=0; i< sizeof(arr)/sizeof(arr[0]); ++i){
    //         avl2[arr[i]]; 
    //     }
    //     cout << endl << endl << "____________________________________________________________________\n";
    //     cout << "Initial tree, deleting node from one side to check rebalancing\n";
    //     cout << avl2;

    //     cout << endl << endl << "_____________________________________________________________________\n";
    //     cout << "Deleting node with key: 114\n";
    //     avl2.deleteNodebyKey(114);
    //     cout << endl << endl << "_____________________________________________________________________\n";
    //     cout << avl2;

    //     cout << "Deleting node with key: 112\n";
    //     avl2.deleteNodebyKey(112);
    //     cout << endl << endl << "_____________________________________________________________________\n";
    //     cout << avl2;

    //     cout << "Deleting node with key: 54\n";
    //     avl2.deleteNodebyKey(54);
    //     cout << endl << endl << "_____________________________________________________________________\n";
    //     cout << avl2;

    //     cout << "Deleting node with key: 173\n";
    //     avl2.deleteNodebyKey(173);
    //     cout << endl << endl << "_____________________________________________________________________\n";
    //     cout << avl2;

    //     cout << "Deleting node with key: 92\n";
    //     avl2.deleteNodebyKey(92);
    //     cout << endl << endl << "_____________________________________________________________________\n";
    //     cout << avl2;

    //     cout << endl << endl << "_____________________________________________________________________\n";

    // }


    // /* checking delete(), case when _root node becomes part of subtree by unbalacning 
    // and then add back same elements to see parent pointers
    // */
    // {
    //     cout << "case when _root node becomes part of ";
    //     avl_tree<int, int> avl2;
    //     cout << endl << endl << "____________________________________________________________________\n";

    //     avl2[289];
    //     avl2[429];
    //     avl2[114];
    //     avl2[180];
    //     avl2[204];
    //     avl2[144];
    //     avl2[16];
    //     avl2[92];

    //     cout << endl << endl << "____________________________________________________________________\n";
    //     cout << avl2;
        
    //     cout << endl << endl << "_____________________________________________________________________\n";
    //     cout << "deleting few nodes until _root node changes to subtree\n";
    //     avl2.deleteNodebyKey(289);
    //     avl2.deleteNodebyKey(204);
    //     avl2.deleteNodebyKey(429);
        
    //     cout << avl2;
    //     cout << endl << endl << "_____________________________________________________________________\n";
    //     cout << "inserting the same keys deleted before\n";
    //     avl2.insert(289, 10);
    //     avl2.insert(204, 10);
    //     avl2.insert(429, 10);
    //     cout << avl2;
    //     cout << endl << endl << "_____________________________________________________________________\n";

    // }



    { // test std::unordered_map we will compare it with our avl implementation
        for (int rep = 0; rep < 20; ++rep)
        {
            ifstream is("beagle_voyage.txt");
            if (!is)
            {
                cout << "Error opening input file.\n";
                return 1;
            }
            auto start_time = std::chrono::high_resolution_clock::now();
            string word;
            unordered_map<string, int> wc; // counting word occurrences in the stream
            while (is >> word)
            {
                wc[word]++;
            }
            auto end_time = std::chrono::high_resolution_clock::now();
            auto time = end_time - start_time;
            std::cout << "unordered_map, Ellapsed time: " << time/std::chrono::milliseconds(1)
            << " ms.\n";

            is.close();
        }

    }



    { // test std::map we will compare it with our avl implementation
        for (int rep = 0; rep < 20; ++rep)
        {
            ifstream is("beagle_voyage.txt");
            if (!is)
            {
                cout << "Error opening input file.\n";
                return 1;
            }
            auto start_time = std::chrono::high_resolution_clock::now();
            string word;
            map<string, int> wc; // counting word occurrences in the stream
            while (is >> word)
            {
                wc[word]++;
            }
            auto end_time = std::chrono::high_resolution_clock::now();
            auto time = end_time - start_time;
            std::cout << "map, Ellapsed time: " << time/std::chrono::milliseconds(1) << " ms.\n";

            is.close();
        }

    }
    cout << endl;


    { // our avl implementation
        for (int rep = 0; rep < 20; ++rep) {
            std::ifstream File("beagle_voyage.txt");

            if (!File.is_open()) {
                std::cerr << "Error opening input file.\n";
                return 1;
            }

            auto start_time = std::chrono::high_resolution_clock::now();

            avl_tree< string, int> wordCount = count_words(File);

            auto end_time = std::chrono::high_resolution_clock::now();
            auto time = end_time - start_time;
            std::cout << "avl, Ellapsed time: " << time/std::chrono::milliseconds(1) << " ms.\n";

            File.close();
        }

    }



    cout << "End of tests\n";


    return 0;
}