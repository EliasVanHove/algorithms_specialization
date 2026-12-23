#include "Dijkstra.hpp"
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

int main(){
    std::map<int, std::vector<std::pair<int, int>>> GRAPH;
    for (int i = 1; i <= 200; i++) GRAPH[i];  
    std::ifstream infile("dijkstraData.txt");
    std::string line;
    while(std::getline( infile, line )){
        std::stringstream ss(line);
        int leader;
        std::vector<int> neighbours;
        std::vector<int> lengths;
        int neighbour;
        int length;
        std::string n_komma_l;
        if(!(ss>>leader)){
            continue;
        }
        // std::cout<<"leader is"<<leader<<std::endl;
        std::vector<int> neighbours_and_lengths;
        while(ss>>n_komma_l){
            // std::cout<<n_komma_l<<std::endl;
            std::stringstream ss_in(n_komma_l);
            std::string token;
            while(std::getline(ss_in, token, ',')){
                int number = stoi(token);
                neighbours_and_lengths.push_back(number);
                // std::cout<<number<<"   ";
            }
            
        }
        // std::cout<<std::endl;

        for(int i=0; i<neighbours_and_lengths.size()/2; i++){
            neighbour = neighbours_and_lengths[2*i];
            length = neighbours_and_lengths[2*i+1];
            neighbours.push_back(neighbour);
            lengths.push_back(length);
        }

        for(int i=0; i<neighbours.size(); i++){
            std::pair<int,int> neighbour_pair_length = {neighbours[i], lengths[i]};
            GRAPH[leader].push_back( neighbour_pair_length );
        }
    }

    std::map<int,int> vertex_to_distance;
    Dijksta(vertex_to_distance, GRAPH, 1);
    std::vector<int> distances;
    std::vector<int> desired_vertices = {7, 37, 59, 82, 99, 115, 133, 165, 188, 197};
    for(auto vertex : desired_vertices){
        int dist = vertex_to_distance[vertex];
        distances.push_back(dist);
        std::cout<<"for vertex "<<vertex<<" the distance is: "<<dist<<std::endl;
    }

}