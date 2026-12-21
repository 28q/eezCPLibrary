#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AffineXorWeightDistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AffineXorWeightDistribution.hpp.html
#include <array>
#include <bit>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace xor_weight_detail {

using U=std::uint64_t;
using I=std::int64_t;

// Arithmetic modulo 2^128 for signed 64-by-32-bit products.
struct Sum {
    U lo=0,hi=0;
    void add_product(I a,I b) noexcept {
        const U x=static_cast<U>(a<0?-a:a),y=static_cast<U>(b<0?-b:b);
        const U p0=(x&0xffffffffULL)*y,p1=(x>>32)*y;
        const U low=p0+(p1<<32),high=(p1>>32)+(low<p0);
        if ((a<0)==(b<0)) {
            const U next=lo+low;
            hi+=high+(next<lo);
            lo=next;
        } else {
            hi-=high+(lo<low);
            lo-=low;
        }
    }
    U divided(unsigned shift) const noexcept {
        return shift?(lo>>shift)|(hi<<(64-shift)):lo;
    }
};

template<class Callback>
void gray(std::span<const U> basis,U x,Callback visit) {
    visit(x);
    for (U i=1;i<(U{1}<<basis.size());++i) {
        x^=basis[std::countr_zero(i)];
        visit(x);
    }
}

} // namespace xor_weight_detail

// Result[k] counts distinct vectors of weight k in offset XOR span(generators).
inline std::vector<std::uint64_t> affine_xor_weight_distribution(
        unsigned width,std::span<const std::uint64_t> generators,
        std::uint64_t offset=0,unsigned max_enumeration_bits=22) {
    using namespace xor_weight_detail;
    if (width>64||(width<64&&(offset>>width))) throw std::invalid_argument("XOR weight width");
    std::array<U,64> pivots{};
    std::vector<U> basis;
    for (auto x:generators) {
        if (width<64&&(x>>width)) throw std::invalid_argument("XOR generator does not fit");
        while (x) {
            const auto i=std::bit_width(x)-1;
            if (pivots[i]) x^=pivots[i];
            else { pivots[i]=x;basis.push_back(x);break; }
        }
    }
    const auto rank=static_cast<unsigned>(basis.size()),codim=width-rank;
    if ((rank<codim?rank:codim)>max_enumeration_bits)
        throw std::length_error("XOR weight enumeration budget");
    std::vector<U> result(width+1);
    if (rank<=codim) {
        gray(basis,offset,[&](U x){++result[std::popcount(x)];});
        return result;
    }

    std::vector<U> dual;
    for (unsigned i=0;i<width;++i) if (!pivots[i]) {
        U x=U{1}<<i;
        for (unsigned j=0;j<width;++j)
            if (pivots[j]&&std::popcount(pivots[j]&x)%2) x^=U{1}<<j;
        dual.push_back(x);
    }
    std::array<I,65> signed_counts{},row{};
    gray(dual,0,[&](U x){
        signed_counts[std::popcount(x)]+=std::popcount(x&offset)%2?-1:1;
    });
    // row[j] = [z^j](1-z)^i (1+z)^(width-i) for the current dual weight i.
    row[0]=1;
    for (unsigned i=1;i<=width;++i)
        for (unsigned j=i;j>0;--j) row[j]+=row[j-1];
    std::array<Sum,65> sums{};
    for (unsigned i=0;i<=width;++i) {
        if (signed_counts[i])
            for (unsigned j=0;j<=width;++j) sums[j].add_product(row[j],signed_counts[i]);
        if (i==width) break;
        auto previous=row[0];
        for (unsigned j=1;j<=width;++j) {
            const auto old=row[j];
            row[j]=row[j]-previous-row[j-1];
            previous=old;
        }
    }
    for (unsigned j=0;j<=width;++j) result[j]=sums[j].divided(codim);
    return result;
}

} // namespace eez::daily
