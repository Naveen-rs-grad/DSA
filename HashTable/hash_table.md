# Hashing

You want to look up a key in O(1) on average. Arrays give O(1) access by index, so a hash function turns a key into an index: idx = hash(key) % TABLE_SIZE.

The problem both methods solve: collisions
There are more possible keys than slots, so two keys will land on the same index. With 11 slots, 5, 16 and 27 all map to 5. Chaining and probing are two different answers to "where does the second key go?"

<p align="center">
  <img src="Images/HT1.png" alt="HT1">
</p>

## Chaining

On collision - add key to head of linked list, each key slot is of linkedlists

Chaining. Lastly this way is the most easiest of all. Each Index will be it's own List and so the values with the same hashindexes will be put on the same List. Again, we have a performance increase when many values fall into the same key, but we don't have bad clusters like in Linear Probing. That means that we don't have values from other key's in between, but search only in the specific key List. So, the perfromance will only be affected on those key's that have many values and the others will continue working just fine!


## Linear Probing

Linear Probing, maybe the most simple one. It solves the Collisions by inserting the value to the next free space after the hashindex the hashfunction gave us. It works great when the values end up on different indexes. When clusters are formed they will decrease the performance dramatically

1. Insertion, step by step

TABLE_SIZE = 11, hash(k) = k % 11. Insert **5, 16, 27, 3, 14**.

| Key | Home slot | Probes              | Lands at |
|-----|-----------|---------------------|----------|
| 5   | 5         | 5 ✅                | 5        |
| 16  | 5         | 5 ❌ → 6 ✅         | 6        |
| 27  | 5         | 5 ❌ → 6 ❌ → 7 ✅  | 7        |
| 3   | 3         | 3 ✅                | 3        |
| 14  | 3         | 3 ❌ → 4 ✅         | 4        |

```
index:  0    1    2    3    4    5    6    7    8    9    10
      +----+----+----+----+----+----+----+----+----+----+----+
      |    |    |    | 3  | 14 | 5  | 16 | 27 |    |    |    |
      +----+----+----+----+----+----+----+----+----+----+----+
                       ^    ^    ^    ^    ^
                       h=3  h=3  h=5  h=5  h=5
                       \_______ one cluster ______/
```

## Chaining vs Linear Probing
| Aspect         | Chaining                    | Linear Probing                      |
|----------------|-----------------------------|-------------------------------------|
| Memory         | Heap nodes (malloc)         | One static array, no malloc         |
| Cache          | Pointer chasing             | Sequential, cache-friendly          |
| α > 1          | OK                          | Impossible                          |
| Delete         | Simple unlink               | Needs tombstones                    |
| Embedded fit   | Weaker (heap, fragmentation)| Strong (fixed, deterministic memory)|