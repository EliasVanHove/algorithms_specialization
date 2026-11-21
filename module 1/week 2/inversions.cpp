#include "inversions.hpp"
#include <iostream>
#include <fstream>
#include <cstring>
std::vector<int> process_files(std::string filename){
    std::ifstream file(filename);
    std::string line;
    std::vector<int> integers;
    int number;
    while(std::getline(file, line)){
        number = std::stoi(line);
        integers.push_back(number);
    }
    return integers;
}

std::pair<std::vector<int>, long long> merge_sort(std::vector<int> sorted_list_1, std::vector<int> sorted_list_2){
    int p1=0;
    int p2=0;
    std::vector<int> sorted_list;
    long long swaps = 0;
    while(sorted_list.size() < sorted_list_1.size() + sorted_list_2.size()){
        if(p1 == sorted_list_1.size() and p2 < sorted_list_2.size()){
            sorted_list.push_back(sorted_list_2[p2]);
            p2 += 1;
        }

        else if(p1 < sorted_list_1.size() and p2 == sorted_list_2.size()){
            sorted_list.push_back(sorted_list_1[p1]);
            p1 += 1;
        }
    
        else if(sorted_list_1[p1] <= sorted_list_2[p2]){
            sorted_list.push_back(sorted_list_1[p1]);
            p1 += 1;
        }

        else if(sorted_list_1[p1] > sorted_list_2[p2]){
            sorted_list.push_back(sorted_list_2[p2]);
            p2 += 1;
            swaps += sorted_list_1.size() - p1;
        }

    }
    return std::pair<std::vector<int>, long long>(sorted_list, swaps);

}

std::pair<std::vector<int>, long long> count_inversions(std::vector<int> integers){

    if(integers.size() == 1){
        return std::pair<std::vector<int>, long long>(integers, 0);
    }

    else{
        std::vector<int> sorted_list_1;
        std::vector<int> sorted_list_2;

        long long inversions_1;
        long long inversions_2;
        long long swaps;

        std::pair<std::vector<int>, long long> result_1;
        std::pair<std::vector<int>, long long> result_2;
        std::pair<std::vector<int>, long long> combined_result;

        std::vector<int> list_1;
        std::vector<int> list_2; 

        for(int i=0; i<integers.size(); i++){
            if(i<integers.size()/2){
                list_1.push_back(integers[i]);
            }
            else{
                list_2.push_back(integers[i]);
            }
        }

        result_1 = count_inversions(list_1);
        result_2 = count_inversions(list_2);

        sorted_list_1 = result_1.first;
        inversions_1 = result_1.second;

        sorted_list_2 = result_2.first;
        inversions_2 = result_2.second;

        combined_result = merge_sort(sorted_list_1, sorted_list_2);
        return std::pair<std::vector<int>, long long>(combined_result.first, combined_result.second + inversions_1 + inversions_2);

    }

    

}

