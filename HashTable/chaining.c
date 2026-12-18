/*
    We have two methods to solve the collision problem in hash table. 
    One is the chaining and another linear probing. 
    So, what exactly the collision means is, let's say if there are ten entries and let's say the key value is given beyond ten. 
    So we will be Hashing it to the existing keys, and then we will be attaching to the hash table in the form of linked list. 
    And so let's say the table size is ten, and the key provided is (2,5). Like value of key is two and the data is five for that key.
    And let's say we have a second node. The value (12, 10). We have since we have only ten elements. The we take 12 % 10, 
    which is 2, and the value is 10 (not affected). So now this we have already we have a existing element in the index two. 
    So there we form a linked list. The new node which is being attached is present in the head, and then the linked list grows.
*/

#include <stdio.h>
#include <stdlib.h>


#define TABLE_SIZE 10

//data structures
typedef struct Node
{
    int key;
    int val;
    struct Node *next;
} Node;

typedef struct
{
    Node* Buckets[TABLE_SIZE];
    size_t count;
} HashTable;


//init function
void ht_init(HashTable *ht)
{       
    for(int i=0;i<TABLE_SIZE;i++)
    {
        ht->Buckets[i] = NULL;
    }
    ht->count = 0;
}

//hash function
int ht_hash(int key)
{
    return key % TABLE_SIZE;
}

//insert/update function
bool ht_insert(HashTable *ht, int key, int value)
{
    //Index the key linked list
    //if key exists update it
    int hashed_key = ht_hash(key);
    for(Node *cur = ht->Buckets[hashed_key];cur!=NULL;cur = cur->next)
    {
        if(cur->key == key)
        {
            cur->val = value;
            return true;
        }
    }

    //if not insert at head
    Node *new_node = malloc(sizeof(Node));
    if(!new_node) return false; 
    new_node->key = key;
    new_node->val = value;
    new_node->next = ht->Buckets[hashed_key];
    ht->Buckets[hashed_key] = new_node;
    ht->count++;
    return true;

}

//search function
bool ht_search(HashTable *ht, int key, int *key_value)
{
    int hashed_key = ht_hash(key);
    for(Node *cur = ht->Buckets[hashed_key];cur!=NULL;cur = cur->next)
    {
        if(cur->key == key)
        {
            *key_value = cur->val;
            return true;
        }
    }
    return false;
}

//delete function
bool ht_delete(HashTable *ht, int key)
{
    int hashed_key = ht_hash(key);
    Node* prev = NULL;
    for(Node *cur = ht->Buckets[hashed_key];cur!=NULL;cur = cur->next)
    {  
        if(cur->key == key)
        {
            if(prev == NULL)
            {
                ht->Buckets[hashed_key] = cur->next;   /* deleting the head */
            }
            else
            {
                prev->next = cur->next;
            }
            free(cur);
            ht->count--;
            return true;
        }
        prev = cur;
    }
    return false;
}

//Print function
void ht_print(HashTable *ht)
{
    printf("----\n");
    for(int i=0;i<TABLE_SIZE;i++)
    {
        if(ht->Buckets[i]!=NULL)
        {
            printf("%d : ", i);
            for(Node *cur = ht->Buckets[i]; cur; cur = cur->next)
            {
                printf("%d ", cur->val);
            }
            printf("\n");
        }
    }
}


int main()
{

    HashTable ht1;

    ht_init(&ht1);
    ht_insert(&ht1, 0, 10);
    ht_insert(&ht1, 1, 20);
    ht_insert(&ht1, 2, 30);
    ht_insert(&ht1, 3, 40);
    ht_insert(&ht1, 0, 20);
    ht_insert(&ht1, 12, 50);

    ht_print(&ht1);

    ht_delete(&ht1, 1);

    ht_print(&ht1);

    int searched_value;
    ht_search(&ht1, 12, &searched_value);
    printf("Searched - %d : value - %d\n", 12, searched_value);

    ht_search(&ht1, 2, &searched_value);
    printf("Searched - %d : value - %d\n", 2, searched_value);

    return 0;
}