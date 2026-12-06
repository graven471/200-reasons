#include "solution.h"

void reverse(usize* a, usize n)
{
  /*
     1. what am I trying to acheive ?
      Given a sequence:
              I: (0,1,...,n - 1) -> [USIZE_MIN,USIZE_MAX] ∩ ℤ
      I want
              I: (n - 1,n - 2,...,0) -> [USIZE_MIN,USIZE_MAX] ∩ ℤ

      example:
      given:
             a  = [1, 2, 3, 4, 5], n = 5
      I want:
             a' = [5, 4, 3, 2, 1], n = 5

    2. What Information do I have ?
    `a`: input sequence.
    `n`: len of the input sequence.

    3. What constraints must be satisfied ?
    - No dynamic allocation
    - No temporary array
    - O(1) auxiliary space
    - `a` can be null
    - `n` can be zero

    4. What invaraints must hold ?
    - `n` must not be modified
    - no out of bounds access

    5. What known problems resemble this problem?
    I have done a problem where I had to reverse the subarray in a given sequence
    this problem resembles that.

    6. Can I reduce it to a smaller problem?
      This problem is already small.

   7. Can I sketch a solution ?
    let I be the sequence of length n : I = {0,1,...,n-1}
    a(i) : element of sequence I at index i, where 0 <= i < n
    let temp := a(j)

    when n = 0:
      we don't have to do anything

    when n = 1:
    a(j) <- a(j) <==> a(j), by def. of Indentity

    when n > 1:
    Initialization:
    k <- 0
    y <- (n - 1)
    temp <- a(k)

    Maintenance:
    k < y  ->
            a(k) <- a(y)
            a(y) <- temp
            k    <- k + 1
            y    <- y - 1
            temp <- a(k)    ----------- (1)

    termination:
     k >= y
     k = y: indices meet at the middle element (odd n).
     k > y: the indices cross each other (even n).

     Postcondition:
     ∀i ∈ I : a_after(n - 1 - i) = a_before(i)
*/

  if(n == 0 || n == 1 || a == nullptr)
    return;

  usize k    = 0;
  usize temp = a[k];
  usize y    = (n - 1);

  while(k < y)
  {
    a[k] = a[y];
    a[y] = temp;
    k    = k + 1;  // I know can use k++ or k += 1
    y    = y - 1;
    temp = a[k];
  }
}
