#include "Kosaraju.hpp"
#include <map>
#include <vector>
#include <bits/stdc++.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iostream>

std::map<int, std::vector<int>> Reverse_Graph(const std::map<int,std::vector<int>>& GRAPH, int max_nodes){
    std::map<int,std::vector<int>> REVERSE_GRAPH;
    for(int i=1; i<max_nodes+1; i++){
        std::vector<int> new_entry;
        REVERSE_GRAPH.insert({i, new_entry});
    }

    for(auto pair : GRAPH){
        int node = pair.first;
        std::vector<int> neighbours = pair.second;
        for(auto n : neighbours){
            REVERSE_GRAPH[n].push_back(node);
        }
    
    }
    return REVERSE_GRAPH;}

std::vector<int> sort_decreasing_order(const std::map<int,int>& vertex_ranking){
    std::map<int, int> rank_to_vertex;
    std::vector<int> ranks;
    std::vector<int> nodes;
    for(auto pair_vertex_rank : vertex_ranking){
        int rank = pair_vertex_rank.second;
        int node = pair_vertex_rank.first;
        rank_to_vertex.insert({rank, node});
        ranks.push_back(rank);
    }
    sort(ranks.begin(), ranks.end(), std::greater<>());
    for(int rank : ranks){
        int node = rank_to_vertex[rank];
        nodes.push_back(node);
    }
    return nodes;
}

void DFS_loop(const std::map<int, std::vector<int>>& GRAPH, std::vector<int>& vertices_to_rank, std::map<int, std::vector<int>>& leader_to_vertices, std::map<int, int>&  vertex_ranking, std::map<int,int>& explored){
    int current_rank = 0;
    std::vector<int> assigned_ranks;
    while(vertices_to_rank.size()>0){
        DFS(vertices_to_rank[0], vertices_to_rank[0], current_rank, GRAPH, vertices_to_rank, explored, leader_to_vertices, vertex_ranking, assigned_ranks);
    }
};

void DFS(const int& v, const int& leader,int& rank ,const std::map<int,std::vector<int>>& GRAPH, std::vector<int>& vertices_to_rank, std::map<int,int>& explored, std::map<int, std::vector<int>>& leader_to_vertices, std::map<int, int>&  vertex_ranking, std::vector<int>& assigned_ranks){
    leader_to_vertices[leader].push_back(v);
    explored[v] = 1;
    const std::vector<int>& neighbours = GRAPH.at(v);
    std::vector<int> unexplored_neighbours;
    for(int node : neighbours){
        if(explored[node] == 0){
            unexplored_neighbours.push_back(node);
        }
    }

    if(unexplored_neighbours.size()==0){
        if(assigned_ranks.size() == 0){
            vertex_ranking[v] = rank;
            assigned_ranks.push_back(rank);
            rank+=1;
        }
        else{
            int new_rank = assigned_ranks[assigned_ranks.size()-1] +1;
            vertex_ranking[v] = new_rank;
            assigned_ranks.push_back(new_rank);
            rank = new_rank+1;
        }

        auto it = std::find(vertices_to_rank.begin(), vertices_to_rank.end(), v);
        if (it != vertices_to_rank.end()) vertices_to_rank.erase(it);
    }

    else{
        for(int vn : neighbours){
            if(explored[vn] == 0){
                DFS(vn, leader, rank, GRAPH, vertices_to_rank, explored, leader_to_vertices, vertex_ranking, assigned_ranks);
            }
        }
        int new_rank = assigned_ranks[assigned_ranks.size()-1] +1;
        vertex_ranking[v] = new_rank;
        assigned_ranks.push_back(new_rank);
        rank = new_rank+1;

        auto it = std::find(vertices_to_rank.begin(), vertices_to_rank.end(), v);
        if (it != vertices_to_rank.end()) vertices_to_rank.erase(it);
    }
};

std::map<int,std::vector<int>> Kosaraju(const std::map<int, std::vector<int>>& GRAPH, const int& max_nodes){
    std::map<int, std::vector<int>> REVERSE_GRAPH = Reverse_Graph(GRAPH, max_nodes);
    std::vector<int> vertices_to_rank_reverse;
    std::map<int, std::vector<int>> leader_to_vertices_reverse; 
    std::map<int, int>  vertex_ranking_reverse;
    std::map<int,int> explored_reverse;
    for(int i=1; i<max_nodes+1; i++){
        explored_reverse.insert({i, 0});
        vertices_to_rank_reverse.push_back(i);
    }
    DFS_loop(REVERSE_GRAPH, vertices_to_rank_reverse, leader_to_vertices_reverse, vertex_ranking_reverse, explored_reverse);

    std::vector<int> vertices_to_rank = sort_decreasing_order(vertex_ranking_reverse);
    std::map<int, std::vector<int>> leader_to_vertices; 
    std::map<int, int>  vertex_ranking;
    std::map<int,int> explored;
    for(int i=1; i<max_nodes+1; i++){
        explored.insert({i, 0});
    }
    DFS_loop(GRAPH, vertices_to_rank, leader_to_vertices, vertex_ranking, explored);

    return leader_to_vertices;
}

void print_clusters(std::map<int, std::vector<int>>& leader_to_vertices){
    std::stringstream ss;
    for(auto pair_leader_nodes : leader_to_vertices){
        int leader = pair_leader_nodes.first;
        ss<<"for leader " << leader <<" members are:"<<std::endl;
        ss<<'[';
        std::vector<int> members = pair_leader_nodes.second;
        for(int node : members){
            ss<<node;
        }
        ss<<']'<<std::endl;
    }
    std::cout<<ss.str()<<std::endl;
};

void print_GRAPH(std::map<int, std::vector<int>>& GRAPH){
    std::stringstream ss;
    ss<<'{';
    for(auto node_pair_neighbours : GRAPH){
        int node = node_pair_neighbours.first;
        std::vector<int> neighbours = node_pair_neighbours.second;
        ss<<node<<": [";
        for( int i = 0; i<neighbours.size(); i++){
            if(i>0){ss<<',';};
            ss<<neighbours[i];
        }
        ss<<']'<<std::endl;
    }
    ss<<'}'<<std::endl;
    std::cout<<ss.str()<<std::endl;
}

void print_len_clusters(std::map<int, std::vector<int>>& leader_to_vertices){
    std::stringstream ss;
    for(auto pair_leader_nodes : leader_to_vertices){
        int leader = pair_leader_nodes.first;
        ss<<"for leader " << leader <<" length of cluster is:"<<std::endl;
        ss<<'[';
        std::vector<int> members = pair_leader_nodes.second;
        int length = members.size();
        ss<<length;
        ss<<']'<<std::endl;
    }
    std::cout<<ss.str()<<std::endl;

}

std::vector<int> get_top_clusters(const std::map<int, std::vector<int>>& leader_to_vertices, std::size_t k ){
    std::vector<int> sizes;
    sizes.reserve(leader_to_vertices.size());
    for (const auto& [leader, vertices] : leader_to_vertices)
        sizes.push_back(static_cast<int>(vertices.size()));

    std::size_t m = std::min(k, sizes.size());
    std::partial_sort(sizes.begin(), sizes.begin() + m, sizes.end(), std::greater<>());
    sizes.resize(m);
    sizes.resize(k, 0);   // pad with zeros
    return sizes;
}