#include "solution.h"

bool second_largest(const usize* a, usize n, usize* out)
{
  /*
      1. What exactly am I trying to acheive ?
      well given a sequence `a` of length `n` my job is to find the second
      largest element in the sequence `a`.

      e.g.
      a <- (1, 2, 3, 4, 5), n = 5
      output: 4

      e.g.
      a <- (1), n = 1
      output: 1

      a <- (), n = 0
      output: 0

      2. What information do I have ?
      `a`: input sequence.
      `n`: length of the sequence `a`.
      `out`: address to put result.

      3. What are the constraints ?
      - No dynamic allocation
      - No temporary array
      - O(1) auxiliary space
      - `a` can be null
      - `n` can be zero

      4. What invaraints must hold ?
      - if n > 1 then `out` must be a(i), where i is the element at index i in sequence a.

      5. What known problems resemble this problem ?
      I solved a find_min_max problem this problem is conceptually same instead of finding max
      I have to find second_largest.

      6. Can I derive a solution ?
      let `a` be the sequence of length `n` such that:
                {0,1,...,n - 1}

      a(i) : element of sequence `a` at index `i` where, 0 <= i < n

      Here is my idea in a nutshell I will maintain two state biggest and sec_biggest
      if biggest = k and a(i) > k then sec_biggest = biggest and biggest = a(i)
      now let me derive this mathematically and handle edge cases

      when n == 0:
       return false no second_largest exists

      when n == 1:
       return false no second_largest exists

     when n > 1:
     ∃i ∈ I : max = a(i)
     ∀j ∈ I : max >= a(j)

     ∃k ∈ I : a(k) < max ∧ ∀i ∈ I, (a(i) != max ==> a(k) >= a(i)) --- (1)

     Given:
      x = a(i), M = max, P = prev_max, where P < M

      P < x < M -> if x is in this interval then we can update P.

      has_second ∧ (P < x < M)  -->  P <- x ------------ (2)

      ¬has_second ∧ (x < M) --> has_second <- True ==> has_second = a(i)

      x > M  ->                             ------------ (3)
        P <- M
        M <- a(i)

     has_second:
     False --> P has no semantic meaning.
     True  --> P represents a valid second-largest distinct value.

     has_second = True ==> P < M

     pesudocode:
     if n == 0 || n == 1 || a == nullptr:
       return false

     let has_second = false, let prev_max = 0, let max = a(i)

     for i in 0..len:
     if a(i) > m:
       prev_max = max
       max = a[i]

       if has_second && (x > prev_max && x < m):
          prev_max = a[i]

       if !has_second && (x < m):
          has_second = true
          prev_max = a[i]
     */

  if(n == 0 || n == 1 || a == nullptr)
    return false;

  usize max = a[0], prev_max = 0;
  bool  has_second = false;

  for(usize i = 0; i < n; ++i)
  {
    if(!has_second && (a[i] < max))
    {
      has_second = true;
      prev_max   = a[i];
    }

    if(has_second && (a[i] > prev_max && a[i] < max))
      prev_max = a[i];

    if(a[i] > max)
    {
      has_second = true;
      prev_max   = max;
      max        = a[i];
    }
  }

  if(has_second)
  {
    *out = prev_max;
    return true;
  }

  return false;
}
