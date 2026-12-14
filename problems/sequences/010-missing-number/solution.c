#include "solution.h"

usize missing_number(const usize* a, usize n)
{
  /*
    1. What exactly am I trying to acheive?
       Given an array of n distinct intergers drawn from the range [0, n], find the single
       missing integer.

       Examples:
       Input                   n                     Return
       (3, 0, 1)               3                      2
       (0, 1, 2, 3)            4                      4
       (1, 2, 3, 4)            4                      0
       (4, 2, 0, 1)            4                      3
       (0)                     1                      1
       (1)                     1                      0
       ()                      0                      0

       basically given the interval [0, n] find one missing integer.

     2. What are the constraints?
        - Every input element belongs to [0, n].
        - All input elements are distinct.
        - Exactly one integer is missing.
        - The input is not necessarily sorted.
        - Do not modify the input array.
        - Use O(1) auxiliary space.
        - Empty input is valid.

    3. What Information do I have?
       - `a`: input array.
       - `n`: describes end interval.

    4. What Information am I missing?
       - I do not know the missing integer in [0, n].

    5. Can I break it into a smaller problem?
       we can first try to derive the core mathematical definition of missing integer.

    6. What known problems resemble this problem?
       None

    7. What can I derive logically?
       I := {0, 1,...,n - 1}
       a(i) : element of array `a` at index `i`, where 0 <= i < n.

       our working interval is: [0, n] its not sorted and we can't modify it.

       a = [4, 1, 0, 5, 2] and say I'm the cpu how can I derive the core algorithm?

       take a[0] what is its relationship with missing integer?
       we know a[0] = 4
       an element is missing:
       (a[0] - 1) ∉ a.

       take a[1] there exist (a[1] - 1)  = 0
       take a[3] there exists (a[3] - 1) = 4
       take a[0] there exists (a[0] - 3) = 3 no so, 3 is missing integer.
       we can Ignore a[x] = 0 since our domain is positive integers.

       (a[x] - 1) ∉ a <==> a[x] - 1 is the missing element, where 0 <= x <= n.

       is there a another approach?
       A set `A` is a subset of a set S if every element of `A` is also an element of `S`.

       let S = {0, 1,...,n} be the complete set and A be the set of input elements.
       S ⊂ ℤ^+.
       |S| = n + 1.
       |A| = |S| - 1 = (n + 1) - 1 = n.
       A ⊂ S (subset)
       |S \ A| = 1 (means exactly one element of S is not present in A).

       let M denote the set of the missing element:
       |M| = 1
       M ⊈ A
       M ⊆ S
       M = S \ A
       M ∩ A = ∅ (M and A have no common elements.)

       we know the difference is S \ A = M
       M := total(S) - total(A)

       so if A = {1, 4, 3, 0}, n = 4
             S = {0, 1, 2, 3, 4}, n + 1

        total(S) = 0 + 1 + 2 + 3 + 4 = 10
        total(A) = 1 + 4 + 3 + 0     = 8

        M = 10 - 8 = 2

    8. Why would my solution work?
      |S| = n + 1.
      |A| = |S| - 1 = (n + 1) - 1 = n.
      there is exactly one element in S that accounts for the difference.
      and
      M = S \ A
      If two sets are disjoint, their sums satisfy:
      x∈A∪B x = Σ x∈A + Σ x∈B

    (note): for my future The important lesson from 010 is that deriving a mathematical model isn't enough.
            You also need to investigate the properties and identities that follow from it.
*/

  if(n == 0 || a == nullptr)
    return 0;

  usize total_s = 0;
  usize total_a = 0;

  for(usize i = 0; i < n; i++)
  {
    total_s += i;
    total_a += a[i];
  }

  /* instead of doing i <= n which could go out of bound for a[i] do last addition outside of loop */
  total_s += n;

  return total_s - total_a;
}
