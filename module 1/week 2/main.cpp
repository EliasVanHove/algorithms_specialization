#include "inversions.hpp"
#include <iostream>

int main(){
    std::vector<int> integers;
    std::vector<int> test = {1,2,4,3,0};
    integers = process_files("IntegerArray.txt");
    std::pair<std::vector<int>, long long> result = count_inversions(integers);
    std::cout<<result.second<<std::endl;
    return 0;
}