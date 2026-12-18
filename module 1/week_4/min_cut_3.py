import numpy as np
import random
import copy
def pick_random_edge(edge_dict):
    edge = random.choices(list(edge_dict.keys()), weights=list(edge_dict.values()), k=1)[0]
    return edge

def min_cut(original_edge_dict, original_neighbours):
    vertices = [  [e] for e in list(original_neighbours.keys())]
    edge_dict = copy.deepcopy(original_edge_dict)
    neighbours_dict = copy.deepcopy(original_neighbours)

    while len(vertices)>2:
        n1,n2 = pick_random_edge(edge_dict)
        n_eliminated = max(n1, n2)
        n_remaining = min(n1, n2)
        index_min = [i for i in range(len(vertices)) if n_eliminated in vertices[i]][0]
        index_max = [i for i in range(len(vertices)) if n_remaining in vertices[i]][0]
        eliminated_cluster = vertices[index_min]
        vertices[index_max] += eliminated_cluster
        vertices.pop(index_min)

        neighbours = neighbours_dict[n_eliminated]
        del neighbours_dict[n_eliminated]

        for neighbour in neighbours:
            if neighbour == n_remaining:
                del edge_dict[(n_remaining, n_eliminated)]
                neighbours_dict[neighbour].remove(n_eliminated)
            else:
                neighbours_dict[neighbour].remove(n_eliminated)
                n_to_eliminated = edge_dict[(min(neighbour, n_eliminated), max(neighbour, n_eliminated))]
                del edge_dict[(min(neighbour, n_eliminated), max(neighbour, n_eliminated))]
                if n_remaining not in neighbours_dict[neighbour]:
                    neighbours_dict[neighbour].append(n_remaining)
                    neighbours_dict[n_remaining].append(neighbour)
                edge_dict[(min(neighbour, n_remaining), max(neighbour, n_remaining))] = edge_dict.get((min(neighbour, n_remaining), max(neighbour, n_remaining)), 0) + n_to_eliminated
    return list(edge_dict.values())[0]

test_structure = {0: [1,2,5], 1:[0,4,5], 2:[0,3], 3:[2, 4], 4:[1,3], 5:[0,1] }
test_edge_dict = { (0,1):1, (0,5):1, (1,5):1 , (1,4):1 ,(0,2):1, (2,3):1, (3,4):1   }


original_structure = {}
original_edge_dict = {}

with open("kargerMinCut.txt") as infile:
    t=1
    for line in infile:
        neighbours = [int(i) for i in line.split('\t')[1:-1]]
        original_structure[t] = neighbours
        for neighbour in neighbours:
            key=(min(neighbour,t), max(neighbour,t))
            if key not in original_edge_dict:
                original_edge_dict[key] = 1
        t+=1

current = np.sum(list(original_edge_dict.values()))
for i in range(100000):
    result = min_cut(original_edge_dict, original_structure)
    if result<current:
        current = result
        print(current)

