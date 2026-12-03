*This project has been created as part of the 42 curriculum by jagrund, havu.*

# push_swap

## Description

**Goal:** sort a list of unique integers in ascending order using two stacks
(`a` and `b`) and a fixed set of 11 operations, printing the shortest
sequence of operations we can find.

At start, `a` holds the input (first argument on top) and `b` is empty. At
the end, `a` is sorted with the smallest value on top and `b` is empty.

| Operation | Effect |
|-----------|--------|
| `sa` `sb` `ss` | swap the top two elements of a / b / both |
| `pa` `pb` | push the top of b onto a / the top of a onto b |
| `ra` `rb` `rr` | rotate: the first element becomes the last |
| `rra` `rrb` `rrr` | reverse rotate: the last element becomes the first |

**Overview.** The program contains a disorder metric and four strategies:

- `--simple`   O(n²)    bubble-sort adaptation
- `--medium`   O(n√n)   chunk-based sorting
- `--complex`  O(n log n) cost-based greedy insertion
- `--adaptive` (default) measures the disorder and chooses one of the above

Stacks are singly linked lists (head = top). The program has no global
variables and uses only `read`, `write`, `malloc`, `free` and `exit`.

### Contributions

- **jagrund** – _fill in (e.g. parsing/validation, stack and operation
  functions, disorder metric, simple + adaptive strategy, Makefile)_
- **havu** – _fill in (e.g. medium and complex strategies, benchmark mode,
  testing)_

## Instructions

### Compilation

