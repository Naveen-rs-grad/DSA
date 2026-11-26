# Bit Manipulation theory

## Clearing the rightmost set bit

Lets take an example 40 -> 0 1 0 1 0 0 0

The expected output : 0 1 0 0 0 0 0

The trick is to perform n & (n-1)

**Why this works?**

n = 40, n-1 = 39

40 = 32 + 8

39 = 32 + (4 + 2 + 1)

the left over after highest power(2^5) in 40 is 8 -> 1 0 0 0
the left over after highest power(2^5) in 39 is 7 -> 0 1 1 1

If we use & operation the right most bit is cleared and the left bits remain intact
