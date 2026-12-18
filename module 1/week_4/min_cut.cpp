#include "min_cut.hpp"
#include <utility>
#include <map>
#include <vector>
#include <random>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iostream>
double rand01(){
    static std::mt19937_64 rng(42);
    static std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(rng);
}

std::pair<int, int> pick_random_edge(const std::map< std::pair<int, int>, int >& edge_dict){
    std::vector<double> running_weights;
    std::vector< std::pair< int, int> > edges;
    int sum = 0;
    for(const auto& [key, value] : edge_dict){
        edges.push_back(key);
        running_weights.push_back(value);
        sum+=value;
    }

    for(int i=0; i<running_weights.size(); i++){
        running_weights[i]/=sum;
    }

    double randn = rand01();
    double running = running_weights[0];
    int index = 0;

    while(running<randn){
        index += 1;
        running += running_weights[index];
    }
    return edges[index];
}

void merge_vertices(std::vector<std::vector<int>>& vertices, const int remaining_node, const int eliminated_node){
    int index_remaining_node = -1;
    int index_eliminated_node = -1;
    bool run = true;
    int index = 0;
    std::vector<int> cluster;
    while( index<vertices.size() and run ){
        cluster = vertices[index];
        if(cluster[0]==remaining_node){
            index_remaining_node = index;
        }
        else if(cluster[0] == eliminated_node){
            index_eliminated_node = index;
        }
        if( index_eliminated_node>=0 and index_remaining_node>=0){
            run = false;
        }
        index+=1;
    }
    cluster = vertices[index_eliminated_node];
    vertices.erase(vertices.begin() + index_eliminated_node);
    vertices[index_remaining_node].insert(vertices[index_remaining_node].end(), cluster.begin(), cluster.end());
};

void remove_node(std::map<int, std::vector<int>>& structure, const int node ){
    structure.erase(node);
}

void remove_node_from_list(std::map<int, std::vector<int> >& structure, const int neighbour, const int eliminate_node){
    int index = -1;
    int i = 0;
    int search_node = -1;
    while(index<0){
        search_node = structure[neighbour][i];
        if(search_node==eliminate_node){
            index = i;
        }
        else{
            i+=1;
        }
    }
    structure[neighbour].erase(structure[neighbour].begin() + index);   
};

void connect_nodes(std::map<int, std::vector<int> >& structure, const int remain_node, const int neighbour){
    int search_index = -1;
    int search_node;
    for(int i=0; i<structure[neighbour].size(); i++){
        search_node = structure[neighbour][i];
        if(search_node == remain_node){
            search_index = i;
        }
    }
    if(search_index == -1){
        structure[neighbour].push_back(remain_node);
        structure[remain_node].push_back(neighbour);
    }
};


void redirect_edges(std::map<std::pair<int, int>, int>& edge_dict, const int remain_node, const int neighbour, const int eliminate_node){
    std::pair<int, int> key_remain_node_neighbour = std::make_pair( std::min(remain_node, neighbour), std::max(remain_node, neighbour));
    std::pair<int, int> key_eliminated_node_neighbour = std::make_pair(  std::min(eliminate_node, neighbour), std::max(eliminate_node, neighbour)  );
    std::vector<std::pair<int, int>> edges;
        for(auto pair : edge_dict){
            edges.push_back(pair.first);
        }
    
    int edges_eliminated_neighbour = edge_dict[key_eliminated_node_neighbour];
    edge_dict.erase(key_eliminated_node_neighbour);

    bool edge_neighbour_remaining_node_in_edges = std::find(edges.begin(), edges.end(), key_remain_node_neighbour) != edges.end();
    if( !edge_neighbour_remaining_node_in_edges){
        edge_dict.insert({key_remain_node_neighbour, 0});}

    edge_dict[key_remain_node_neighbour] += edges_eliminated_neighbour;
}

void print_structure(const std::map<int, std::vector<int>>& structure_original){
    for(auto& pair: structure_original){
        std::stringstream ss;
        ss<<pair.first;
        ss<<": [";
        for(int node:pair.second){
            ss<<node;
            ss<<" ";    
        }
        ss<< "]";
        std::cout<<ss.str()<<std::endl;
    }
};

void print_edge_dict(const std::map< std::pair<int, int>, int >& edge_dict_original){
    std::stringstream ss("[ ");
    for(auto pair: edge_dict_original){
        ss<<'('<<pair.first.first<<','<<pair.first.second<<')'<<':'<<pair.second<<std::endl;
    }
    ss<<"] ";
    std::cout<<ss.str()<<std::endl;
}

int min_cut(const std::map<int, std::vector<int>>& structure_original, const std::map< std::pair<int, int>, int >& edge_dict_original){
    std::map<int, std::vector<int>> structure;
    std::map< std::pair<int, int>, int > edge_dict;

    structure = structure_original;
    edge_dict = edge_dict_original;

    std::vector<std::vector<int>> vertices;
    for(auto pair:structure){
        std::vector<int> cluster_nodes;
        cluster_nodes.push_back(pair.first);
        vertices.push_back(cluster_nodes);
    }

    while(vertices.size()>2){
        std::pair<int, int> chosen_edge = pick_random_edge(edge_dict);
        int n1 = chosen_edge.first;
        int n2 = chosen_edge.second;
        
        int remaining_node = std::min(n1, n2);
        int eliminated_node = std::max(n1, n2);
        std::vector<std::pair<int, int>> edges;
        for(auto pair : edge_dict){
            edges.push_back(pair.first);
        }

        merge_vertices(vertices, remaining_node, eliminated_node);
        std::vector<int> neighbours = structure[eliminated_node];
        structure.erase(eliminated_node);
        for(auto neighbour: neighbours){
            if(neighbour == remaining_node){
                remove_node_from_list(structure, neighbour, eliminated_node);
                edge_dict.erase( std::make_pair(neighbour, eliminated_node) );
            }
            else{
                remove_node_from_list(structure, neighbour, eliminated_node);
                std::pair<int, int> key_neighbour_eliminated_node = std::make_pair( std::min(neighbour, eliminated_node), std::max(neighbour, eliminated_node) );
                connect_nodes(structure, remaining_node, neighbour);
                redirect_edges(edge_dict, remaining_node, neighbour, eliminated_node);
                
            }
        }

    }
    int cut;
    for(auto pair : edge_dict){
        cut = pair.second;
    } 
    return cut;
};
