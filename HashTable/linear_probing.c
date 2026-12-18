/*
    Linear probing also solves the problem of collision, and here the agenda is we will be using one single continuous array,
    and then we will be placing the elements in the in that array.
    The free element or the element to be inserted, is placed on the index if the index is not occupied.
    Or, in the adjacent index, wherever the, index or the slot is free, based on the this approach,
    we will be doing the search operation, deletion operation, and insertion operation.
*/

#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10

//Data structures

typedef enum {SLOT_EMPTY, SLOT_OCCUPIED, SLOT_DELETED} SlotState;
typedef struct
{
    int key;
    int value;
    SlotState state;
} Slot;

typedef struct {
    Slot   slots[TABLE_SIZE];
    size_t count;
} HashTable;


//init function
void ht_init(HashTable *ht) {
    for (size_t i = 0; i < TABLE_SIZE; i++)
        ht->slots[i].state = SLOT_EMPTY;
    ht->count = 0;
}

//hash function
static size_t ht_hash(int key) {
    return (unsigned int)key % TABLE_SIZE;
}

//search and get index function

/* Returns the index of key, or -1 if absent */
static long ht_find_index(const HashTable *ht, int key)
{
    int home_index = ht_hash(key);
    for(int i =0;i<TABLE_SIZE;i++)
    {
        int index = (home_index + i) % TABLE_SIZE;
        Slot slot = ht->slots[index];
        if(slot.state == SLOT_EMPTY) return -1; //Empty slot means no element inserted in the index which means the key we re search will not be here and moving forward
        if(slot.state==SLOT_OCCUPIED && slot.key == key) return index;
    }
    return -1;
}

bool ht_search(const HashTable *ht, int key, int *out_value) {
    long idx = ht_find_index(ht, key);
    if (idx < 0) return false;
    *out_value = ht->slots[idx].value;
    return true;
}

//insert/update function
bool ht_insert(HashTable *ht, int key, int value)
{
    //Check if key value is already exisiting
    int exisiting = ht_find_index(ht, key);
    if(exisiting >= 0)
    {
        ht->slots[exisiting].value = value;
        return true;
    }

    //if not traverse to an empty slot and insert
    size_t home = ht_hash(key);
    for (size_t i = 0; i < TABLE_SIZE; i++) {
        size_t idx = (home + i) % TABLE_SIZE;
        Slot *s = &ht->slots[idx];
        if (s->state != SLOT_OCCUPIED) {                 /* EMPTY or tombstone: reuse */
            s->key = key;
            s->value = value;
            s->state = SLOT_OCCUPIED;
            ht->count++;
            return true;
        }
    }
    return false;                                        /* table full */
}

//delete function
bool ht_delete(HashTable *ht, int key) {
    long idx = ht_find_index(ht, key);
    if (idx < 0) return false;
    ht->slots[idx].state = SLOT_DELETED;                 /* tombstone, NOT empty */
    ht->count--;
    return true;
}

//pritn function
void ht_print(const HashTable *ht) {
    printf("Hash table (count = %zu, size = %d, load = %.2f)\n",
           ht->count, TABLE_SIZE, (double)ht->count / TABLE_SIZE);
    printf("+-------+------------------------------+\n");
    printf("| Index | Slot                         |\n");
    printf("+-------+------------------------------+\n");

    for (size_t i = 0; i < TABLE_SIZE; i++) {
        const Slot *s = &ht->slots[i];
        printf("| %5zu | ", i);
        switch (s->state) {
        case SLOT_EMPTY:
            printf("%-28s |\n", "EMPTY");
            break;
        case SLOT_DELETED:
            printf("%-28s |\n", "DELETED (tombstone)");
            break;
        case SLOT_OCCUPIED: {
            size_t home = ht_hash(s->key);
            size_t dist = (i + TABLE_SIZE - home) % TABLE_SIZE;   /* probes away from home, handles wrap */
            char buf[29];
            snprintf(buf, sizeof buf, "%d:%d (home %zu, +%zu)", s->key, s->value, home, dist);
            printf("%-28s |\n", buf);
            break;
        }
        }
    }
    printf("+-------+------------------------------+\n");
}

int main()
{

    HashTable ht1;

    ht_init(&ht1);

    ht_insert(&ht1, 0, 10);
    ht_insert(&ht1, 2, 20);
    ht_insert(&ht1, 10, 30);
    ht_insert(&ht1, 3, 40);
    ht_insert(&ht1, 0, 50);

    ht_print(&ht1);

    ht_delete(&ht1, 3);
    ht_insert(&ht1, 3, 70);

    ht_print(&ht1);


    return 0;
}