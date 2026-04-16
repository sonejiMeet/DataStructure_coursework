#include "sequence.hpp"
#include "split.hpp"
#include <iostream>
#include <cstring>

using namespace std;
int main(){
    

    { // push and pop front functions
        Sequence<int, string> seq;

        { // push_front()
            
            
            seq.push_front(1, "Info1");

            if(seq.is_key(1, 1) == 0){
                cerr << "error, push_front failed\n";
            }     

            string info = "";
            if(seq.getInfo(info, 1, 1) == 0){
                cerr << "error, either no such key at occ or list empty\n";
            }
            if(info != "Info1"){
                cerr << "error, incorrect info with key\n";
            }

            seq.push_front(2, "Info2");
            seq.push_front(3, "Info3");

            if(seq.is_key_at_Head(3) == 0){
                cerr << "error, pushfront failed incorrect key at head\n";
            }
            if(seq.is_key_at_End(1) == 0){
                cerr << "error, pushfront failed incorrect key at end\n";
            }

            if(seq.size() != 3){
                cerr << "error, pushfront incorrect size\n";
            }
            
        }

        { // pop_front() 
            
            seq.push_front(4, "info4");
            seq.push_front(5, "info5");
            
            seq.pop_front();
            
            if(seq.is_key(4, 1) == 0){
                cerr << "error, pop_front failed\n";
            }     
            string info = "";
            if(seq.getInfo(info, 4, 1) == 0){
                cerr << "error, pop_front either no such key at occ or list empty\n";
            }
            if(info != "info4"){
                cerr << "error, pop_front incorrect info with key\n";
            }

            if(seq.is_key_at_Head(4) == 0){
                cerr << "error, pop_front failed incorrect key at head\n";
            }
            if(seq.is_key_at_End(1) == 0){
                cerr << "error, pop_front failed incorrect key at end\n";
            }
            seq.clear();
            if(seq.pop_front() != 0){
                cerr << "error, pop_front on an empty list\n";
            }

        }
    }
    
    {  // push and pop end functions
        Sequence<int, string> seq;
        
        {// push end()
            seq.push_end(1, "info1"); 
            seq.push_end(2, "info2");
            seq.push_end(3, "info3");

            if(seq.size() != 3){
                cerr << "error, pushend failed to push all elements\n";
            }
            if(seq.is_key_at_Head(1) == 0){
                cerr << "error, pushend, Head key does not match\n";
            }
            if(seq.is_key_at_End(3) == 0){
                cerr << "error, pushend, End key does not match\n";
            }
            string info = "";
            seq.getInfo(info, 1, 1);
            if(info != "info1"){
                cerr << "error, pushend incorrect info with key\n";
            }
        
        }
        
        { // pop_end()
            seq.push_end(4, "info4"); // case 1 & 2
            seq.push_end(5, "info5");
            
            if(seq.size() != 5){
                cerr << "error, pop_end failed to push all elements\n";
            }
            if(seq.is_key_at_Head(1) == 0){
                cerr << "error, pop_end, Head key does not match\n";
            }
            if(seq.is_key_at_End(5) == 0){
                cerr << "error, pop_end, End key does not match\n";
            }
            string info = "";
            seq.getInfo(info, 5, 1);
            if(info != "info5"){
                cerr << "error, pop_end incorrect info with key\n";
            }
            seq.clear(); // clear list

            if(seq.pop_end()){ // checking if pop_end returns true on an empty list
                cerr << "error, pop_end() on an empty list\n"; 
            }
        }
    }

    { // operator=
        Sequence<int, string> self_assign_seq;
        self_assign_seq = self_assign_seq;
        
        if(self_assign_seq.size() != 0){
            cerr << "Error, sequence was self assigned to itself\n";
        }
        self_assign_seq.push_end(1, "inf1");
        self_assign_seq.push_end(2, "inf2");
        self_assign_seq.push_end(4, "inf4");
        self_assign_seq.push_end(6, "inf6");
        self_assign_seq.push_end(3, "inf3");
        
        checkListContent(self_assign_seq, "{1, inf1}{2, inf2}{4, inf4}{6, inf6}{3, inf3}");
    }
    { // num_of_key_occ()
        Sequence<int, string> num_key_occ_seq;

        num_key_occ_seq.push_end(1, "inf1");
        num_key_occ_seq.push_end(2, "inf2");
        num_key_occ_seq.push_end(4, "inf4");
        num_key_occ_seq.push_end(6, "inf6");
        num_key_occ_seq.push_end(5, "inf5");
        num_key_occ_seq.push_end(4, "inf4");
        num_key_occ_seq.push_end(5, "inf5");
        
        // checking random  keys and its occurences in the list above
        if(num_key_occ_seq.num_of_key_occ(4) != 2 
        && num_key_occ_seq.num_of_key_occ(5) != 2 
        && num_key_occ_seq.num_of_key_occ(6) != 1){
            cerr << "Error, number of keys do not match as in the sequence\n";
        }
    }
 
    { // size()
        Sequence<int, string> seq;

        if(seq.size() != 0){
            cerr << "error, size() on empty sequence\n";
        }

        seq.push_end(1, "inf1");
        seq.push_end(2, "inf2");
        seq.push_end(3, "inf3");
        
        if(seq.size() != 3){
            cerr << "error, size unexpected, case 2\n";
        }

        seq.clear();
        if(seq.size() != 0){
            cerr << "size on an empty list failed, case 3\n";
        }

    }

    { // clear()
        Sequence<int, string> clear_seq;
        
        clear_seq.push_end(1, "inf1");
        clear_seq.push_end(2, "inf2");
        clear_seq.push_end(3, "inf3");

        clear_seq.clear();
        if(clear_seq.size() != 0){
            cerr << "error, clear() failed to clear the sequence\n";
        }
        
    }   

    { // getInfo()

        Sequence<int, string> getInfo_seq;

        getInfo_seq.push_end(1, "inf1,1");
        getInfo_seq.push_end(2, "inf2,1"); // case 1
        getInfo_seq.push_end(5, "inf5,1");
        getInfo_seq.push_end(8, "inf8,1");
        getInfo_seq.push_end(2, "inf2,2");
        getInfo_seq.push_end(8, "inf8,2"); // case 2
        getInfo_seq.push_end(2, "inf2,3");
        getInfo_seq.push_end(6, "inf6,1");

        string info1 = "";
        if(getInfo_seq.getInfo(info1, 2, 1) == 0){
            cerr << "error, getInfo failed to retrieve info that exists, case 1\n";
        }
        if(info1 != "inf2,1"){
            cerr << "error, getInfo retrieved incorrect info, case 2\n";
        }

        string info2 = "";        
        if(getInfo_seq.getInfo(info2, 8, 2) == 0){
            cerr << "error, getInfo failed to retrieve info that exists case 3\n";
        }
        if(info2 != "inf8,2"){
            cerr << "error, getInfo retrived incorrect info, case 4\n";
        }

        string info3 = "";
        if(getInfo_seq.getInfo(info3, 8, 3) != 0){
            cerr << "error, getInfo retrieved info which does not exist for the provided key and occ\n";
        }
        if(info3 != ""){
            cerr << "error, getInfo retrieved unexpected info\n";
        }
    }

    { // insertAfter()
        Sequence<int, string> seq;

        seq.push_end(1, "inf1,1");
        seq.push_end(2, "inf2,1");
        seq.push_end(5, "inf5,1");
        seq.push_end(8, "inf8,1");
        seq.push_end(2, "inf2,2"); // attempts to add key and info after this node
        seq.push_end(6, "inf6,1");

        bool result = seq.insertAfter(3, "inf3,1", 2, 2);

        if(result == 0){
            cerr << "error, insertAfter was unsuccesfull, case 1\n";
        }
        if(seq.size() != 7){
            cerr << "error, incorrect size after insertAfter()\n";
        }
        if(checkListContent(seq, "{1, inf1,1}{2, inf2,1}{5, inf5,1}{8, inf8,1}{2, inf2,2}{3, inf3,1}{6, inf6,1}") == 0){
            cerr << "error, insertAfter failed to successfully add key and info\n";
        }

        bool result1 = seq.insertAfter(10, "inf10,1", 8, 2); // this should be false since no 2nd occ of key 8 in above sequence
        if(result1 != 0){
            cerr << "error, insertAfter inserted after occurence of specific key that does not exist in the list, case 2\n";
        }
    }

    { // popNode_by_keyOcc()
        Sequence<int, string> seq;

        seq.push_end(1, "inf1,1");
        seq.push_end(2, "inf2,1");
        seq.push_end(5, "inf5,1");
        seq.push_end(8, "inf8,1");
        seq.push_end(2, "inf2,2");
        seq.push_end(6, "inf6,1");
        seq.push_end(7, "inf7,1");

        if(seq.popNode_by_keyOcc(2, 2) == 0){
            cerr << "popNode_bykeyOcc was unsuccessfull\n";
        }
        if(checkListContent(seq, "{1, inf1,1}{2, inf2,1}{5, inf5,1}{8, inf8,1}{6, inf6,1}{7, inf7,1}") == 0){
            cerr << "error, popNode_bykeyOcc did not remove node correct node, case 1\n";
        }
        if(seq.size() != 6){
            cerr << "error, popNode_bykeyOcc unexpected list size after called\n";
        }

    }

    { // getNode_by_startPos()

        Sequence<int, string> seq;

        if(seq.getNode_by_startPos(1) != nullptr){
            cerr << "error, getNode_by_startPos is non-null for empty list\n";
        }
        seq.push_end(1, "inf1,1");
        seq.push_end(2, "inf2,1");
        seq.push_end(5, "inf5,1"); // case 1
        seq.push_end(7, "inf7,1");
        seq.push_end(2, "inf2,2");
        seq.push_end(8, "inf8,1"); // case 2
        seq.push_end(2, "inf2,3");
        seq.push_end(6, "inf6,1");

        if(seq.getNode_by_startPos(2)->key != 5){
            cerr << "error getNode_by_startPos failed to retrieve node by given position, case 1\n";
        }
        if(seq.getNode_by_startPos(2)->info != "inf5,1"){
            cerr << "error getNode_by_startPos failed to retrieve node by given position, case 1\n";
        }
        if(seq.getNode_by_startPos(5)->key != 8){
            cerr << "error getNode_by_startPos failed to retrieve node by given position, case 2\n";
        }
        if(seq.getNode_by_startPos(5)->info != "inf8,1"){
            cerr << "error getNode_by_startPos failed to retrieve node by given position, case 2\n";
        }
    }

    { // getNode_by_keyOcc()

        Sequence<int, string> seq;
        
        if(seq.getNode_by_keyOcc(1, 1) != nullptr){
            cerr << "error, getNode_by_keyOcc failed on empty list, case 1\n";
        }
        seq.push_end(1, "inf1,1"); // case 2
        seq.push_end(2, "inf2,1");
        seq.push_end(5, "inf5,1");
        seq.push_end(6, "inf6,1");
        seq.push_end(2, "inf2,2"); // case 3
        seq.push_end(8, "inf8,1");
        seq.push_end(2, "inf2,3");
        seq.push_end(6, "inf6,2"); // case 4

        if(seq.getNode_by_keyOcc(2, 2)->key != 2){
            cerr << "error, getNode_by_keyOcc, unexpected key, case 3\n";
        }
        if(seq.getNode_by_keyOcc(2, 2)->info != "inf2,2"){
            cerr << "error, getNode_by_keyOcc, unexpected info, case 3\n";
        }

        if(seq.getNode_by_keyOcc(6, 2)->key != 6){
            cerr << "error, getNode_by_keyOcc, unexpected key, case 4\n";
        }
        if(seq.getNode_by_keyOcc(6, 2)->info != "inf6,2"){
            cerr << "error, getNode_by_keyOcc, unexpected info, case 4\n";
        }
    }
    
    { // split_pos()
        Sequence<int, string> seq, seq1, seq2;

        int keys[] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24};
     
        for(const int& key : keys){
            seq.push_end(key, "inf");
        }
        
        split_pos(seq, 2, 2, 3, 4, seq1, seq2);

        if(checkListContent(seq, "{0, inf}{1, inf}{22, inf}{23, inf}{24, inf}") == 0){
            cerr << "error, split_pos seq is not the same\n";
        }
        if(checkListContent(seq1, "{2, inf}{3, inf}{7, inf}{8, inf}{12, inf}{13, inf}{17, inf}{18, inf}") == 0){
            cerr << "error, split_pos seq1 is not the same\n";
        }
        if(checkListContent(seq2, "{4, inf}{5, inf}{6, inf}{9, inf}{10, inf}{11, inf}{14, inf}{15, inf}{16, inf}{19, inf}{20, inf}{21, inf}") == 0){
            cerr << "error, split_pos seq2 is not the same\n";
        }

    }

    { // splitkey
        Sequence<int, string> seq, seq1, seq2;

        int keys[] = {0,1,2,3,4,5,6,4,8,9,4,11,12,2,14,15,11,17,23,19,20,21,22,23,24};
     
        for(const int& key : keys){
            seq.push_end(key, "inf");
        }
    
        split_key(seq, 4, 2, 3, 2, 2,seq1,seq2);
        
        if(checkListContent(seq, "{0, inf}{1, inf}{2, inf}{3, inf}{4, inf}{5, inf}{6, inf}{17, inf}{23, inf}{19, inf}{20, inf}{21, inf}{22, inf}{23, inf}{24, inf}") == 0){
            cerr << "error, split_key seq is not the same\n";
        }
        if(checkListContent(seq1, "{4, inf}{8, inf}{9, inf}{12, inf}{2, inf}{14, inf}") == 0){
            cerr << "error, split_key seq1 is not the same\n";
        }
        if(checkListContent(seq2, "{4, inf}{11, inf}{15, inf}{11, inf}") == 0){
            cerr << "error, split_key seq2 is not the same\n";
        }
    }
    cout << "End of tests" << endl;
    
   return 0; 
}