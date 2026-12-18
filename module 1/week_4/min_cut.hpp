#ifndef MINCUT
#define MINCUT
#include <utility>
#include <map>
#include <vector>
 
double rand01();

std::pair<int, int> pick_random_edge(const std::map< std::pair<int, int>, int >& edge_dict);

void merge_vertices(std::vector<std::vector<int>>& vertices, const int remaining_node, const int eliminated_node);

void remove_node(std::map<int, std::vector<int>>& structure, const int node );

void remove_node_from_list(std::map<int, std::vector<int> >& structure, const int neighbour, const int eliminate_node);

void redirect_edges(std::map<std::pair<int, int>, int>& edge_dict, const int remain_node, const int neighbour, const int eliminate_node);

void connect_nodes(std::map<int, std::vector<int> >& structure, const int remain_node, const int neighbour);

void print_structure(const std::map<int, std::vector<int>>& structure_original);

void print_edge_dict(const std::map< std::pair<int, int>, int >& edge_dict_original);

int min_cut(const std::map<int, std::vector<int>>& structure_original, const std::map< std::pair<int, int>, int >& edge_dict_original);

#endif