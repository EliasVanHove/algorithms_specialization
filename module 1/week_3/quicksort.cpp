#include "quicksort.hpp"
#include <map>
#include <vector>
#include<algorithm>
#include <cmath>
#include <utility>

std::vector<std::pair<int, int>> sort_pairs(std::vector<std::pair<int, int>> l){
    std::map<int, int> value_to_index;
    std::vector<int> elements;
    std::vector<std::pair<int, int>> sorted_pairs;
    for(auto it: l){
        value_to_index.insert({ it.first, it.second });
        elements.push_back(it.first);
    }
    std::sort(elements.begin(), elements.end());
    for(auto it: elements){
        sorted_pairs.push_back({it, value_to_index[it]});
    }
    return sorted_pairs;
}

std::vector<long> choose_pivot_and_swap(std::vector<long> l, bool first, bool last, bool median){
    if( first + last + median == 0){
        throw "Please select a pivot option!";
    }
    else if (first + last + median > 1){
        throw "Please select a single pivot option!";
    }
    else if(first){
        return l;
    }
    else if(last){
        std::swap(l[0], l[l.size()-1]);
        return l;
    }
    else if(median){
        int middle_element_index = (l.size() - 1) / 2;
        int middle_elemnt = l[middle_element_index];

        int first_element_index = 0;
        int first_element = l[first_element_index];

        int last_element_index = l.size()-1;
        int last_element = l[last_element_index];

        std::vector<std::pair<int, int>> pairs = { {first_element, first_element_index}, {middle_elemnt, middle_element_index}, {last_element, last_element_index} };
        pairs = sort_pairs(pairs);
        std::swap(l[0], l[pairs[1].second]);
        return l;
    }
};

std::pair<std::vector<long>, std::vector<long>> get_lower_upper_list(std::vector<long> l, int i, int j){
    std::vector<long> lower;
    std::vector<long> upper;
    if(i>0){
        for(auto it=l.begin(); it!=l.begin()+i; ++it){
            lower.push_back(*it);
        }
    }
    if(j>i){
        for(auto it=l.begin()+i+1; it!=l.end(); ++it){
            upper.push_back(*it);
        }
    }
    return {lower, upper};

};

std::pair<std::vector<long>, std::pair<int, int>> partition_list(std::vector<long> l){
    int i=0;
    int j=0;
    for(int k=1; k<l.size(); ++k){
        if(i==j){
            if(l[k]>l[0]){
                j+=1;
            }
            else if(l[k]<l[0]){
                i+=1;
                j+=1;
            }
        }
        else if (j>i){
            if(l[k]>l[0]){
                j+=1;
            }
            else if(l[k]<l[0]){
                std::swap(l[k],l[i+1]);
                i+=1;
                j+=1;
            }
        }
    }
    return { l ,{i,j} };

};

std::pair< std::vector<long>, int > QuickSort(std::vector<long> l){
    if(l.size()==0){
        return {l,0};
    }
    int i;
    int j;
    std::pair<std::vector<long>, std::pair<int, int>> results;
    l=choose_pivot_and_swap(l,false,false,true);
    results=partition_list(l);
    l=results.first;
    i=results.second.first;
    j=results.second.second;
    std::swap(l[0], l[i]);
    std::pair<std::vector<long>, std::vector<long>> lower_upper = get_lower_upper_list(l, i, j);
    std::pair< std::vector<long>, int > Quicksort_lower = QuickSort(lower_upper.first);
    std::pair< std::vector<long>, int > Quicksort_upper = QuickSort(lower_upper.second);
    std::vector<long> sorted_lower = Quicksort_lower.first;
    int comparisons_lower = Quicksort_lower.second;
    std::vector<long> sorted_upper = Quicksort_upper.first;
    int comparisons_upper = Quicksort_upper.second;
    sorted_lower.insert(sorted_lower.end(), l[i]);
    sorted_lower.insert(sorted_lower.end(), sorted_upper.begin(), sorted_upper.end());
    std::vector<long> sorted = sorted_lower;
    return { sorted, comparisons_lower + comparisons_upper + l.size()-1 };
};
