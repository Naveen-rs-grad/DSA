# Hashing

You want to look up a key in O(1) on average. Arrays give O(1) access by index, so a hash function turns a key into an index: idx = hash(key) % TABLE_SIZE.

The problem both methods solve: collisions
There are more possible keys than slots, so two keys will land on the same index. With 11 slots, 5, 16 and 27 all map to 5. Chaining and probing are two different answers to "where does the second key go?"

<p align="center">
  <img src="Images/HT1.png" alt="HT1">
</p>

## Chaining

On collision - add key to head of linked list, each key slot is of linkedlists


## Probing