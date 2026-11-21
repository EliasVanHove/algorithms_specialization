import numpy as np

def merge_sort(l_sorted_1, l_sorted_2):
    swaps = 0
    p1 = 0
    p2 = 0
    l_sorted = []
    while(len(l_sorted) < len(l_sorted_1) + len(l_sorted_2)):
        if p1 == len(l_sorted_1) and p2 < len(l_sorted_2):
            l_sorted.append(l_sorted_2[p2])
            p2 += 1

        elif p1 < len(l_sorted_1) and p2 == len(l_sorted_2):
            l_sorted.append(l_sorted_1[p1])
            p1 += 1

        elif l_sorted_1[p1] <= l_sorted_2[p2]:
            l_sorted.append(l_sorted_1[p1])
            p1 += 1

        elif l_sorted_1[p1] > l_sorted_2[p2]:
            l_sorted.append(l_sorted_2[p2])
            p2 += 1 
            swaps += len(l_sorted_1) - p1

        else:
            ValueError("Something went wrong...")
    return l_sorted, swaps

def count_inversions(l):
    if(len(l)==1):
        return l, 0

    else:
        l_sorted_1, inversions_1 = count_inversions(l[:len(l)//2])
        l_sorted_2, inversions_2 = count_inversions(l[len(l)//2:])
        l_sorted, swaps = merge_sort(l_sorted_1, l_sorted_2)
        return l_sorted, swaps + inversions_1 + inversions_2




if __name__ == "__main__":
    integers = []
    with open("IntegerArray.txt") as infile:
        for line in infile:
            integers.append(int(line))
    # test merge sort
    l_sorted_1 = [1]
    l_sorted_2 = [2]
    l_sorted, swaps = merge_sort(l_sorted_1, l_sorted_2)
    # test count inversions
    l_sorted, inversions = count_inversions([10,9,8,7])
    # definitive result
    l_sorted, inversions = count_inversions(integers)
    print(inversions)