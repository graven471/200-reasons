#include "solution.h"

usize partition_even(usize* a, usize n)
{
  /*
    1. What exactly am I trying to acheive?
        Rearrange the sequence so that all even elements precede all odd elements. Return
        the number of even elements.

       Examples:
       Input                      One valid output               Return
       (1, 2, 3, 4)               (2, 4, 1, 3)                    2
       (2, 4, 6)                  (2, 4, 6)                       3
       (1, 3, 5)                  (1, 3, 5)                       0
       (1, 0, 3, 2)               (0, 2, 1, 3)                    2
       (2, 3, 2, 3)               (2, 2, 3, 3)                    2
       ()                         ()                              0

    2. What Information do I have?
      - `a`: input sequence.
      - `n`: length of the input sequence.

    3. What Information is missing?
        I do not know how many odd's or even elements are in the input sequence.

    4. What constraints must be satisfied?
       - Modify the sequence in place.
       - Preserve every original element and its multiplicity.
       - Relative order within either partition need not be preserved.
       - use O(1) auxiliary space.
       - Zero is considered even.

    5. What invariants must be hold?
       - if there exists k even elements in the sequence then the left-closed interval [0, k)
         must not contain any odd elements.

    6. Can I break it into a smaller problem?
       - count how many odd's and even elements are in the sequence.
       - create a logical view of odd and even elements same array just different view.

    7. What can I derive logically?
       I := {0,1,...,n-1}
       a(i) : element of sequence `a` at index i, where 0 <= i < n.

       ∀i ∈ I : even(a(i)) <==> a(i) mod 2 == 0   ------------- (1)
       ∀i ∈ I : odd(a(i))  <==> a(i) mod 2 != 0   ------------- (2)

       so, when n > 1:
       let k represent number of even elements in `a`, where 0 <= k <= n.
       let p represent number of odd  elements in `a`, where k <= p <= n.

       [0, k) : even elements.
       [k, n) : p = (n - k) odd elements.
*/

  return 0;
}
