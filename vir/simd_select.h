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





}

#endif  // VIR_SIMD_SELECT_H