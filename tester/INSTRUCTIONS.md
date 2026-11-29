# Making `--complex` use O(n log n) operations

## The simple explanation

The current complex sort repeatedly takes one value from stack B, lines it up with
its target in stack A, and pushes it back. Lining up a value can take many rotations.
Doing that for many values can emit close to n rotations per value, which gives a
worst-case count of O(n²).

To guarantee O(n log n) Push_swap operations, replace that greedy insertion loop
with a binary radix sort over ranks. Radix sort handles one binary digit at a time.
For each digit, it scans the stack once and uses `pb` or `ra`, then moves the values
in B back with `pa`.

## Steps to change `complex.c`

1. Keep the small-stack shortcut. For larger stacks, assign each value a unique rank
   from `0` to `n - 1`, in the same order as the values. The rank is stored in the
   existing `pre_index` field. This makes the algorithm work for negative numbers
   and the full `int` range without doing bit operations on the original values.
   The existing rank helper is private to `medium.c`; copy it into `complex.c` for a
   minimal change, or move it to a shared utility if both strategies should reuse it.
2. Remove the greedy insertion path: the initial `pb` loop, repeated calls to
   `init_nodes` and `move_nodes`, and the final rotation to the smallest value.
3. Find how many bits are needed to represent rank `n - 1`. For each bit, starting
   with the least significant bit:

   ```text
   repeat exactly n times:
       if the top value's current bit is 0:
           pb
       else:
           ra
   while B is not empty:
       pa
   ```

4. Pass the benchmark context to each operation, as the current algorithms do, so
   `--bench` continues to count the emitted instructions.

The scan must run exactly `n` times per bit. A `pb` removes the top item from A,
while an `ra` moves it to the bottom; together, those actions examine every item
once. Returning B takes at most another `n` `pa` operations. Thus each bit emits at
most `2n` operations. Ranks from `0` through `n - 1` need at most
`ceil(log2(n))` bits, so the total is at most:

```text
2 * n * ceil(log2(n)) = O(n log n) operations
```

The `pb`/`pa` pair also restores the order of the zero-bit group, so each pass is a
stable partition. Processing bits from least significant to most significant sorts
the ranks after all bits have been handled.

## Keep the cost claims accurate

The subject measures complexity by emitted Push_swap operations. Rank preparation
does not add stack-operation lines, but its CPU cost still affects runtime. The
current `pre_index` implementation scans the whole stack for every value, so it
takes O(n²) CPU time. For faster runtime too, prepare the rank mapping by sorting
the values and assigning ranks in O(n log n) time.

After implementing the radix path, verify it with the checker for sorted, reverse,
random, and negative inputs, including `INT_MIN` and `INT_MAX`. Use `--bench
--complex` and confirm that the operation count stays below
`2 * n * ceil(log2(n))` for the radix path, while benchmark text remains on stderr.
