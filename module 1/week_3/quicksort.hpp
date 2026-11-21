#ifndef QUICKSORT
#define QUICKSORT
#include <vector>

std::vector<std::pair<int, int>> sort_pairs(std::vector<std::pair<int, int>> l);
std::vector<long> choose_pivot_and_swap(std::vector<long> l, bool first, bool last, bool median);
std::pair<std::vector<long>, std::vector<long>> get_lower_upper_list(std::vector<long> l, int i, int j);
std::pair<std::vector<long>, std::pair<int, int>> partition_list(std::vector<long> l);
std::pair< std::vector<long>, int > QuickSort(std::vector<long> l);



#endif