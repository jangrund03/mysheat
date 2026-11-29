# Code structure and review

## Current structure

- `main.c` handles command line flags, chooses an algorithm, initializes the stacks, and frees them at exit.
- `stack_init.c`, `split.c`, and `error_utils.c` validate and parse input, build the initial stack, and handle cleanup on errors.
- `node_utils.c` contains linked-list helpers and node allocation. The stack is a doubly linked list of `t_stack_node` values defined in `push_swap.h`.
- `push_command.c`, `swap_command.c`, `rotate_command.c`, and `rev_rotate_command.c` implement stack operations and print their instruction names.
- `tiny_sort.c`, `simple.c`, `medium.c`, and `complex.c` implement sorting strategies. `adaptive.c` selects a strategy using `disorder.c`.
- `push_swap_init.c` computes node positions, targets, and movement costs; `push_swap_commands.c` completes rotations.
- `test/run.py` is the test entrypoint. The other Python files separate shared operation replay, input validation, sorting behavior, and larger random cases.

## Changes made

- Integer parsing now accepts exactly the signed `int` range, including `INT_MIN`, and rejects overflow while accumulating digits. Syntax validation remains strict, so whitespace or trailing characters in an individual token are rejected.
- `append_node` reports allocation failure. `stack_init` routes that failure through the existing cleanup and error path instead of silently sorting a partial stack.
- Stack construction now keeps a tail pointer, so appending `n` input values takes O(n) overall instead of repeatedly scanning the list in O(n²).
- `ft_split` no longer uses static index state, checks every allocation, and frees already allocated words if a later allocation fails. `free_matrix` now also releases the pointer array.
- Added Python tests for malformed input, duplicate values, range boundaries, one-element and other sorting cases, negative values, and larger deterministic permutations. The tests replay output instructions to verify the final stack.
- Added `make test`; its runner imports only the four project test modules and executes them concurrently, avoiding broad standard-library test discovery.
- Implemented `--bench` with optional strategy flags. It reports pre-sort disorder, the selected strategy and complexity, total operations, and per-operation counts on stderr while leaving the operation stream on stdout.

## Persistent organization and performance concerns

- Several source files have stale copy-pasted header comments that name another file, and function declarations are repeated in implementation files instead of being consistently kept in `push_swap.h`.
- `compute_disorder` examines every pair, so adaptive selection costs O(n²) before sorting begins.
- `medium.c` ranks each value by scanning the full stack for every node, which is O(n²). `simple.c` uses bubble-style passes and is also O(n²).
- Linked-list algorithms repeatedly call `stack_len` inside loops. Each call traverses the list, adding avoidable work for larger inputs.
- To reduce adaptive overhead, count inversions with coordinate compression and a Fenwick tree (O(n log n)); replace `medium.c`'s repeated rank scans with one sorted index map (O(n log n)); and use a non-quadratic strategy for larger inputs instead of `simple.c`'s bubble passes. Cache stack sizes across loops to avoid repeated linked-list traversals.
- `free_matrix` and `ft_split` had unclear ownership behavior; this is corrected for normal, parse-error, and partial-allocation paths. The project still has no centralized allocation/error-return policy, so other future allocation sites would need to follow the same explicit propagation pattern.
- The Makefile's `fclean` target removes the executable but does not remove object files; `clean` and `fclean` semantics should be reviewed separately.

## Verification

`make test` passes all three test modules. The reported order case 4 (`./push_swap 1`) emitted `Error` from the stale executable already present in the workspace; after rebuilding, it emits no operations and the checker reports `OK`. The shell script `push_swap_test_linux.sh` itself was not run because it can hang in its large random-number section. Python large-input cases have per-process timeouts.
