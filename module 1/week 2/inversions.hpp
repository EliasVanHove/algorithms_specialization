#ifndef INVERSIONS
#define INVERSIONS
#include <vector>
#include <string>

std::vector<int> process_files(std::string filename);

std::pair<std::vector<int>, long long> merge_sort(std::vector<int> sorted_list_1, std::vector<int> sorted_list_2);

std::pair<std::vector<int>, long long> count_inversions(std::vector<int> integers);


#endif