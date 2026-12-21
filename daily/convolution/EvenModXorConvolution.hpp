#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/EvenModXorConvolution.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/EvenModXorConvolution.hpp.html
#include "WalshHadamard.hpp"

#include <bit>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace even_xor_detail {
// The low 128 bits suffice for the transform, including its exact final division.
struct Wide {
    using U=std::uint64_t;
    U lo=0,hi=0;
    friend Wide operator+(Wide a,Wide b) {
        const auto lo=a.lo+b.lo;
        return {lo,a.hi+b.hi+(lo<a.lo)};
    }
    friend Wide operator-(Wide a,Wide b) {
        return {a.lo-b.lo,a.hi-b.hi-(a.lo<b.lo)};
    }
    friend Wide operator*(Wide a,Wide b) {
        constexpr auto mask=U{0xffffffff};
        const auto ll=(a.lo&mask)*(b.lo&mask);
        const auto lh=(a.lo&mask)*(b.lo>>32);
        const auto hl=(a.lo>>32)*(b.lo&mask);
        const auto mid=(ll>>32)+(lh&mask)+(hl&mask);
        const auto carry=(a.lo>>32)*(b.lo>>32)+(lh>>32)+(hl>>32)+(mid>>32);
        return {a.lo*b.lo,carry+a.lo*b.hi+a.hi*b.lo};
    }
};
}  // namespace even_xor_detail

// XOR convolution modulo 2^bits for bits in [0,64]. bits=64 gives unsigned wrap.
inline std::vector<std::uint64_t> xor_convolution_power_of_two(
    std::span<const std::uint64_t> a,std::span<const std::uint64_t> b,unsigned bits=64) {
    using U=std::uint64_t;
    using W=even_xor_detail::Wide;
    static_assert(std::numeric_limits<std::size_t>::digits<=64);
    if(bits>64 || a.size()!=b.size() || (!a.empty() && !std::has_single_bit(a.size())))
        throw std::invalid_argument("invalid dyadic XOR convolution dimensions");
    std::vector<U> out(a.size());
    if(a.empty() || bits==0) return out;
    const auto shift=std::countr_zero(a.size());
    const auto mask=bits==64?~U{0}:(U{1}<<bits)-1;
    if(!shift) { out[0]=(a[0]*b[0])&mask; return out; }
    if(bits+shift<=64) {
        std::vector<U> x(a.begin(),a.end()), y(b.begin(),b.end());
        walsh_hadamard(x);
        walsh_hadamard(y);
        for(std::size_t i=0;i<x.size();++i) x[i]*=y[i];
        walsh_hadamard(x);
        for(std::size_t i=0;i<x.size();++i) out[i]=(x[i]>>shift)&mask;
        return out;
    }
    std::vector<W> x(a.size()),y(b.size());
    for(std::size_t i=0;i<a.size();++i) { x[i].lo=a[i]&mask; y[i].lo=b[i]&mask; }
    walsh_hadamard(x);
    walsh_hadamard(y);
    for(std::size_t i=0;i<x.size();++i) x[i]=x[i]*y[i];
    walsh_hadamard(x);
    for(std::size_t i=0;i<x.size();++i)
        out[i]=((x[i].lo>>shift)|(x[i].hi<<(64-shift)))&mask;
    return out;
}
}  // namespace eez::daily
