import numpy as np

def DFS(v, rank, leader, vertices_to_rank, explored, ranking_vertices, leader_to_vertices, GRAPH, assigned_ranks = []):
    previous_nodes = leader_to_vertices.get(leader, [])
    current_nodes = previous_nodes + [v]
    leader_to_vertices[leader] = current_nodes
    explored.append(v)
    neighbours = [i for i in GRAPH[v]]
    for vn in neighbours:
        if vn not in explored:
            DFS(vn, rank, leader, vertices_to_rank, explored, ranking_vertices, leader_to_vertices, GRAPH, assigned_ranks)

    if len(assigned_ranks)==0:
        ranking_vertices.update({v: rank})
        assigned_ranks.append(rank)
    else:
        new_rank = assigned_ranks[-1]+1
        ranking_vertices.update({v: new_rank})
        assigned_ranks.append(new_rank)
    vertices_to_rank.remove(v)
        
        

def DFS_loop(GRAPH, vertices_to_rank=None):
    if vertices_to_rank == None:
        vertices_to_rank = list(GRAPH.keys())
    explored = []
    ranking_vertices = {}
    leader_to_vertices = {}
    current_rank = 0
    while(len(vertices_to_rank) != 0):
        # explored.append(vertices_to_rank[0])
        DFS(vertices_to_rank[0], current_rank, vertices_to_rank[0]
                                                                                             ,vertices_to_rank, explored, ranking_vertices, leader_to_vertices
                                                                                             ,GRAPH)
    # print(f'intermediate leaders:{leader_to_vertices}')
    return ranking_vertices, leader_to_vertices

def reverse_graph(GRAPH, test=False):
    if test:
        set_keys = set(list(GRAPH.keys()))
        # set_values = set(list(GRAPH.values()))
        nodes_set = set_keys
        # nodes_set.update(set_values)
        REVERSE_GRAPH = {i : [] for i in nodes_set}
    else:
        REVERSE_GRAPH = {i : [] for i in range(1, 875715)}
    for i in list(GRAPH.keys()):
        neighbours = GRAPH[i]
        for j in neighbours:
            REVERSE_GRAPH[j].append(i)
    return REVERSE_GRAPH

def sort_decreasing_order(keys, values):
    pairs = sorted(zip(keys, values), key = lambda kv: kv[1])
    keys_increasing = [p[0] for p in pairs]
    keys_decreasing = [e for e in keys_increasing[::-1]]
    return keys_decreasing

def Kosaraju(GRAPH):
    REVERSE_GRAPH = reverse_graph(GRAPH, test=True)
    ranking_vertices, leader_to_vertices = DFS_loop(REVERSE_GRAPH)
    nodes = list(ranking_vertices.keys())
    rankings = list(ranking_vertices.values())
    nodes_order_decreasing_ranking = sort_decreasing_order(nodes, rankings)
    ranking_vertices, leader_to_vertices = DFS_loop(GRAPH, nodes_order_decreasing_ranking)
    return leader_to_vertices

if __name__ == "__main__":
    TEST_GRAPH = {
    20: [21],
    21: [22, 22],        # duplicate edge
    22: [20, 3],         # {20,21,22}
    3:  [4, 10],
    4:  [5],
    5:  [6, 3],
    6:  [7, 4],
    7:  [3, 8],          # {3,4,5,6,7}: several overlapping cycles
    8:  [9],
    9:  [8, 15],         # {8,9}
    10: [11, 12],
    11: [13],
    12: [13],            # diamond 10 -> {11,12} -> 13: no cycle, so 4 singletons
    13: [14],
    14: [14],            # self-loop
    15: [16],
    16: [17, 15],
    17: [18],
    18: [15, 19],        # {15,16,17,18}
    19: [],              # sink
    30: [31, 5],
    31: [32],
    32: [30, 33],        # {30,31,32}, enters the middle of the big SCC via 5
    33: [33],            # self-loop singleton
    40: [],              # isolated node
    50: [51],
    51: [52],
    52: [53],
    53: [50, 11],        # {50,51,52,53}, enters the diamond halfway down
    }
    leader_to_vertices = Kosaraju(TEST_GRAPH)
    print(leader_to_vertices)
    print(list(leader_to_vertices.values()))
    # GRAPH = {i : [] for i in range(1, 875715)}
    # with open("SCC.txt") as infile:
    #     for line in infile:
    #         vertices = line.split(' ')
    #         previous_neighbours = GRAPH.get(vertices[0], [])
    #         current_neighbours = previous_neighbours + [int(vertices[1])]
    #         GRAPH[int(vertices[0])] = current_neighbours

    # leader_to_vertices = Kosaraju(GRAPH)
    # print(list(leader_to_vertices.values()))
    # clusters = list(leader_to_vertices.values())
    # len_clusters = [len(e) for e in clusters]
    # len_clusters = sorted(len_clusters)
    # len_clusters.reverse()
    # print(len_clusters[:10])

    

    