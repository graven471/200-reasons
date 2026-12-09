#include "solution.h"

bool is_sorted(const usize* a, usize n)
{
  /*
      1. What exactly am I trying to acheive ?
       Given a sequence `a` of length `n`. determine whether its elements are arranged
       in nondecreasing order.

       e.g.
       (1, 2, 3, 4, 5)         result = true
       (1, 2, 2, 3, 5)         result = true
       (7, 7, 7, 7)            result = true

       (1, 3, 2, 4, 5)         result = false
       (5, 4, 3, 2, 1)         result = false
       (7)                     result = true
       ()                      result = true

       Requirements:
       - Return true if the sequence is sorted.
       - Return false otherwise.
       - Duplicates values are permitted.
       - Do not modify the input sequence.

    2. What information do I have ?
      - `a`: input sequence.
      - `n`: length of the input sequence.

    3. What Information am I missing ?
      I do not know is input sequence is sorted or not.

    4. What known problem resemble this problem ?
       I have done a merge_sorted problem before this problem is not identical but
       I can derive few information of sorting and all here.

    5. Can I derive a solution using mathematical model ?

        let I be the sequence of length n such that:
        I = {0,1,...,n-1} -> [USIZE_MIN,USIZE_MAX] ∩ ℤ

        a(i) : element of the sequence I at index i, where 0 <= i < n

        what I want is that:
        a(0) <= a(1) <= ... <= a(n - 1) by def. of non-decreasing order

        let a(i) = x, let (a + 1) = y, let (a + 2) = z
        x <= y ∧ y <= z ==> x <= z by def. of Transitivity

        ⊛ := {<, <=, >, >=, ==}
        cmp ℤ x ℤ x ⊛ --> {true, false}
        cmp(x, y, op) := x op y, where x, y ∈ ℤ, op ∈ ⊛

        conceptually I want:
         a == NULL ==> return false
         n == 0    ==> return true

        i := 0

        while (i < (n - 1)):
           if cmp(a(i), a(i + 1), >):
             return false
        i++

        return true

        postcondition:
        ∀i ∈ I : a(i) <= a(i + 1), where (i + 1) < n
*/

  if(a == nullptr)
    return false;

  if(n == 0)
    return true;

  usize curr = 0;

  while(curr < (n - 1))
  {
    if(a[curr] > a[curr + 1])
      return false;
    curr++;
  }

  return true;
}
