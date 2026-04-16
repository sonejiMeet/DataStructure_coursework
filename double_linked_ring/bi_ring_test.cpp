#include <iostream>
#include "bi_ring.h"
#include "bi_ring_test.h"

using namespace std;

void throwError(const string& message) {
    cerr << "Error: " << message << endl;
}
int main(void){

    // { // split_pos()
    //     bi_ring<int, string> seq, seq1, seq2;
        

    //     int keys[] = {1,2,3,4,5,6,7,8,9,10,11,12};
        
    //     for(const int& key : keys){
    //         seq.push_back(key, "inf");
    //     }
    //     auto itr = seq.begin();
    //     for (int i = 0; i < 1 && itr != seq.end(); ++i) {
    //         ++itr;
    //     }
        
    //     split_pos(seq, itr, true, seq1, 2, 7, seq2, 3, 10);
    //     cout << "seq: "<< seq << endl;
    //     cout << "seq1: "<< seq1 << endl;
    //     cout << "seq2: "<< seq2 << endl;

    //     // if(checkListContent(seq, "{0, inf}{1, inf}{22, inf}{23, inf}{24, inf}") == 0){
    //     //     cerr << "error, split_pos seq is not the same\n";
    //     // }
    //     // if(checkListContent(seq1, "{2, inf}{3, inf}{7, inf}{8, inf}{12, inf}{13, inf}{17, inf}{18, inf}") == 0){
    //     //     cerr << "error, split_pos seq1 is not the same\n";
    //     // }
    //     // if(checkListContent(seq2, "{4, inf}{5, inf}{6, inf}{9, inf}{10, inf}{11, inf}{14, inf}{15, inf}{16, inf}{19, inf}{20, inf}{21, inf}") == 0){
    //     //     cerr << "error, split_pos seq2 is not the same\n";
    //     // }

    // }

    {  
        //++it
        
        bi_ring<std::string, int> ring;
        ring.push_back("one", 1);
        ring.push_back("two", 2);
        ring.push_back("three", 3);
        ring.push_back("four", 4);
        ring.push_back("five", 5);

        bi_ring<string, int>::iterator itr = ring.begin();

        ++itr;
        if(itr.getKey() != "two" && itr.getInfo() != 2)
            throwError("++itr failed to increment");


        // it++

        bi_ring<string, int>::iterator itr3 = ring.begin();

        auto post_itr = itr3++;
        if(post_itr.getKey() != "one" && post_itr.getInfo() != 1)
            throwError("itr++ failed to increment case 1");

        if(itr3.getKey() != "two" && itr3.getInfo() != 2)
            throwError("itr++ failed to increment case 2");


        // --it

        bi_ring<string, int>::iterator itr2 = ring.end();

        --itr2;
        if(itr2.getKey() != "five" && itr2.getInfo() != 5)
            throwError("--itr failed to increment");
        
        // it--
    
        bi_ring<string, int>::iterator itr1 = ring.end();

        auto post_itrDec = itr1--;
        if(post_itrDec.getKey() != "" && post_itrDec.getInfo() != 0)
            throwError("itr-- failed to decrement case 1");

        if(itr1.getKey() != "five" && itr1.getInfo() != 5)
            throwError("itr-- failed to decrement case 2");
    
    }
    

    { // operator!= and operator==
        bi_ring<std::string, int> ring;

        auto it1 = ring.begin();
        auto it2 = ring.begin();

        if(!(it1 == it2)){
            throwError("operator== for iterator failed");
        }
        
        
        if(it1 != it2){
            throwError("operator!= for iterator failed");
        }
        
    }

    { // operator+ and operator-

        bi_ring<std::string, string> ring;
        ring.push_back("two", "2");
        ring.push_back("one", "1");
        ring.push_back("three", "3");
        ring.push_back("four", "4");
        ring.push_back("five", "5");

        auto it = ring.begin();

        auto a = it + 2;
        if(a.getKey() != "three" && a.getInfo() != "3"){
            throwError("operator+ move forward failed");
        }

        auto it1 = ring.end();

        auto a1  = it1 - 2;

        if(a1.getKey() != "four" && a1.getInfo() != "4"){
            throwError("operator- move backward failed");
        }


    }

    { // 


    }
    { //operator=
        bi_ring<string, int> ring1;

        ring1 = ring1;
        if(ring1.size() != 0){
            throwError("ring was self assigned to itself");
        }
        ring1.push_back("one", 1);
        ring1.push_back("two", 2);
        ring1.push_back("three", 3);
        ring1.push_back("four", 4);
        ring1.push_back("five", 5);
        ring1.push_back("six", 6);

        bi_ring<string, int> ring2;
        ring2.push_back("three", 3);
        ring2.push_back("one", 1);
        ring2.push_back("four", 4);
        ring2.push_back("six", 6);
        ring2.push_back("two", 2);
        ring2.push_back("five", 5);

        ring1 = ring2;

        checkListContent(ring1, "{three, 3}{one, 1}{four, 4}{six, 6}{two, 2}{five, 5}");
        
    }
    { // push_front
        bi_ring<string, int> ring;
        
        ring.push_front("one", 1);
        ring.push_front("two", 2);
        ring.push_front("three", 3);
        ring.push_front("four", 4);
        ring.push_front("five", 5);
        ring.push_front("six", 6);

        if(ring.size() != 6){
            throwError("push_front failed to push all the elements");
        }


    }

    {// pop_front
        bi_ring<string, int> ring;
        
        auto it = ring.pop_front();



        if(it != ring.end()){
            throwError("pop_front executed for an empty list");
        }


        ring.push_front("one", 1);
        ring.push_front("two", 2);
        ring.push_front("three", 3);
        ring.push_front("four", 4);
        ring.push_front("five", 5);
        ring.push_front("six", 6);

        auto it1 = ring.pop_front();
        
        if(it1.getKey() != "five" && it1.getInfo() != 5)
            throwError("case 1 the node pop_front removed had incorrect key");
    
        
        for(int i = 0; i < 5; i++)
            it1 = ring.pop_front();


        if(ring.size() != 0)
            throwError("case 2 ring should be empty");
        

        if(it1 != ring.end())
            throwError("case 3 iterator should return sentinel node because the list should be empty");

    }

    { // pop_back
        bi_ring<int, int> ring;

        if(ring.pop_back() != ring.get_sentinel()){
            throwError("pop_back somehow popped from an empty list");
        }
        
        ring.push_back(1,1);
        ring.push_back(2,2);
        ring.push_back(3,3);
        ring.push_back(4,4);
        ring.push_back(5,5);
        ring.push_back(6,6);

        auto itr = ring.pop_back(); // pop_back should return the new back which is (5,5)

        if(itr.getKey() != 5 || itr.getInfo() != 5){
            throwError("the node pop_back popped was incorrect");
        }

        ring.pop_back();
        ring.pop_back();
        ring.pop_back();
        ring.pop_back();
        ring.pop_back();
        
        auto it2 = ring.pop_back();
        
        if(it2 != ring.get_sentinel()){
            throwError("pop_back returned non-sentinel node on an empty list");
        }

        if(ring.size() != 0){
            throwError("pop_back failed to remove all nodes");
        }

    }

    { // push_back

        bi_ring<int, int> ring;

        ring.push_back(1,1);
        ring.push_back(2,2);
        ring.push_back(3,3);
        ring.push_back(4,4);
        ring.push_back(5,5);
        ring.push_back(6,6);

        if(ring.size() != 6){
            throwError("push_back did not correct push all nodes");
        }

    }

    { // clearList

        bi_ring<int, int> ring;
        ring.push_back(1,1);
        ring.push_back(2,2);
        ring.push_back(3,3);
        ring.push_back(4,4);
        ring.push_back(5,5);
        ring.push_back(6,6);
        

        ring.clearList();
        if(ring.size() != 0){
            cerr << "error clearList failed to delete all nodes\n";
        }


    }
    { // is_empty
        bi_ring<int, int> ring;
        if(ring.is_empty()){
            cerr << "list is not empty\n";
        }

    }

    { // insert
        bi_ring<string, int> ring;

        ring.push_back("one", 1);
        auto iter = ring.push_back("two", 2);
        ring.push_back("four", 4);
        ring.push_back("five", 5);
        auto iter3 = ring.push_back("seven", 7);
        ring.push_back("nine", 9);


        // checking if it inserted "zero" at the beginning correctly
        bi_ring<string, int>::iterator iter1 = ring.begin();


        ring.insert(iter1, "zero", 0);
        checkListContent(ring, "{zero, 0}{one, 1}{two, 2}{four, 4}{five, 5}{seven, 7}{nine, 9}");



        //checking if it inserted "ten" at the end correctly
        bi_ring<string, int>::iterator iter2 = ring.end();

        ring.insert(iter2, "ten", 10);
        checkListContent(ring, "{zero, 0}{one, 1}{two, 2}{four, 4}{five, 5}{seven, 7}{nine, 9}{ten, 10}");



        // testing inserting "three" after "two"
        
        if(iter != ring.end()){
            ring.insert(++iter, "three", 3);
        }
        checkListContent(ring, "{zero, 0}{one, 1}{two, 2}{three, 3}{four, 4}{five, 5}{seven, 7}{nine, 9}{ten, 10}");



        // testing inerting "six" before "seven"

        if(iter3 != ring.end()){
            ring.insert(iter3--, "six", 6);
        }
        checkListContent(ring, "{zero, 0}{one, 1}{two, 2}{three, 3}{four, 4}{five, 5}{six, 6}{seven, 7}{nine, 9}{ten, 10}");
    

    }
    { //  erase
        bi_ring<string, int> ring;

        auto itr1 = ring.push_back("one", 1);
        ring.push_back("two", 2);
        auto itr2 = ring.push_back("four", 4);
        ring.push_back("five", 5);
        ring.push_back("seven", 7);
        auto itr3 = ring.push_back("nine", 9);


        ring.erase(itr1);
        checkListContent(ring, "{two, 2}{four, 4}{five, 5}{seven, 7}{nine, 9}");


        ring.erase(itr2);
        checkListContent(ring, "{two, 2}{five, 5}{seven, 7}{nine, 9}");
    

        ring.erase(itr3);
        checkListContent(ring, "{two, 2}{five, 5}{seven, 7}");
    
    }
    { // getInfo

        bi_ring<string, int> ring;
        
        ring.push_back("one", 11);
        ring.push_back("two", 21);
        ring.push_back("three", 31);
        ring.push_back("six", 61);
        ring.push_back("four", 41);
        ring.push_back("two", 22);
        ring.push_back("five", 51);
        ring.push_back("six", 62);

        int info = 0;

        bool b2 = ring.getInfo("six", info, 3);

        if(b2 == true || info != 0){
            throwError("getInfo somehow retreive data that should not be there");
        }

        int inf = 0;

        bool b = ring.getInfo("six", inf, 1);

        if(!b || inf != 61){
            throwError("getInfo failed to retreive info for 1st occ of key six by reference");
        }

        int inf1 = 0;

        bool b1 = ring.getInfo("two", inf1, 2);
        if(!b1 || inf1 != 22){
            throwError("getInfo failed to retreive info for 2nd occ of key two by reference");
        }
    }
   
    {   // filter 
        bi_ring<std::string, int> source;
        source.push_back("uno", 1);
        source.push_back("due", 2);
        source.push_back("tre", 3);
        source.push_back("quattro", 4);
        source.push_back("cinque", 5);
        source.push_back("sei", 6);
        source.push_back("sette", 7);
        source.push_back("otto", 8);


        auto result = filter<string, int>(source, [](const string& str) {return str.size() > 3;});


        checkListContent(result, "{quattro, 4}{cinque, 5}{sette, 7}{otto, 8}");
    }

    { // join

        bi_ring<std::string, int> first;

        first.push_back("uno", 1);
        first.push_back("due", 1);
        first.push_back("tre", 2);
        first.push_back("quattro", 1);


        bi_ring<std::string, int> second;

        second.push_back("due", 1);
        second.push_back("tre", 1);
        second.push_back("quattro", 3);
        second.push_back("cinque", 5);


        bi_ring<std::string, int> result = join(first, second);

        checkListContent(result, "{uno, 1}{due, 2}{tre, 3}{quattro, 4}{cinque, 5}");

    }

    { // unique
        bi_ring<string, string> source;

        source.push_back("one", "uno");
        source.push_back("two", "due");
        source.push_back("three", "tre");
        source.push_back("one", "eins");
        source.push_back("two", "zwei");
        source.push_back("three", "drei");
        source.push_back("four", "vier");
        source.push_back("five", "cinque");
        source.push_back("six", "sechs");
        source.push_back("seven", "sieben");
        source.push_back("acht", "otto");


        auto result = unique<string, string>(source, [](const string&, const string& i1, const string& i2) {return i1 + "-" + i2;});
    

        checkListContent(result, "{one, uno-eins}{two, due-zwei}{three, tre-drei}{four, vier}{five, cinque}{six, sechs}{seven, sieben}{acht, otto}");
    }

    { // shuffle

        bi_ring<string, int> first;

        first.push_back("uno", 1);
        first.push_back("due", 2);
        first.push_back("tre", 3);
        first.push_back("quattro", 4);


        bi_ring<std::string, int> second;

        second.push_back("bir", 1);
        second.push_back("iki", 2);
        second.push_back("uc", 3);
        second.push_back("dort", 4);
        second.push_back("bes", 5);


        bi_ring<string, int> result = shuffle<string, int>(first, 1, second, 2, 3);


        checkListContent(result, "{uno, 1}{bir, 1}{iki, 2}{due, 2}{uc, 3}{dort, 4}{tre, 3}{bes, 5}{bir, 1}");

    }

    { // filter

        bi_ring<string, int> src;
        
        src.push_back("uno", 1);
        src.push_back("due", 2);
        src.push_back("tre", 3);
        src.push_back("quattro", 4);
        src.push_back("cinque", 5);
        src.push_back("sei", 6);
        src.push_back("sette", 7);
        src.push_back("otto", 8);
        bi_ring<string, int> result = filter<string, int>(src, "casa", "rigoletto");

        bi_ring<string, int> dst = src;

        // cout << result << endl;
        checkListContent(result, "{due, 2}{quattro, 4}{cinque, 5}{otto, 8}");


    }



    cout << "End of tests" << endl;
    return 0;
}


