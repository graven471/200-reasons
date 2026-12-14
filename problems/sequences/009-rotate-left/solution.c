#include "solution.h"

static inline usize gcd(usize a, usize b)
{
  while(b != 0)
  {
    const usize r = a % b;
    a             = b;
    b             = r;
  }

  return a;
}

void rotate_left(usize* a, usize n, usize k)
{
  /*
    1. What exactly am I trying to acheive?
        Given a sequence of length `n`, rotate its elements left by `k` positions in place.

    Examples:
      Input                   k   Output
      (1, 2, 3, 4, 5, 6, 7)   3   (4, 5, 6, 7, 1, 2, 3)
      (1, 2, 3, 4, 5)         1   (2, 3, 4, 5, 1)
      (1, 2, 3, 4, 5)         2   (3, 4, 5, 1, 2)
      (1, 2, 3, 4, 5)         0   (1, 2, 3, 4, 5)
      (1, 2, 3, 4, 5)         5   (1, 2, 3, 4, 5)
      (1, 2, 3, 4, 5)         7   (3, 4, 5, 1, 2)
      (42)                    3   (42)
      ()                      p   ()

    2. What are the constraints?
       - Modify the sequence in place.
       - Preserve every element and its multiplicity.
       - The exact output order matters.
       - The input need not be sorted.
       - k may be greater than or equal to n.
       - Empty sequences must be handled.
       - Use O(1) auxiliary space.

    3. What information do I have?
      - `a`: input sequence.
      - `n`: length of the input sequence.
      - `k`: how much to shift leftwards.

    4. What invariants must hold?
       - sequence length must not be modified.
       - if k <= n then k elements of the input sequence must shift to left.

    5. Can I break it into a smaller problem?
       Just try to break the input sequence into two logical part
       one part that needs to be moved another that will stay the same.

    6. What known problem resemble this problem?
       None I have never done anything like this before.

    7. What can I derive logically?
       assume 0 <= k <= n.
       rotation direction is **right to left**, or **left to right** its upto to me.

       I := {0,1,...,n-1}
       a(i) : element of the sequence `a` at index `i`, where 0 <= i < n.

       then we can say:
       [0, k) : elements that needs to be moved from left to right.
       [k, n) : elements that will move from right to left will occupy interval [0, k).
       its length is p = (n - k).

       we can clearly see that there is an interval crossing:
       elements of [0, k) will fall inside interval [k, n) and elements of the interval
       [k, n) will fall inside interval [0, k).

       example:
       a = (1, 2, 3, 4, 5, 6, 7), k = 3, n = 7

       a[0, 3) = (1, 2, 3)
       a[3, 7) = (4, 5, 6, 7)

       I want a' = (4, 5, 6, 7, 1, 2, 3)

       Interval crossing:
       a[0] <- a[3] ==> 1 <- 4 AND 4 <- 1
       a[1] <- a[4] ==> 2 <- 5 AND 5 <- 2
       ...

    8. What possible solution exists?
       well the first idea came to my mind is something like this:

       let x = 0
       copy [k, n) interval and inc x on each copy.
       then copy [0, k) after x where p = (n - k).

       this will work example:

       a = (1, 2, 3, 4, 5, 6, 7), n = 7, k = 3

       a[0, k) = (1, 2, 3)
       a[k, n) = (4, 5, 6, 7)

       after copy:
       a' = (4, 5, 6, 7, 5, 6, 7), x = 4

       then copy [0, k) after x:
       a' = (4, 5, 6, 7, 1, 2, 3)

       ques:
       the problem is I have to preserve a[0, k) when I copy a[k, n) we the constraint is
       O(1) auxiliary space so I can't have temp array.

       sol:
       we can do swapping instead, swap a[0, k) with a[k, n) as much as we can.

       then:
       k < n - k: leftover elements belongs to [k, n).
       k > n - k: leftover elements belongs to [0, k).
       k = n - k: there are no leftover elements.

       x := k <= x <= n.
       y := 0 <= y < k.

       e.g.
       k..n ->
         temp <- a(x)
         a(x) <- a(y)
         a(y) <- temp
         x    <- x + 1
         y    <- y + 1

    then if k < (n - k) ->
         we can do p = (k - y) to know how many remaining elements left in [k, n).
    if k > (n - k) ->
         we can do q = (n - x) to know how many remaining elements left in [0, k).

    # Permutation

    a  = (1, 2, 3, 4, 5, 6, 7), n = 7, k = 3
    a' = (4, 5, 6, 7, 1, 2, 3)

    i                       destination index f(i)
    0                                          4
    1                                          5
    2                                          6
    3                                          0
    4                                          1
    5                                          2
    6                                          3

    every destination index is exactly 3 less than original index.

    ques. derive a general mathematical formula expression for f(i) in terms of i, k and n.

     f(i) = i - k, k <= i < n

     f(i) = (i - k) + n, 0 <= i < k
            i - k,       k <= i < n

    I gave up I can't :(
    gpt solved this problem

    (note): for me learn these
    1. Permutations as bijective functions.
    2. Function composition and repeated application.
    3. Disjoint cycle decomposition.
    4. Modular arithmetic and congruence.
    5. Derivation of cycle length using GCD.
*/

  if(n == 0)
    return;

  k %= n;

  if(k == 0)
    return;

  usize cycles = gcd(n, k);

  for(usize start = 0; start < cycles; ++start)
  {
    usize i    = start;
    usize temp = a[i];

    do
    {
      usize dst = i < k ? n - k + i : i - k;

      usize displaced = a[dst];
      a[dst]          = temp;
      temp            = displaced;

      i = dst;
    } while(i != start);
  }
}
