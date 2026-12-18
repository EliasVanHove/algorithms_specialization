#include "min_cut.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
int main(){
    std::ifstream infile("kargerMinCut.txt");
    std::string line;

    std::map<int, std::vector<int>> structure_original;
    std::map< std::pair<int, int>, int > edge_dict_original;

    while(std::getline(infile, line)){
        std::istringstream iss(line);
        int leader;
        if(!(iss>>leader)){
            continue;
        }
        std::vector<int> neighbours_of_leader;
        int neighbour;
        while(iss >> neighbour){
            neighbours_of_leader.push_back(neighbour);
        }

        for(int i = 0; i<neighbours_of_leader.size(); i++){
            if(neighbours_of_leader[i]<leader){
                edge_dict_original.insert({ std::make_pair(neighbours_of_leader[i], leader), 1 });
            }
            else{
                edge_dict_original.insert({ std::make_pair(leader, neighbours_of_leader[i]), 1 });
            }
        }
        structure_original.insert({leader, neighbours_of_leader});
    }
    print_structure(structure_original);
    print_edge_dict(edge_dict_original);
    int current = min_cut(structure_original, edge_dict_original);
    std::cout<<current<<std::endl;
    int trials = 10000;
    for(int i=0; i<trials; i++){
        int value = min_cut(structure_original, edge_dict_original);
        if(value < current){
            current = value;
            std::cout<<current<<std::endl;
        }
    }
};