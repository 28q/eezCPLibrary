#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ModFPS.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/ModFPS.hpp.html
#include "FPS.hpp"
#include "../convolution/ArbitraryModConvolution.hpp"

namespace eez::daily {
// The same daily FPS interface, with arithmetic modulo a compile-time constant.
// Only multiplication is unconditional over composite moduli. Operations that
// divide by coefficients or indices require those elements to be units.
template<std::uint32_t M>
using ModFPS=FPS<ModInt<M>,convolution_any_mod<M>>;
} // namespace eez::daily
