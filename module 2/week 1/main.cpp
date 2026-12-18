#include "Kosaraju.hpp"
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <bits/stdc++.h>

int main(){
    std::ifstream infile("SCC.txt");
    std::string line;
    std::map<int, std::vector<int>> GRAPH;
    for (int i = 1; i <= 875714; i++) GRAPH[i];  

    while(std::getline(infile, line)){
        //WRONG STRUCTURE
        std::istringstream ss(line);
        int leader;
        std::vector<int> neighbours;
        if( !(ss>>leader) ){
            continue;
        }
        int neighbour;
        ss>>neighbour;
        if ( GRAPH.find(leader)!=GRAPH.end() ){
            GRAPH[leader].push_back(neighbour);
        }
        else{
            std::vector<int> new_vector;
            new_vector.push_back(neighbour);
            GRAPH.insert({leader, new_vector});
        }
    }
    // print_GRAPH(GRAPH);

    
    std::map<int,std::vector<int>> leader_to_vertices;
    leader_to_vertices = Kosaraju(GRAPH, 875714);
    std::cout<<"ok"<<std::endl;
    // print_clusters(leader_to_vertices);
    // print_len_clusters(leader_to_vertices);
    // for(auto length : length_clusters){
    //     std::cout<<length<<std::endl;
    // }
    std::vector<int>length_10_clusters = get_top_clusters(leader_to_vertices, 10);
    for(auto length : length_10_clusters){
        std::cout<<length<<std::endl;
    }
}