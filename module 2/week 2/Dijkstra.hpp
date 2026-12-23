#ifndef DIJKSTRA
#define DIJKSTRA
#include <vector>
#include <map>
#include <algorithm>

void Dijksta(std::map<int,int>& vertex_to_distance, const std::map<int, std::vector<std::pair<int, int>>>& GRAPH, int start_node);
int pick_smallest_length(int& n, std::vector<int>& unexplored_neighbours, std::vector<int> distances_unexplored_neighbours);



#endif