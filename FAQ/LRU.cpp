/*
    PROBLEM:
    Design data structure which follows LRU . Implement:

    - capacity() : Initialize the caapcity with postive size capacity
    - get() : return the value of the key
    - put() : if key ? number of key - evict the LRU

    each entry is of key - value pair

    must run in 0(1)

    EXAMPLE DRY RUN:

    LRUCache(4) - Init LRU cache with cap as 4

    put(2,6)    LRU -> (2,6)
    put(4,7)    LRU -> (2,6) (4,7)                  -> (2,6) least recently used
    put(8,11)   LRU -> (2,6) (4,7) (8,11)           -> (2,6) least recently used
    put(7,10)   LRU -> (2,6) (4,7) (8,11) (7,10)    -> (2,6) least recently used, CACHE FULL!
    get(2)      return 6                            -> (4,7) least recently used, CACHE FULL! as 2,6 most recently used
    put(5,6)    LRU -> (8,11) (7,10) (2,6) (5,6)    -> (4,7) least recently used, CACHE FULL! evicted (4,7)
    get(7)      return 10                           -> (8,11) least recently used, CACHE FULL!
    put(5,7)    LRU -> (8,11) (7,10) (2,6) (5,10)   -> Value changed to 10

    CONCEPTS : 
    1. Double linked list
    2. hash map

    APPROACH:
    1. Init head & tail with -1, head -> prev = NULL, head-> next = tail, tail-> next = NULL, tail->prev = NULL
    2. Map structure <key, node>
    3. New node is inserted at head + push to map
    4. Insert in map, is its not present in map
    5. if node exists and value changes : Also keep track of least recenlty used, delete the LRU node and insert at front (requires deletion and insertion)
    6. If node doesn't exits & Capacity full: check the map , tail-> prev is the node I need to delete , tail second last will point to tail and new node is inserted at the head, delete the exisiting node in map and push new one to map
    

    head (-1, -1) <---> LRU 4 <---> LRU 3 <---> LRU 2 <---> LRU 1 <---> tail(-1, -1)

    LRU1 will be deleted if new ndoe is inserted

    Here deletion operation happens in 0(1) as we are just changing links

    SKELETON:

        node 
        {
            key,val
            next , prev
        }

        class LRUCache
        {
            map<int , node*> mpp;
            int cap;
            nod *head, *tail;

            LRUCache(cap)
            {   
                cap = cap;
                mpp.clear()
                head->next = tail
                tail->prev = head
            }

            get(key)
            {
                if(!mpp.has(key)) return -1;
                node *node = mpp[key]
                DeleteNode(node)
                InsertAfterHead(newnode) -> reuse the same deleted node space, as creating one adds space complexity
                return node->value
            }

            put(key, value)
            {
                if(mpp.has(key))
                {
                    node *node = mpp[key]
                    node->value = value
                    node is recemtly used
                    deletenode(node)
                    insertafterhead(node)
                }
                else
                {
                    if the map doesnt contain the elemnt check for LRU and delete it come here
                    LRU is with the prev of dummy 
                    if(size full)
                    {
                        node  = tail - > prev 
                        mpp.delete(node.key)
                        deleteNode(node)
                    }

                    NewNode = new node (key,value)
                    mpp[key] = newnode
                    insertAfterHead(Node)
                }
            }
        }
*/

#include <iostream>
#include <bits/stdc++.h>

using namespace std;

typedef struct Node
{
    Node* prev;
    Node* next;
    int key;
    int value;
} Node;

class LRUCache {
private:
    void InsertNodeAfterHead(Node *node)
    {
        node->prev = head;
        node ->next = head->next;
        head->next->prev = node;
        head->next = node;
    }

    void RemoveNode(Node *node)
    {
        // Disconnect a node withoutr freeing its memory
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
public:
    Node *head, *tail;
    unordered_map<int, Node*> Hashtable; //Using map will mis the O(1) requirement
    int size;

    LRUCache(int capacity) {
        Hashtable.clear();

        head = new Node{};
        tail = new Node{};

        // head->prev = NULL;
        tail->prev = head;
        head->next = tail;
        // tail->next = NULL;

        size = capacity;
    }
    
    int get(int key) {
        auto it = Hashtable.find(key);

        if (it == Hashtable.end())
            return -1;

        Node* node = it->second;

        RemoveNode(node);
        InsertNodeAfterHead(node);

        return node->value;
    }
    
    void put(int key, int value) {
        auto it = Hashtable.find(key);

        if(it != Hashtable.end())
        {
            //Key exits
            Node *node = it->second;
            node->value = value;

            RemoveNode(node);
            InsertNodeAfterHead(node);
            return;
        }

        if(Hashtable.size()== size)
        {
            //cache full
            Node *LeastRecentlyUsedNode = tail->prev;
            RemoveNode(LeastRecentlyUsedNode);
            Hashtable.erase(LeastRecentlyUsedNode->key);
            delete LeastRecentlyUsedNode;
        }

        // Create a new node and insert;
        Node *node = new Node{};
        node->value = value;
        node->key = key;

        InsertNodeAfterHead(node);
        Hashtable[key] = node;
    }

    void print()
{
    Node* current = head->next;

    while (current != tail)
    {
        cout << "(" << current->key << ", "
             << current->value << ") ";

        current = current->next;
    }

    cout << '\n';
}
};


int main()
{
    LRUCache Cache(4);

    Cache.put(2,6);
    Cache.put(4,7);
    Cache.put(8,11);
    Cache.put(7,9);
    Cache.print();
    Cache.get(2);
    Cache.print();
    Cache.put(5, 10);
    Cache.print();

    return 0;
}

/*
    OUTPUT:
    (7, 9) (8, 11) (4, 7) (2, 6) 
    (2, 6) (7, 9) (8, 11) (4, 7) 
    (5, 10) (2, 6) (7, 9) (8, 11)
*/


