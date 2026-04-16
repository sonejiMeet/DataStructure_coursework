#include "bi_ring.h"
#include <functional>

// template <typename Key, typename Info>
// void split_pos(bi_ring<Key, Info>& source, typename bi_ring<Key, Info>::iterator itr, bool direction,
//                bi_ring<Key, Info>& result1, int step1, int length1,
//                bi_ring<Key, Info>& result2, int step2, int length2)
// {

//     auto moveIterator = [&itr, &source, direction]() {
//         if (direction) {
//             ++itr;
//             if (itr == source.end()) {
//                 itr = source.begin();
//             }
//         } else {
//             if (itr == source.begin()) {
//                 itr = source.end();
//             }
//             --itr;
//         }
//     };

//     while (true) {
//         bool addedToResult1 = false;
//         bool addedToResult2 = false;

//         for (int i = 0; i < step1 && itr != source.end(); ++i) {
//             if (result1.size() < length1) {
//                 result1.push_back(itr.getKey(), itr.getInfo());
//                 addedToResult1 = true;
//             }
//             moveIterator();
//             // Handle wrap-around case in reverse direction
//             if (!direction && itr == source.end()) {
//                 itr = source.begin();
//             }
//         }

//         for (int i = 0; i < step2 && itr != source.end(); ++i) {
//             if (result2.size() < length2) {
//                 result2.push_back(itr.getKey(), itr.getInfo());
//                 addedToResult2 = true;
//             }
//             moveIterator();
//             // Handle wrap-around case in reverse direction 
//             if (!direction && itr == source.end()) {
//                 itr = source.begin();
//             }
//         }

//         if (!addedToResult1 && !addedToResult2) {
//             break;
//         }
//     }
    
// }


template<typename Key, typename Info>
bi_ring<Key, Info> filter(const bi_ring<Key, Info>& source, bool (pred)(const Key&)) {
    
    bi_ring<Key, Info> result;

        for (auto it = source.const_begin(); it != source.const_end(); ++it) {
            if (pred(it.getKey())) {
                result.push_back(it.getKey(), it.getInfo());
            }
        }

    return result;
}

template<typename Key, typename Info>
bi_ring<Key, Info> join(const bi_ring<Key, Info>& first, const bi_ring<Key, Info>& second) {
    
    bi_ring<Key, Info> result;
    for (auto it1 = first.const_begin(); it1 != first.const_end(); ++it1) {
        bool keyExists = false;

        for (auto it2 = second.const_begin(); it2 != second.const_end(); ++it2) {
            if (it1.getKey() == it2.getKey()) {
                result.push_back(it1.getKey(), it1.getInfo() + it2.getInfo());
                keyExists = true;
                break;
            }
        }

        if (!keyExists)
            result.push_back(it1.getKey(), it1.getInfo());
    }

    for (auto it2 = second.const_begin(); it2 != second.const_end(); ++it2) {
        if (!result.does_key_exist(it2.getKey())) {
            result.push_back(it2.getKey(), it2.getInfo());
        }
    }

    return result;
}


template<typename Key, typename Info>
bi_ring<Key, Info> unique(const bi_ring<Key, Info>& source,
                          Info(aggregate)(const Key&, const Info&, const Info&)) {
    
    bi_ring<Key, Info> result;

    for (auto it = source.const_begin(); it != source.const_end(); ++it) {
        bool keyExists = false;

        for (auto it1 = result.const_begin(); it1 != result.const_end(); ++it1) {
            if (it.getKey() == it1.getKey()) {
                keyExists = true;
                break;
            }
        }

        if (!keyExists) {
            Info aggrdInfo = it.getInfo();

            for (auto it1 = it + 1; it1 != source.const_end(); ++it1) {
                if (it.getKey() == it1.getKey()) {
                    aggrdInfo = aggregate(it.getKey(), aggrdInfo, it1.getInfo());
                }
            }

            result.push_back(it.getKey(), aggrdInfo);
        }
    }
    return result;
}

template<typename Key, typename Info>
bi_ring<Key, Info> shuffle(const bi_ring<Key, Info>& first, unsigned int fcnt,
                            const bi_ring<Key, Info>& second, unsigned int scnt,
                            unsigned int reps) {

                                
    bi_ring<Key, Info> result;

    auto it1 = first.const_begin();
    auto it2 = second.const_begin();

    
    for (unsigned int rep = 0; rep < reps; ++rep) {

        for (unsigned int i = 0; i < fcnt; ++i, ++it1) {
            if(it1 == first.const_end()){
                it1 = first.const_begin();
            }
            result.push_back(it1.getKey(), it1.getInfo());
        
        }

        for (unsigned int i = 0; i < scnt; ++i, ++it2) {
            if(it2 == second.const_end()){
                it2 = second.const_begin();
            }
            result.push_back(it2.getKey(), it2.getInfo());
        }
    }

    return result;
}


template<typename Key, typename Info>

bi_ring<Key, Info> filter(const bi_ring<Key, Info>& source, const Key& low, const Key& high){

    bi_ring<Key, Info> result;
    

    for(auto it = source.const_begin(); it != source.const_end(); ++it){
        if(low < it.getKey() && it.getKey() < high){
            result.push_back(it.getKey(), it.getInfo());
        }
    }
    return result;
}