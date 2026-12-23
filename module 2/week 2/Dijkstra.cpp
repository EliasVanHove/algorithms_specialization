#include "Dijkstra.hpp"
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>

int pick_smallest_length(int& n, std::vector<int>& unexplored_neighbours, std::vector<int> distances_unexplored_neighbours){
    // std::cout<<"start looking for smallest length"<<std::endl;
    int min_index = 0;
    int min_vertex = unexplored_neighbours[0];
    int min_distance = distances_unexplored_neighbours[0];

    for(int i = 1; i<unexplored_neighbours.size(); i++){
        if(distances_unexplored_neighbours[i]<min_distance){
            min_distance = distances_unexplored_neighbours[i];
            min_vertex = unexplored_neighbours[i];
            min_index = i;
        }
    }

    n = min_vertex;
    // std::cout<<"found smallest length"<<std::endl;
    return min_index;
}

void Dijksta(std::map<int,int>& vertex_to_distance, const std::map<int, std::vector<std::pair<int, int>>>& GRAPH, int start_node){
    std::vector<int> vertices;
    std::vector<int> explored;
    std::vector<int> explored_lengths;
    std::vector<int> unexplored_neighbours;
    std::vector<int> unexplored_neighbours_lengths;

    //INIT
    for(auto vertex_pair_neighbours : GRAPH){
        vertices.push_back(vertex_pair_neighbours.first);
    }
    explored.push_back(start_node);
    explored_lengths.push_back(0);

    for(std::pair<int, int> neighbour_of_start_pair_distance : GRAPH.at(start_node)){
        unexplored_neighbours.push_back(neighbour_of_start_pair_distance.first);
        unexplored_neighbours_lengths.push_back(neighbour_of_start_pair_distance.second);
    }

    //DIJKSTRA LOOP
    std::cout<<"start loop"<<std::endl;
    while(unexplored_neighbours.size()>0){
        int n;
        int min_index;
        min_index = pick_smallest_length(n, unexplored_neighbours, unexplored_neighbours_lengths);

        //remove n from unexplored neighbours and add to explored
        std::cout<<"start removing"<<std::endl;
        std::cout<<"min index is"<<min_index<<std::endl;
        std::cout<<"size is"<<unexplored_neighbours_lengths.size()<<std::endl;
        int min_distance_s_to_n = unexplored_neighbours_lengths[min_index];
        std::cout<<"min distance is"<<min_distance_s_to_n<<std::endl;
        unexplored_neighbours.erase( unexplored_neighbours.begin() + min_index  );
        unexplored_neighbours_lengths.erase( unexplored_neighbours_lengths.begin() + min_index );
        explored.push_back(n);
        explored_lengths.push_back(min_distance_s_to_n);
        std::cout<<"finished removing"<<std::endl;
        //update from neighbours of n
        std::cout<<"start update neighbours of n"<<std::endl;
        std::vector<int> unexplored_neighbours_of_n;
        std::vector<int> distances_n_to_neighbour_of_n;
        for(std::pair<int, int> neighbour_of_n_pair_distance : GRAPH.at(n)){
            int neighbour_of_n = neighbour_of_n_pair_distance.first;
            int distance = neighbour_of_n_pair_distance.second;

            bool neighbour_is_explored;
            if( find(explored.begin(), explored.end(), neighbour_of_n) == explored.end() ){
                //not found
                neighbour_is_explored = false;
                unexplored_neighbours_of_n.push_back(neighbour_of_n);
                distances_n_to_neighbour_of_n.push_back(distance);
            }
            else{ 
              neighbour_is_explored = true;  
            }
        }

        for(int i = 0; i<unexplored_neighbours_of_n.size(); i++){
            int node = unexplored_neighbours_of_n[i];
            int new_distance = min_distance_s_to_n + distances_n_to_neighbour_of_n[i];

            //if node not yet in unexplored_neighbours
            if(find(unexplored_neighbours.begin(), unexplored_neighbours.end(), node) == unexplored_neighbours.end()){
                unexplored_neighbours.push_back(node);
                unexplored_neighbours_lengths.push_back(new_distance);
            }
            else{
                auto it = find(unexplored_neighbours.begin(), unexplored_neighbours.end(), node);
                int old_distance = unexplored_neighbours_lengths[ it - unexplored_neighbours.begin() ];
                if(new_distance < old_distance){
                    unexplored_neighbours_lengths[ it - unexplored_neighbours.begin() ] = new_distance;
                }
            }
        }
        std::cout<<"end update neighbours of n"<<std::endl;
    }
    // remaining vertices
        for(int v : vertices){
            //if v not found
            if(find(explored.begin(), explored.end(), v) == explored.end()){
                explored.push_back(v);
                explored_lengths.push_back(1000000);
            }
        }

    //udpate map
    for(int i=0; i<explored.size(); i++){
        int vertex = explored[i];
        int distance = explored_lengths[i];

        vertex_to_distance.insert({ vertex, distance});
    }

}