import numpy as np

class Max_heap:
    def __init__(self):
        self.max_heap_dict = {0: None}
        self.amount_elements = 0

    def get_parent_key(self, key):
        if key%2 == 0:
            parent_key = (key-2)/2
        elif key%2 == 1:
            parent_key = (key-1)/2
        return parent_key

    def get_maxchild_key_value(self, key):
        key_1 = 2*key+1
        key_2 = 2*key+2

        child1 = self.max_heap_dict.get(key_1, None)
        child2 = self.max_heap_dict.get(key_2, None)

        if child1 == None and child2 == None:
            return None, None
        elif child1 == None and child2 != None:
            return key_2, child2
        elif child1!=None and child2 == None:
            return key_1, child1
        else:
            if child1>child2:
                return key_1, child1
            else:
                return key_2, child2

    def insert_top(self, n):
        #ONLY if no leader yet
        if(self.max_heap_dict[0]==None):
            self.max_heap_dict[0] = n
            self.amount_elements += 1
        else:
            raise(ValueError("There already is a leader!"))

    def insert_below(self, n):
        #If no leader yet
        if(self.max_heap_dict[0]==None):
            self.max_heap_dict[0] = n
        else:
            new_key = self.amount_elements
            self.max_heap_dict.update({new_key : n})
        self.amount_elements+=1

        self.bubble_up()

    def pop_max(self):
        leader = self.max_heap_dict[0]
        self.max_heap_dict[0] = None
        last_index = self.amount_elements - 1
        self.amount_elements -= 1
        if(self.amount_elements > 0):
            last_value = self.max_heap_dict[last_index]
            del self.max_heap_dict[last_index]
            self.max_heap_dict[0] = last_value
            self.bubble_down()

        return leader

    def bubble_up(self):
        if self.amount_elements == 0:
            return

        key = self.amount_elements-1
        child = self.max_heap_dict[key]
        parent_key = self.get_parent_key(key)
        parent = self.max_heap_dict.get(parent_key, None)
        run = True
        if parent == None:
            run=False
        elif parent > child:
            run=False

        while run == True:
            #swap elements
            self.max_heap_dict[key] = parent
            self.max_heap_dict[parent_key] = child 
            #continue
            key = parent_key
            parent_key = self.get_parent_key(key)
            parent = self.max_heap_dict.get(parent_key, None)
            if parent == None:
                run=False
            elif parent > child:
                run=False


    def bubble_down(self):
        #check if leader is empty
        if(self.max_heap_dict[0] == None):
            raise(ValueError("There is no leader!"))
        #check if only leader
        elif(len(self.max_heap_dict.keys())==1):
            return    
        else:
            parent_key = 0
            parent = self.max_heap_dict[parent_key]
            childkey, child = self.get_maxchild_key_value(parent_key)
            run = True

            if child == None:
                run = False
            elif parent > child:
                run = False

            while run == True:
                #swap
                self.max_heap_dict[childkey] = parent
                self.max_heap_dict[parent_key] = child
                parent_key = childkey
                childkey, child = self.get_maxchild_key_value(parent_key)
                if child == None:
                    run = False
                elif parent > child:
                    run = False





