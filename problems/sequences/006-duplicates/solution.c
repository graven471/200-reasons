#include "solution.h"


usize dedup_sorted(usize* a, usize n)
{
  /*
     1. What am I trying to acheive ?
        Given a sorted sequence a of length n, remove duplicate values in place
          so that each distinct value occurs exactly once.

    e.g.
    a = (1, 1, 2, 2, 2, 3, 5, 5)
    output = 4, a = (1, 2, 3, 5) elements of sequence a(i), where 4 < i < n is unknown.

    a = (1, 2, 3, 4), a' = (1, 2, 3, 4), result = 4
    a = (7, 7, 7, 7), a' = (7),          result = 1
    a = (0, 0, 1, 1), a' = (0, 1),       result = 2
    a = (5),          a' = (5),          result = 1
    a = (),           a' = (),           result = 0

    2. What Information do I have ?
      - `a`: input sequence.
      - `n`: length of the input sequence.

    3. What Information am I missing ?
      - I don't know how many duplicates sequence a contains.

    4. What constraints must be satisfied ?
      - The input is already sorted in nondecreasing order.
      - Modify the existing array in place.
      - Preserve the ordering of distinct values.
      - Use constant auxiliary space.
      - Elements beyond the returned logical length do not matter.

    5. What Invaraints must hold ?
      - If there is `k` duplicates where 0 <= k < n the output must be (n - k).

    6. What known problems resemble this problem ?
       Well i did is_sorted problem 004 this problem is not same but the idea is quite similar
       in 004 I had to find is_sorted here I have to find duplicates.

    7. Can I derive a solution ?

     boilerplate:
      Let I be the sequence of length n such that:
        I := {0,1,...n - 1}

     a(i) : the element of sequence I at index i, where 0 <= i < n.

     since input sequence `a` is in nondecreasing order we can say:
     a(i) <= a(i + 1), where (i + 1) < n by the def. of nondecreasing order.

     and we can define duplicates as:
     ∃x,y ∈ I : x != y ∧ a(x) == a(y)

     so elements are already in nondecreasing order by constraints it must not be possible for a to have
     a(i) > a(i + 1)

     we know:
     a(x) < a(y) ∨ a(x) == a(y) only these two are possible

     so,
     ¬(a(x) < a(y)) <==> a(x) = a(y)  ---------- (1)

     while i < (n - 1):
          ¬(a(x) < a(y)) ->
               begin := a[0, i)
               end   := a[i + 1, n)
                a    <- begin..end
                n    <- n - 1

        a(x) < a(y) --> i <- i + 1

    another approach would be
    while curr < (n - 1):
        ¬(a(curr) < a(curr + 1)):
              duplicates found
        a(curr) < a(curr + 1):
              duplicates not found

     a[0, k) : contains all distinct elements encountered so far.

     k <- 1 ==> a[0, 1)

     for curr in 1..n:
       if a(k - 1) < a(curr):
          a(k) <- a(curr)
          k <- k + 1

    return k
*/

  if(n == 0 || a == nullptr)
    return n;

  usize k = 1;

  for(usize curr = 0; curr < n; ++curr)
    if(a[k - 1] < a[curr])  // possible because a(i) <= a(i + 1) by def. of problem
      a[k++] = a[curr];

  return k;
}
