#include "solution.h"
#include <assert.h>
#include <stdint.h>

usize search_sorted(const usize* a, usize n, usize target)
{
  /*
      Given a sorted sequence `a` of length `n` and a target value `t`, determine whether `t` exists
      in the sequence and return its index.

      Examples:
      Input                                 Target              Return
      (1, 3, 5, 7, 9)                        7                   3
      (1, 3, 5, 7, 9)                        4                   SIZE_MAX
      (2, 4, 6, 8)                           2                   0
      (1, 2, 2, 2, 5)                        2                   Any of 1,2,3
      (42)                                   42                  0
      ()                                     x                   SIZE_MAX

      Constraints:
      - Input is sorted in nondecreasing order.
      - Duplicate elements are permitted.
      - Return any valid matching index.
      - Return SIZE_MAX if the target is absent.
      - Do not modify the input.
      - Use O(1) auxiliary space.
      - Target time complexity is O(log n).

      we have the following:
      `a`: input sequence, `n`: length of the input sequence and `t`: target byte.

      since input sequence is sorted by def we know that:
      ∀i ∈ [1, n) : a(i - 1) <= a(i)
      P(x, t) = ∀i ∈ [0, n) : a(i) == target, 0 <= i < n.

      we can say:
      assume n > 0 then target < a(0) ==> target does not exists in whole sequence by def. of the transitivity.
      n > 0 ∧ t < a(0) ==> t ∉ a[0, n)

      we can also say given a sub-sequence [x, y), 0 <= x < y < n if a(0) > target then target does not exists
      in this sub-sequence.

      like k = 0
      then k = n / 2
      a(k) > target
        then skip [k + 1, n]

    (note): this is called "binary search" :p
*/

  if(n == 0)
    return SIZE_MAX;

  usize lo = 0, hi = n;

  while(lo < hi)
  {
    usize mid = lo + (hi - lo) / 2;

    if(a[mid] == target)
      return mid;

    if(a[mid] < target)
      lo = mid + 1;
    else
      hi = mid;
  }

  return SIZE_MAX;
}
