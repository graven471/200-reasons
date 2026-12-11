#include "solution.h"

void move_zeros(usize* a, usize n)
{
  /*
      1. What exactly am I trying to acheive ?
       Given a sequence `a` of length `n`, move every zero-valued elements to the end
       while preserving the relative order of all nonzero elements.

       e.g.
       a  = ()
       a' = ()

       a  = (0, 3, 0, 1, 5, 0, 2)
       a' = (3, 1, 5, 2, 0, 0, 0)

       a  = (1, 2, 3, 4, 5)
       a' = (1, 2, 3, 4, 5)

       a  = (1, 2, 3, 4, 0)
       a' = (1, 2, 3, 4, 0)

       a  = (0, 0, 0)
       a' = (0, 0, 0)

    2. What are the constraints ?
    - The input is not necessarily sorted.
    - Modify the array in place.
    - Preserve the relative order of nonzero elements.
    - Preserve the original length and every element's multiplicity.
    - Use constant auxiliary space.

    3. What Information do I have ?
    - 'a`: input sequence.
    - `n`: length of the input sequence.

    4. What Information am I missing ?
     I don't know how many zero elements are in the input sequence.

    5. What known problems resemble this problem ?
     I have done a problem where I had to remove the duplicates in place this problem has kinda of similar idea.

    6. Can I break it into a smaller problem ?
       Initially I can just try to calculate how many zero elements are inside the sequence.

     6. What can I logically derive ?
      I := (0,1,...,n-1)

      a(i) : element of sequence a at index i, where 0 <= i < n

     we have two distinct element types logically:

      ∀x ∈ I : a(x) == 0
      ∀x ∈ I : a(x) != 0

      let k represent the number of zero elements in sequence a.
      p := (n - k) represent number of nonzero elements in sequence a.

      then what we want is:
      ∀x ∈ ℤ : 0 <= x < p  ==> a(x) != 0
      ∀x ∈ ℤ : p <= x < n  ==> a(x) == 0

      in Interval:
      [0, p) : nonzero elements, where p < n
      [p, n) : zero elements.

      8. What possible solutions exists ?
      One solution came to my mind is that fill the interval [0, p) with
      ∀x ∈ ℤ : 0 <= x < p  ==> a(x) != 0

      then fill the interval [p, n) with exactly k = n - p zeros.

      for curr in 0..n:
          if a[curr] != 0:
             a[p++] = a[curr]

    for z in p..n:
        zero(a + p, 0, (n - p) * 8)

    8 because n - k represent number of zeros while zero() needs to know how many
    bytes it should zero

    9. Why should my solution work ?
    ok so we already derived
     p = n - k, where p represents number of non-zero elements
     then we can rewrite it as
     k = n - p
     which will say number of zero elements

     so if we process p elements while maintaing its order then one half is done [0, p)
     we can then set p..n to zero [p, n) by with k = (n - p) zero that builds the
     second half of the problem.
*/

  if(a == nullptr || n == 0)
    return;

  usize p = 0;

  // [0, p)
  for(usize curr = 0; curr < n; ++curr)
    if(a[curr] != 0)
      a[p++] = a[curr];

  // [p, n)
  __builtin_memset(a + p, 0, (n - p) * sizeof(usize));
}
