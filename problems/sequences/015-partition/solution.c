#include "solution.h"

usize partition(usize* a, usize n, usize pivot)
{
  /*
      What exactly am I trying to acheive?
      Given an array and a pivot value, rearrange the array such that every element strictly
      smaller than the pivot precedes every element greater then or equal to it.

      Return the number of elements strictly smaller than the pivot.

      Examples:
      Input                   Pivot                output                   Return
      (4, 2, 7, 1)             3                    (2, 1, 7, 4)             2
      (5, 2, 5, 1)             5                    (2, 1, 5, 5)             2
      (1, 2, 3)                5                    (1, 2, 3)                3
      (7, 8, 9)                5                    (7, 8, 9)                0
      (5, 5, 5)                5                    (5, 5, 5)                0
      ()                       5                    ()                       0

      Constraints:
      - Modify the array in place.
      - Preserve every element and its multiplicity.
      - Relative ordering within either parition is unrestricted.
      - The pivot need not exists in the array.
      - Elements equal to the pivot belong to the right position.
      - Use O(1) auxiliary space.

    What Information do I have?
    - `a`: input sequence.
    - `n`: length of the input sequence.
    - `pivot`: value of the pivot.

    Thinking:
    so, I have a sequence a = (a_0,a_1,...a_n-1) and I have a pivot call it w.
    my job is this parition the sequence `a` into two separate intervals.
    a(i) := a_i, 0 <= i < n.

    I := [0, n)

    ∀i ∈ [0, k), a(i) < w
    ∀i ∈ [k, n), a(i) >= w

    we can build [0, k) iff a(i) < w.
    and we can build [k, n) iff a(i) >= w.

    after processing curr, a[0, k) are all < w, a[k..curr] are all >= w, and a[curr+1..n] is untouched.
*/

  if(a == nullptr)
    return 0;

  usize k = 0;

  for(usize curr = 0; curr < n; curr++)
  {
    if(a[curr] >= pivot)
      continue;

    const usize temp = a[k];
    a[k++]           = a[curr]; /* since a[curr] < w */
    a[curr]          = temp;
  }

  return k;
}
