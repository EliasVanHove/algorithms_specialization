import numpy as np
import matplotlib.pyplot as plt
import random
import copy

def remove_all_edges(edge_dict, n1, n2):
    n_min = min(n1, n2)
    n_max = max(n1, n2)
    del edge_dict[(n_min, n_max)]

def replace_all_edges(edge_dict, old_value, neighbour, new_value):
    n_min = min(old_value, neighbour)
    n_max = max(old_value, neighbour)
    n = edge_dict[n_min, n_max]
    del edge_dict[n_min, n_max]

    n_min_new = min(new_value, neighbour)
    n_max_new = max(new_value, neighbour)
    n_original = edge_dict.setdefault( (n_min_new, n_max_new), 0 )

    edge_dict[(n_min_new, n_max_new)] = n_original + n

def remove_edge(edge_dict, n1, n2):
    n_min = min(n1, n2)
    n_max = max(n1, n2)
    edge_dict[(n_min, n_max)]-=1
    if edge_dict[n_min, n_max]==1:
        del edge_dict[(n_min, n_max)]

def add_edge(edge_dict, n1, n2):
    n_min = min(n1, n2)
    n_max = max(n1, n2)
    n = edge_dict.setdefault( (n_min, n_max), 0)
    edge_dict[(n_min, n_max)] = n + 1

def remove_all_duplicates(list, value):
    new_list = []
    for element in list:
        if element != value:
            new_list.append(element)
    return new_list

def replace_all_duplicates(list, old_value, new_value):
    new_list = []
    for element in list:
        if element!=old_value:
            new_list.append(element)
        elif element == old_value:
            new_list.append(new_value)
    return new_list

def merge_nodes(vertices, edge_dict, structure, n1, n2):
    n_min = min(n1, n2)
    n_max = max(n1, n2)
    vertices.remove(n_max)
    neighbours = structure[n_max]
    del structure[n_max]
    for neighbour in set(neighbours):
        if neighbour == n_min:
            remove_all_edges(edge_dict, n_min, n_max)
            structure[n_min] = remove_all_duplicates(structure[n_min], n_max)

        else:
            replace_all_edges(edge_dict, n_max, neighbour, n_min)
            structure[neighbour] = replace_all_duplicates(structure[neighbour], n_max, n_min)
            
            structure[n_min] += [neighbour]*neighbours.count(neighbour)

    return vertices, edge_dict, structure

def min_cut(original_structure, original_edge_dict):
    structure = copy.deepcopy(original_structure)
    edge_dict = copy.deepcopy(original_edge_dict)
    vertices = list(structure.keys())
    while len(vertices)!=2:
        edge = random.choices(list(edge_dict.keys()), weights=list(edge_dict.values()), k=1)[0]
        n1, n2 = edge
        vertices, edge_dict, structure = merge_nodes(vertices, edge_dict, structure, n1, n2)

    return list(edge_dict.values())[0]
                

test_structure = {0: [1,2], 1:[0], 2:[0,3], 3:[2, 4], 4:[3] }
test_edge_dict = { (0,1):1, (0,2):1, (2,3):1, (3,4):1   }


structure = {}
edge_dict = {}
with open("kargerMinCut.txt") as infile:
    t=1
    for line in infile:
        neighbours = [int(i) for i in line.split('\t')[1:-1]]
        structure[t] = neighbours
        for neighbour in neighbours:
            key=(min(neighbour,t), max(neighbour,t))
            if key not in edge_dict:
                edge_dict[key] = 1
        t+=1

original_structure = copy.deepcopy(structure)
original_edge_dict = copy.deepcopy(edge_dict)

current = 100
for k in range(1000000):
    cut = min_cut(original_structure, original_edge_dict)
    if cut<current:
        current = cut
        print(current)

