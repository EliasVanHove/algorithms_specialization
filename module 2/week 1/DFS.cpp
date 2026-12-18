#include <vector>
#include <algorithm>
#include <map>
#include <sstream>
#include <iostream>
#include <fstream>

int find_element(std::vector<int> list, int target){
    for(auto v:list){
        if(v==target){
            return 1;
        }
    }
    return 0;
}

void print_vector(std::vector<int> vec){
    std::stringstream ss("");
    ss<<"[";
    for(auto v: vec){
        ss<<v<<",";
    }
    ss.seekp(-1, std::ios_base::end);
    ss<<"]"<<std::endl;
    std::cout<<ss.str();
}

std::vector<int> DFS(std::map<int, std::vector<int>> graph){
    //get vertices
    std::vector<int> vertices;
    for(auto pair : graph){
        vertices.push_back(pair.first);
    }

    int v0 = vertices[0];
    std::vector<int> neighbours = graph[v0];
    std::vector<int> queue = neighbours;
    std::vector<int> explored;
    explored.push_back(v0);

    while(queue.size()>0){
        int v0 = queue[queue.size()-1];
        queue.erase(queue.begin() + queue.size()-1);
        neighbours = graph[v0];

        for(auto v:neighbours){
            bool v_in_explored = find_element(explored, v) == 1;
            bool v_in_queue = find_element(queue, v) == 1;
            if(  (!v_in_explored) && (!v_in_queue)){
                queue.push_back(v);
            }
        }
        explored.push_back(v0);
    }

    return explored;
}

int main(){
    std::vector<int> test_vector = {1,2,3,4,5};
    print_vector(test_vector);
    std::map<int, std::vector<int>> graph;
    std::vector<int> neighbours_of_0 = {1, 2, 3, 4, 5};
    std::vector<int> neighbours_of_1 = {};
    std::vector<int> neighbours_of_2 = {};
    std::vector<int> neighbours_of_3 = {};
    std::vector<int> neighbours_of_4 = {};
    std::vector<int> neighbours_of_5 = {6};
    std::vector<int> neighbours_of_6 = {};
    graph.insert({0, neighbours_of_0});
    graph.insert({1, neighbours_of_1});
    graph.insert({2, neighbours_of_2});
    graph.insert({3, neighbours_of_3});
    graph.insert({4, neighbours_of_4});
    graph.insert({5, neighbours_of_5});
    graph.insert({6, neighbours_of_6});

    std::vector<int> explored = DFS(graph);
    print_vector(explored);
    
    return 0;

}