import numpy as np
import copy
import random

def merge_nodes(vertices, n1, n2):
    indices = []
    start_nodes = []
    for i,list in enumerate(vertices):
        if list[0] == n1 or list[0] == n2:
            indices.append(i)
            start_nodes.append(list[0])
    #sort indices
    map={node:index for node,index in zip(start_nodes, indices)}
    start_nodes.sort()
    follower = vertices[map[start_nodes[-1]]]
    del vertices[map[start_nodes[-1]]]
    vertices[map[start_nodes[0]]] += follower
    return vertices

def remove_edges(edge_dict, n1, n2):
    leader = min(n1,n2)
    follower = max(n1,n2)
    if (leader, follower) in list(edge_dict.keys()):
        #print(f'remove {leader, follower}')
        del edge_dict[(leader, follower)]
    return edge_dict

def add_and_remove_edge(edge_dict, leader, neighbour, elimination_node):
    key = (min(leader, neighbour), max(leader, neighbour))
    n_previous = edge_dict.setdefault(key, 0)
    edge_dict[key] = n_previous + edge_dict[(min(neighbour, elimination_node), max(neighbour, elimination_node))]
    del edge_dict[(min(neighbour, elimination_node), max(neighbour, elimination_node))]
    #print(f'remove {min(neighbour, elimination_node), max(neighbour, elimination_node)}')
    return edge_dict

def redirect(structure, edge_dict, remain_node, neighbour, elimination_node):
    structure[neighbour].remove(elimination_node)
    neighbours_of_neighbour = structure[neighbour]
    if remain_node not in neighbours_of_neighbour:
        structure[neighbour].append(remain_node)
        structure[remain_node].append(neighbour)

    return structure, edge_dict

def MinCut(original_structure, original_edge_dict):
    structure = copy.deepcopy(original_structure)
    edge_dict = dict(original_edge_dict)
    vertices = [ [i] for i in list(structure.keys()) ]
    while(len(vertices)>2):
        edge = random.choices(list(edge_dict), weights=list(edge_dict.values()))[0]
        n1,n2 = edge
        vertices = merge_nodes(vertices, n1, n2)
        edge_dict = remove_edges(edge_dict, n1, n2)
        # print(f'remove {max(n1, n2)}')
        structure[min(n1,n2)].remove(max(n1, n2))
        neighbours = structure[max(n1, n2)]
        del structure[max(n1, n2)]
        for neighbour in neighbours:
            if neighbour != min(n1, n2):
                edge_dict = add_and_remove_edge(edge_dict, min(n1, n2), neighbour, max(n1,n2))
                structure, edge_dict = redirect(structure, edge_dict, min(n1, n2), neighbour, max(n1, n2))
            
            
    # print(edge_dict)
    # print(structure)
    return list(edge_dict.values())[0]

test_structure = {1:[2,3], 2:[1], 3:[1,4], 4:[3]}
test_edge_dict = {(1,2): 1, (1,3):1, (3,4):1}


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

current = np.sum(list(edge_dict.values()))
for i in range(100000):
    result = MinCut(structure, edge_dict)
    if result<current:
        current = result
        print(current)

