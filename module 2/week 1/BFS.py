import numpy as np

def BFS(graph):
    explored = []
    queue = []
    vertices = list(graph.keys())
    v0 = vertices[0]
    new_neighbours = [v for v in graph[v0] if v not in explored]
    queue += new_neighbours
    explored.append(v0)
    while len(queue)>0:
        v0 = queue[0]
        queue.pop(0)
        new_neighbours = [v for v in graph[v0] if v not in explored and v not in queue]
        queue += new_neighbours
        explored.append(v0)

    return explored


if __name__ == '__main__':
    graph_test = {0:[1,2,3,4], 1:[], 2:[], 3:[], 4:[5,6], 5:[6], 6:[]}
    print(BFS(graph_test))