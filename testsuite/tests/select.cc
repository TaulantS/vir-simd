#include "bits/main.h"
#include <vir/simd_select.h>

template <typename V>
void test()
{
  using T = typename V::value_type;
  using M = typename V::mask_type;

  V a = {};
  V b = {};
  M mask = {};

  for (std::size_t i = 0; i < V::size(); ++i)
  {

    a[i] = T(10 + i);
    b[i] = T(100 + i);

    // Even positions become true
    mask[i] = (i % 2 == 0);
  }

  const V result = vir::stdx::select(mask, a, b);

  // mask, SIMD a, SIMD b
  for (std::size_t i = 0; i < V::size(); ++i)
  {
    COMPARE(result[i], mask[i] ? a[i] : b[i]);
  }

  // mask, SIMD a, scalar b
  {
    const T b_scalar = T(7);
    const V result = vir::stdx::select(mask, a, b_scalar);

    for (std::size_t i = 0; i < V::size(); ++i)
    {

      COMPARE(result[i], mask[i] ? a[i] : b_scalar);
    }
  }

  // mask, scalar a, SIMD b
  {
    const T a_scalar = T(7);
    const V result = vir::stdx::select(mask, a_scalar, b);

    for (std::size_t i = 0; i < V::size(); ++i)
    {

      COMPARE(result[i], mask[i] ? a_scalar : b[i]);
    }
  }

  // mask, scalar a, scalar b
  {
    const T a_scalar = T(1);
    const T b_scalar = T(0);
    const V result = vir::stdx::select(mask, a_scalar, b_scalar);

    for (std::size_t i = 0; i < V::size(); ++i)
    {

      COMPARE(result[i], mask[i] ? a_scalar : b_scalar);
    }
  }

  // Scalar
  COMPARE(vir::stdx::select(true, T(1), T(2)), T(1));
  COMPARE(vir::stdx::select(false, T(1), T(2)), T(2));
}