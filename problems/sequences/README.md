# Sequences

1. What is a Sequence?

A sequence is a ordered collection of elements, Mathematically, a finite sequence of length _n_ can be defined as a function:

```text
 A: {0, 1,...,n - 1} -> S
```

where:

- _n_ is the length.
- _S_ is the domain of possible element values.
- _A(i)_ is the element at position _i_.

For example:

```text
idx: 0  1  2  3  4  5
A:   7  3  9  3  5  2

Sequence A, length = 6
```

#### Region of a sequence

```text
idx: 0  1  2  3  4  5  6  7
A:   7  3  9  3  5  2  8  4
     |_____|  |_____|  |__|
     prefix   Interior    suffix
     [0,3)    region       [6, 8)
              [3,6)
```

**Subarray**: Elements must be contiguous (consecutive indices).
**Subsequence**: Elements need not be contiguous, but their original relative order must be preserved.

#### Half-open intervals

```text
[l, r)
```

This describes elements starting at index _l_, up to but excluding index _r_.

Useful properties of Half-open intervals:

- Length: _r - l_
- Empty region: _[i, i)_
- Entire sequence: [0, n)
- Adjacent regions: _[l, m)_ and _[m, r)_

#### State and state transitions

An alogrithm can be thought of as a machine that transforms state.

```text
S_0 -> S_1 -> S_2 -> ... -> S_k
```

Each transition performs some operation and changes what the algorithm knows or stores.

### Invariants

**An invariant is a property that remains true at specified points throughout an algorithm's execution.**

**Initialization**: Is the property true before the first iteration?

**Maintenance**: If it is true before an iteration, does executing that iteration preserve it?

**Termination**: When the loop terminates, does the invariant combined with the termination condition imply the required result?

```text
Precondition -> Initial state -> State transition (Preserve the invariant) -> Termination -> Postcondition (what must finally be true)
```
