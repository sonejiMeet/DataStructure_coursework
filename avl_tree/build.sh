#!/bin/bash

if g++ -Wall -Wextra -Wpedantic avl_tree_test.cpp -o main -O2; 
then
./main
fi