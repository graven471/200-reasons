#include "solution.h"

usize intersection(const usize* a, usize n, const usize* b, usize m, usize* out)
{
  /*
   1. What exactly am I trying to acheive?
      Given two sorted arrays, find their intersection and write the resulting
      elements into an output array. Return number of elements in the intersection.

      Examples:
      sequence a                      sequence b                      output               return
      (1, 2, 3)                         (2, 3, 4)                       (2, 3)               2
      (1, 2)                            (3, 4)                          ()                   0
      (1, 2, 3)                         (1, 2, 3)                       (1, 2, 3)            3
      (1, 2, 2, 3)                      (2, 2, 2, 4)                    (2, 2)               2
      (0, 1, 2)                         (0, 2)                          (0, 2)               2
      ()                                (1, 2)                           ()                  0
      ()                                ()                               ()                  0

  2. What are the constraints?
     - Both input sequences are sorted in non-decreasing order.
     - Their lengths may differ.
     - Duplicate elements are allowed.
     - Preserve common elements with their shared multiplicity.
     - The output must be sorted.
     - Do not modify either input sequence.
     - The caller provides sufficient output storage that does not overlap either input.
     - Use O(1) auxiliary space, excluding the provided output array.
     - Return the number of elements written to out.

    2. What Information do I have?
     - `a`: first sequence.
     - `n`: length of the first sequence.
     - `b`: second sequence.
     - `m`: length of the second sequence.
     - `out`: address of the output sequence.

    3. What Information is missing?
     - `p`: length of the output sequence.

     4. What can I derive logically?
        assuming n and m > 0 and there exists k common elements
        then we can say n' = (n - k) and m' = (m - k)

        let a = (a_0,a_1...a_n-1) be the sequence of length n.
        let b = (b_0,b_1,...b_m-1) be the sequence of length m.

        by def. we also know:
        a(i - 1) <= a(i), 0 < i < n.
        b(i - 1) <= b(i), 0 < i < m.

        a(i) = a_i, 0 <= i < n
        b(i) = b_i, 0 <= i < m

        I_a = [0, n)
        I_b = [0, m)

        P(x, y) <==> a(x) = b(y)
        where:
        (x, y) ∈ I_a x I_b

        ∃(x, y) ∈ I_a x I_b : P(x, y) ------- (1)

        we can derive one more thing since both sequence is sorted.
        if a(x) < b(y) then we can say a(x) must not exists in b(y) further.

    5. What possible solution exists?
       let x be the curr index of a(i)
       let y be the curr index of b(i)

       while x < n && y < m:
        a[x] = b[y] ->
          out[k++] = a[x]
          x <- x + 1
          y <- y + 1

      a[x] != b[y] ->
        a[x] < b[y] ? x++ : y++

    (note): for future "Eliminating impossible candidates through mathematical reasoning is the transferable technique here. Remember it for future problems."

    why would my solution work?
     (1) we are doing search space elimination a[x] != b[y] so it can skip redundant elements.
     (2) the elements which matters we are constructing our out sequence and advancing indices.
     (3) why? a[x] < b[y] ? x++ : y++ because both sequence is sorted and this is a fundamental property.
     (4) how are we avoiding duplicates in out? because both indices are incrementing so consider this
     a = (1, 2, 2, 3) b = (1, 2, 3, 5) our out currently has (1) then (1, 2) but at this point b(y) = 3
     a(x) = 2 so we don't copy anything and we inc x since a(x) is smaller.
*/

  if(a == nullptr || b == nullptr)
    return 0;

  usize x = 0, y = 0, k = 0;

  while(x < n && y < m)
  {
    /* this is called search-space elimination */
    if(a[x] != b[y])
    {
      a[x] < b[y] ? x++ : y++;
      continue;
    }

    out[k++] = a[x];
    x        = x + 1;
    y        = y + 1;
  }

  return k;
}