class Min_heap:
    def __init__(self):
        self.min_heap_dict = {0: None}
        self.amount_elements = 0

    def get_parent_key(self, key):
        if key%2 == 0:
            parent_key = (key-2)/2
        elif key%2 == 1:
            parent_key = (key-1)/2
        return parent_key

    def get_minchild_key_value(self, key):
        key_1 = 2*key+1
        key_2 = 2*key+2

        child1 = self.min_heap_dict.get(key_1, None)
        child2 = self.min_heap_dict.get(key_2, None)

        if child1 == None and child2 == None:
            return None, None
        elif child1 == None and child2 != None:
            return key_2, child2
        elif child1!=None and child2 == None:
            return key_1, child1
        else:
            if child1<child2:
                return key_1, child1
            else:
                return key_2, child2

    def insert_top(self, n):
        #ONLY if no leader yet
        if(self.min_heap_dict[0]==None):
            self.min_heap_dict[0] = n
            self.amount_elements += 1
        else:
            raise(ValueError("There already is a leader!"))

    def insert_below(self, n):
        #If no leader yet
        if(self.min_heap_dict[0]==None):
            self.min_heap_dict[0] = n
        else:
            new_key = self.amount_elements
            self.min_heap_dict.update({new_key : n})
        self.amount_elements+=1

        self.bubble_up()

    def pop_min(self):
        leader = self.min_heap_dict[0]
        self.min_heap_dict[0] = None
        last_index = self.amount_elements - 1
        self.amount_elements -= 1
        if(self.amount_elements > 0):
            last_value = self.min_heap_dict[last_index]
            del self.min_heap_dict[last_index]
            self.min_heap_dict[0] = last_value
            self.bubble_down()

        return leader

    def bubble_up(self):
        if self.amount_elements == 0:
            return

        key = self.amount_elements-1
        child = self.min_heap_dict[key]
        parent_key = self.get_parent_key(key)
        parent = self.min_heap_dict.get(parent_key, None)
        run = True
        if parent == None:
            run=False
        elif parent < child:
            run=False

        while run == True:
            #swap elements
            self.min_heap_dict[key] = parent
            self.min_heap_dict[parent_key] = child 
            #continue
            key = parent_key
            parent_key = self.get_parent_key(key)
            parent = self.min_heap_dict.get(parent_key, None)
            if parent == None:
                run=False
            elif parent < child:
                run=False


    def bubble_down(self):
        #check if leader is empty
        if(self.min_heap_dict[0] == None):
            raise(ValueError("There is no leader!"))
        #check if only leader
        elif(len(self.min_heap_dict.keys())==1):
            return    
        else:
            parent_key = 0
            parent = self.min_heap_dict[parent_key]
            childkey, child = self.get_minchild_key_value(parent_key)
            run = True

            if child == None:
                run = False
            elif parent < child:
                run = False

            while run == True:
                #swap
                self.min_heap_dict[childkey] = parent
                self.min_heap_dict[parent_key] = child
                parent_key = childkey
                childkey, child = self.get_minchild_key_value(parent_key)
                if child == None:
                    run = False
                elif parent < child:
                    run = False


def medium_maintenance(list_integers):
    maxheap = Max_heap()
    minheap = Min_heap()
    mediums = []
    for number,e in enumerate(list_integers):
        maxheap.insert_below(e)
        delta = maxheap.amount_elements - minheap.amount_elements
        if(number%2 == 0):
            #delta must be 1
            if(delta>1):
                raise ValueError('Imbalance between heaps!')
            if(minheap.amount_elements>0):
                if maxheap.max_heap_dict[0]>minheap.min_heap_dict[0]:
                    leader_max=maxheap.pop_max()
                    leader_min=minheap.pop_min()
                    maxheap.insert_below(leader_min)
                    minheap.insert_below(leader_max)

    
        if(number%2 == 1):
            #delta must be 2
            if(delta>2):
                raise ValueError('Imbalance between heaps!')
            elif delta==2:
                max_element = maxheap.pop_max()
                minheap.insert_below(max_element)


        median = maxheap.max_heap_dict[0]
        mediums.append(median)
    return mediums
        
def median_maintenance(data:list)->int:
    '''
        Compute median of an streaming input list and return the sum modulo 10000.
    '''
    import heapq, math
    
    medians, h_low, h_high = [], [], []

    for index, el in enumerate(data):
        half_index = math.floor(index/2)
        
        h_low_max = -heapq.nsmallest(1, h_low)[0] if h_low else float('-inf')
        h_high_min = heapq.nsmallest(1, h_high)[0] if h_high else float('inf')

        if el < h_low_max:
            heapq.heappush(h_low, -el)
        elif el > h_high_min:
            heapq.heappush(h_high, el)
        else:
            heapq.heappush(h_low, -el)

        if len(h_high)-1 > len(h_low):
            h_low_min = heapq.heappop(h_high)
            heapq.heappush(h_low, -h_low_min)
        elif len(h_low)-1 > len(h_high):
            h_low_max = -heapq.heappop(h_low)
            heapq.heappush(h_high, h_low_max)

        if half_index > len(h_low)-1:
            median = heapq.heappop(h_high)
            heapq.heappush(h_high, median)
        else:
            median = -heapq.heappop(h_low)
            heapq.heappush(h_low, -median)

        medians.append(median)

    return sum(medians)%10000

if __name__ == "__main__":
    list_integers = []
    with open("Median.txt") as infile:
        for line in infile:
            number = line.split(' ')[0]
            number = int(number)
            list_integers.append(number)
            print(number)
    mediums = medium_maintenance(list_integers)
    print(mediums)
    print(np.sum(mediums) % 10000)
    result = median_maintenance(list_integers)
    print(result)