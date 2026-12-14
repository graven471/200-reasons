#include "solution.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

usize longest_run(const usize* a, usize n)
{
  /*
   1. What exactly am I trying to acheive?
      Given a sequence of length `n`, find the length of the longest contigious run of equal elements.

      Examples:
      Input                                     return
      (1, 1, 2, 2, 2, 3)                          3
      (5, 5, 5, 5)                                4
      (1, 2, 3, 4, 5)                             1
      (1, 1, 2, 1, 1)                             2
      (1, 2, 2, 3, 3, 3)                          3
      (0, 0, 0, 1, 1)                             3
      (42)                                        0
      ()                                          0

    2. What Information do I have?
       `a`- input sequence.
       `n`- len of the input sequence.

    3. What Information is missing?
       I do not know longest contigious run of equal elements.

    4. What are the constraints?
       - The input is not necessarily sorted.
       - Do not modify the input sequence.
       - Equal elements must be consecutive to belong to the same run.
       - Return the length, not the element value or starting index.
       - Use O(1) auxiliary space.
       - Return zero for an empty sequence.

    5. What known problem resemble this problem?
       None.

    6. Can I reduce the problem?
       I have no Idea how to do it.

    7. What can I derive logically?
       I := {0, 1,..., n - 1}
       a(i) : element of the sequence `a` at index `i`, where 0 <= i < n.

       What does it mean by the "longest contiguous run of equal elements".
       there exists an interval:
       max{r - l | P(l, r)} where, 0 <= l <= r <= n
       [l, r)
       length: r - l
       ∀x ∈ [l, r - 1) : a(x) == a(x + 1)

    8. What possible solution exists?
       I wanna find the largest interval where its elements are equal.
       how do we keep track of an interval?
       we track of start and end then end - start gives the length
       how can I avoid small intervals overwriting curr largest interval?

    let start = 0, let end = 0, let is_init = false, let largest = 0

       a(i) == a(i + 1) ->
       !is_init ->
             is_init <- True
             start <- i

       a(i) != a(i + 1) ->
         is_init ->
            end <- i
            largest <- max(largest, (end - start + 1))
            is_init <- False

    is_init ->
       largest <- max(largest, n - start)

    return largest

    example:
    a (1, 1, 2, 2, 2, 3), n = 6

    |[l, r]| r - l + 1

    equal intervals:
    a[0, 1], a[2, 4]

    length = 1 - 0 + 1 = 2
    length = 4 - 2 + 1 = 3

    largest = max((1 - 0 + 1), (4 - 2 + 1))
            = max(2, 3)
            = 3

*/

  if(n == 0 || a == nullptr)
    return 0;

  usize start = 0, end = 0, largest = 1;
  bool  b_is_init = false;

  for(usize i = 0; i < (n - 1); ++i)
  {
    if(a[i] == a[i + 1])
    {
      if(!b_is_init)
      {
        b_is_init = true;
        start     = i;
      }
    }

    if(a[i] != a[i + 1])
    {
      if(!b_is_init)
        continue;

      end       = i;
      largest   = MAX(largest, ((end - start) + 1));
      b_is_init = false;
    }
  }

  if(b_is_init)
    largest = MAX(largest, (n - start));

  return largest;
}
