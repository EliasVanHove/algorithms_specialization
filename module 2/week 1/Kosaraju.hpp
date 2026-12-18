#ifndef KOSARAJU
#define KOSARAJU
#include <map>
#include <vector>

std::map<int, std::vector<int>> Reverse_Graph(const std::map<int,std::vector<int>>& GRAPH, int max_nodes);
std::vector<int> sort_decreasing_order(const std::map<int,int>& vertex_ranking);
std::vector<int> get_top_clusters(const std::map<int, std::vector<int>>& leader_to_vertices, std::size_t k);

std::map<int,std::vector<int>> Kosaraju(const std::map<int, std::vector<int>>& GRAPH, const int& max_nodes);
void DFS_loop(const std::map<int, std::vector<int>>& GRAPH, std::vector<int>& vertices_to_rank, std::map<int,int>& explored, std::map<int, std::vector<int>>& leader_to_vertices, std::map<int, int>&  vertex_ranking);
void DFS(const int& v, const int& leader,int& rank ,const std::map<int,std::vector<int>>& GRAPH, std::vector<int>& vertices_to_rank, std::map<int,int>& explored, std::map<int, std::vector<int>>& leader_to_vertices, std::map<int, int>&  vertex_ranking, std::vector<int>& assigned_ranks);

void print_clusters(std::map<int, std::vector<int>>& leader_to_vertices);
void print_len_clusters(std::map<int, std::vector<int>>& leader_to_vertices);
void print_GRAPH(std::map<int, std::vector<int>>& GRAPH);


#endif