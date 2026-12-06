#include "solution.h"


bool minmax(const usize* a, usize n, usize* min, usize* max)
{
  /*
    1. what exactly am I trying to acheive ?
    Given a sequence `a` I have to find minimum and maximum elements values not their indices.

    e.g. if I have sequence A (1, 2, 3, 5, 6)
    I'm expecting max = 6, min = 1

    2. What Information do I have ?
    I know:
    `a`: input array
    `n`: len of the input array
    `min`: location to put min value
    `max`: location to put max value

    3. What Information is missing ?
    I do not know where is the min and max elements in input array.

    4. What constraints must be satisfied ?
    - No dynamic allocation
    - No temporary array
    - O(1) auxiliary space
    - `a` can be null
    - `n` can be zero

    5. What invariants must hold ?
    - Input array must be be modified
    - no out of bounds access
    - n must not be modified

    6. What known problems resemble this problem ?
     I have done a filtering problem where I had to find some target byte in a sequence
     this problem is also conceptually same.

    7. Can I reduce it to a smaller problem ?
     First we can just try to find either max or min.

    8. Can I derive a solution ?

     a : (0, 1, 2, 3,..., n - 1) -> [USIZE_MIN,USIZE_MAX] ∩ ℤ
     a(i) : element of sequence a at index i, where 0 <= i < n

     when n = 0:
     no max or min exists in sequence a.

    when n >= 1:
    ∃i ∈ I : max = a(i)
    ∀j ∈ I : max >= a(j)

    ∃i ∈ I : min = a(i)
    ∀j ∈ I : min <= a(j)

    so according to this we can derive a property

    curr_max = a(i)
    if ∃j ∈ I : a(j) > curr_max ==> curr_max <- a(j)

    curr_min = a(j)
    if ∃j ∈ I : a(j) < curr_min ==> curr_min <- a(j)

    how will I examine the sequence to find this ?

    let x = [y, n), where: y := 0
    let curr_min = a(0), current_max = a(0)
    while y < n:
    if a(y) > curr_max ==> curr_max <- a(y)
    if a(y) < curr_min ==> curr_min <- a(y)
    y <- y + 1
   */

  // pre condition:
  if(a == nullptr || n == 0 || max == nullptr || min == nullptr)
    return false;

  *max = a[0];
  *min = a[0];

  // [1, n)
  for(usize i = 1; i < n; ++i)
  {
    if(a[i] > *max)
    {
      *max = a[i];
      continue;
    }
    if(a[i] < *min)
      *min = a[i];
  }

  return true;
}