```sh
make        # builds ./push_swap  (-Wall -Wextra -Werror, no relink)
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

### Execution

```sh
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <int> <int> ...
```

| Flag | Meaning |
|------|---------|
| `--simple` | force the O(n²) strategy |
| `--medium` | force the O(n√n) strategy |
| `--complex` | force the O(n log n) strategy |
| `--adaptive` | choose by disorder (**default** when no strategy is given) |
| `--bench` | print statistics to **stderr** after sorting |

Operations go to **stdout**, one per line. No arguments → no output.
Invalid input (non-integer, outside the `int` range, duplicates, unknown
flag) → `Error` on stderr.

### Examples

```sh
$ ./push_swap 2 1 3 6 5 8
$ ARG="4 67 3 87 23"; ./push_swap --adaptive $ARG | wc -l
$ ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
OK
$ ./push_swap --adaptive 0 one 2 3
Error
$ ./push_swap --bench --adaptive 4 67 3 87 23 2>&1 >/dev/null
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 9
[bench] sa: 0  sb: 0  ss: 0  pa: 2  pb: 2
[bench] ra: 4  rb: 0  rr: 0  rra: 1  rrb: 0  rrr: 0
```

### Project layout

```
push_swap.h                      types and prototypes
main.c, main_utils.c             entry point, flag parsing, dispatch
push_swap_init.c, stack_init.c   argument parsing, validation, stack building
split.c, node_utils.c            helpers (split, list utilities)
*_command.c                      the 11 operations (print + count)
disorder.c                       disorder metric
bench.c, bench_utils.c           --bench output and counters
simple.c medium.c complex.c      the three strategies
adaptive.c                       disorder-based selection
tiny_sort.c                      2–5 element sorting
```

## Algorithms and technical choices

Complexity is always counted in **push_swap operations**, not in comparisons.

### Disorder metric

```
disorder = mistakes / total_pairs,   total_pairs = n(n-1)/2
```

A mistake is a pair `i < j` with `a[i] > a[j]` (an inversion). `0` = sorted,
`1` = reversed, a random permutation is close to `0.5`. It is computed once,
before any move, in O(n²) comparisons; this is outside the operation model.

### Simple – O(n²)

Bubble-sort adaptation. A pass walks along `a`: if the top two elements are
out of order it uses `sa`, then `ra`; afterwards the stack is restored with
`rra`. Passes repeat until one pass makes no swap.

- **Time:** at most n passes of O(n) operations → O(n²) operations.
- **Space:** O(n) for the stacks, O(1) extra.
- **Why:** it stops early on nearly sorted input, so it is the right choice
  for low disorder. On random input it is very slow (~19 600 operations
  for 100 numbers), which is why it is never used for high disorder.

### Medium – O(n√n)

Chunk-based sort on ranks. Every value is first replaced by its rank
(0..n-1). The ranks are split into chunks (about √(n/2) chunks, chunk size
≈ n / chunks). For each chunk, elements of that chunk are pushed to `b`
(`ra` to skip the others); elements from the upper half of the chunk are
rotated to the bottom of `b` (`rb`). Finally the maximum of `b` is rotated to
the top (`rb`/`rrb`, whichever is shorter) and pushed back with `pa`.

- **Time:** distribution: n pushes with O(√n) rotations on average per push,
  because the next element of the current chunk is within a chunk-sized
  distance. Pull-back: n pushes; the maximum always lies in the last
  (≈ √n-sized) block of `b`, so O(√n) rotations each → **O(n√n)**.
- **Space:** O(n) for the stacks, O(1) extra (ranks are stored in the nodes).

### Complex – O(n log n)

Cost-based greedy insertion (the "Turk" algorithm). All but three elements
are pushed from `a` to `b`, then the three left in `a` are sorted. Then,
repeatedly, for every element of `b` the program finds its target in `a`
(the smallest larger value), computes the number of moves needed to bring
both to the top (counting `rr`/`rrr` when both stacks rotate the same way),
and moves the cheapest element. Finally `a` is rotated so the minimum is on
top.

- **Time:** n insertions; the cost of one insertion is the cheapest of n
  candidates and shrinks as the stacks get structured, which in practice
  gives ~n log n operations (≈ 600 for n = 100, ≈ 5 500 for n = 500).
  **Honest note:** the bound is empirical. Selecting the cheapest element
  needs O(n) work per step, so the *computation* is O(n²); a strict
  worst-case proof of O(n log n) *operations* is not given here.
- **Space:** O(n) for the stacks, O(1) extra.

### Adaptive

| Disorder | Method | Class |
|----------|--------|-------|
| `< 0.2` | simple (bubble) | O(n²) |
| `0.2 ≤ d < 0.5` | medium (chunks) | O(n√n) |
| `≥ 0.5` | complex (greedy insertion) | O(n log n) |
| n = 2..5 | dedicated tiny sort (constant number of operations) | O(1) |

**Rationale for thresholds.** They are the ones fixed by the subject. Low
disorder means few inversions, so bubble sort finishes after few passes and
its bad worst case never occurs. A random permutation has disorder ≈ 0.5, so
random input lands in the medium or complex class; both are good on random
data. Above 0.5 the input is mostly reversed, and only the complex method
stays cheap there.

**Complexity argument.** Each regime inherits the bound of its method.
Measuring the disorder is O(n²) comparisons but zero operations. Total space
is O(n) (two stacks) plus O(1) extra.

## Performance

Average over 15 random permutations (operations):

| Strategy | n = 100 | n = 500 |
|----------|---------|---------|
| `--simple` | 19 586 | 538 109 |
| `--medium` | 693 | 6 344 |
| `--complex` | 612 | 5 516 |
| `--adaptive` | 655 | 5 764 |

Subject benchmarks: 100 numbers < 700 (excellent) / < 1500 / < 2000;
500 numbers < 5500 (excellent) / < 8000 / < 12000.

## Testing

- `make re` with `-Wall -Wextra -Werror` and `norminette` pass.
- All sizes 1..12 and random inputs up to 500 verified with a checker;
  edge cases: empty input, one number, `INT_MIN`/`INT_MAX`, duplicates,
  non-numeric and overflowing values, flags in any position.
- No memory leaks (valgrind / `leaks`).

## Resources

- Subject: *push_swap* (42 curriculum), v1.2.
- Donald Knuth, *The Art of Computer Programming, Vol. 3: Sorting and
  Searching*.
- Wikipedia: [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation),
  [Bubble sort](https://en.wikipedia.org/wiki/Bubble_sort),
  [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)),
  [Radix sort](https://en.wikipedia.org/wiki/Radix_sort).
- Linked lists and stacks: <https://en.wikipedia.org/wiki/Linked_list>.
- 42 community write-ups on the "Turk algorithm" for push_swap.

### Use of AI

AI (Claude) was used as a tutor and reviewer, not as a code generator for the
strategies. Specifically:

- **Disorder metric and small-size sorting:** step-by-step guidance and
  explanation of the inversion count, 3- and 5-element cases; the code was
  written by the learners.
- **Understanding the code:** explanations of each file, of the algorithms and
  of their complexity.
- **Makefile, header and cleanup:** help with fixing the Makefile, completing
  `push_swap.h` and removing the unused `checker` parameter.
- **Testing and audit:** test scripts (edge cases, correctness matrix,
  Python checker for macOS), memory-leak and norminette checks, review against
  the subject.

All code was read, understood and can be explained by both learners.
