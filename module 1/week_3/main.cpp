#include "quicksort.hpp"
#include <iostream>
#include <vector>
#include <fstream>
int main(){
    std::vector<std::pair<int,int>> l = {  {10,3 }, {6,1}, {8,2},{2,0 }  };
    l = sort_pairs(l);
    for(auto it:l){
        std::cout<<"("<<it.first<<","<<it.second<<")"<<std::endl;
    }
    std::vector<long> test = {1,2,3,8,10,11,12};
    std::pair<std::vector<long>, std::vector<long>> lower_and_upper = get_lower_upper_list(test,3,6 );
    for(auto it:lower_and_upper.first){
        std::cout<< it <<std::endl;   
    }
    for(auto it:lower_and_upper.second){
        std::cout<< it <<std::endl;   
    }

    test = {5,9,10,2,4,55,21,0,13};
    std::pair< std::vector<long>, int > results;
    results = QuickSort(test);
    for(auto it: results.first){
        std::cout<<it<<std::endl;
    }
    std::cout<<results.second<<std::endl;
    std::cout<<"Let's go"<<std::endl;

    std::vector<long> integers;
    std::string line;
    std::ifstream file("Quicksort.txt");
    int number;
    while(std::getline(file,line)){
        number = std::stoi(line);
        integers.push_back(number);
    }
    results = QuickSort(integers);
    std::cout<<results.second<<std::endl;

}