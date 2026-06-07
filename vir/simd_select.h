#ifndef VIR_SIMD_SELECT_H_
#define VIR_SIMD_SELECT_H_

#include "simd.h"

namespace vir::stdx
{
  
//Primary overload
template <typename T, typename Abi>
[[nodiscard]] constexpr simd<T, Abi> 
select(const simd_mask<T, Abi>& mask, const simd<T, Abi>& a, const simd<T, Abi>& b)
{

  auto result = b;
  where(mask, result) = a;


  return result;
}

//Scalar overload
template <typename T>
[[nodiscard]] constexpr T
select(bool mask, const T&  a, const T& b) noexcept(noexcept(mask ? a : b))
{

  return mask ? a : b;
}

// mask SIMD a Scalar b

template <typename T, typename Abi>
[[nodiscard]] constexpr simd<T, Abi>
select(const simd_mask<T, Abi>& mask, const simd<T, Abi>& a, const T& b_scalar) noexcept
{

  return select(mask, a, simd<T, Abi>(b_scalar));
}

// mask Scalar a SIMD b
template <typename T, typename Abi>
[[nodiscard]] constexpr simd<T, Abi>
select(const simd_mask<T, Abi>& mask,const T& a_scalar, const simd<T, Abi>& b ) noexcept
{
return select(mask, simd<T, Abi>(a_scalar), b);
}

// mask with scalar a and scalar b

template <typename T, typename Abi>
[[nodiscard]] constexpr simd<T, Abi>
select(const simd_mask<T, Abi>& mask, const T& a_scalar, const T& b_scalar) noexcept
{
  return select(mask, simd<T, Abi>(a_scalar), simd<T, Abi>(b_scalar));
}

}
#endif  // VIR_SIMD_SELECT_H