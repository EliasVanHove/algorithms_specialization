import numpy as np

def DFS(graph):
    vertices = list(graph.keys())
    explored = []
    stack = []
    v0 = vertices[0]
    neighbours = graph[v0]
    stack += neighbours
    explored.append(v0)
    while(len(stack)>0):
        v0 = stack[-1]
        stack.pop(-1)
        neighbours = graph[v0]
        stack += [v for v in neighbours if v not in stack and v not in explored]
        explored.append(v0)

    return explored

if __name__ == '__main__':
    graph_test = {0:[1,2,3,4], 1:[], 2:[], 3:[], 4:[5,6], 5:[6], 6:[]}
    print(DFS(graph_test))