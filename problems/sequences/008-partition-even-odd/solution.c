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

    8. What possible solution exists ?
       [1, 2, 4, 3, 6, 9, 11], n = 7, k = 3, p = (7 - 3) = 4
       evens = [2, 4, 6)
       odds  = [1, 3, 9, 11)
       out   = [2, 4, 6, 1, 3, 9, 11]

       If I could construct one logical view of even first 0..k.
       then another logical view of odd from k..n.

       so how can I do it ?
       Q. what to do when I encounter even element?
       let x represent the number of processed even elements.
          a(i) mod 2 == 0 ->
               temp <- a(x)
               a(x) <- a(i)
               a(i) <- temp
               x    <- x + 1

    note for me: give some time to read the problem and constraints I made this problem way harder by not reading
    "Relative order within either partition need not be preserved".

    9. Why should my solution work?
       first the def. of problem is:
       "Rearrange the sequence so that all even elements precede all odd elements. Return
       the number of even elements".

       so I did the same I used interval [0, k) for even and [k, n) for odd so that
       "all even elements precede all odd elements".

       then I copied all even elements in [0, k) and since the ordering of odd elements does not matter
       I can just swap using temp.
*/

  if(n == 0 || a == nullptr)
    return 0;

  usize k = 0;

  for(usize curr = 0; curr < n; ++curr)
  {
    if(a[curr] % 2 != 0)
      continue;

    const usize temp = a[k];
    a[k++]           = a[curr];
    a[curr]          = temp;
  }

  return k;
}
