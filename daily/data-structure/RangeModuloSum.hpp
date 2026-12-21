#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeModuloSum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModuloSum.hpp.html
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace eez::daily {

// Nonnegative unsigned cells and positive divisors. Sum is computed
// in the chosen unsigned accumulator's modular arithmetic.
template<std::unsigned_integral UInt=std::uint64_t,std::unsigned_integral Sum=std::uint64_t>
requires (!std::same_as<UInt,bool> && !std::same_as<Sum,bool> &&
          std::numeric_limits<Sum>::digits>=std::numeric_limits<UInt>::digits)
class RangeModuloSum {
    struct Node { UInt max{}; Sum sum{}; };
    std::size_t n_,base_=1;
    std::vector<Node> tree_;
    void pull(std::size_t p) {
        const auto& a=tree_[p*2]; const auto& b=tree_[p*2+1];
        tree_[p]={std::max(a.max,b.max),static_cast<Sum>(a.sum+b.sum)};
    }
    void reduce(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,UInt d) {
        if (r<=a || b<=l || tree_[p].max<d) return;
        if (b-a==1) {
            auto v=static_cast<UInt>(tree_[p].max%d);
            tree_[p]={v,v};
            return;
        }
        auto m=(a+b)/2;
        reduce(p*2,a,m,l,r,d);
        reduce(p*2+1,m,b,l,r,d);
        pull(p);
    }
    void check(std::size_t l,std::size_t r) const {
        if (l>r || r>n_) throw std::out_of_range("RangeModuloSum range");
    }
public:
    explicit RangeModuloSum(std::span<const UInt> a):n_(a.size()) {
        while (base_<n_) {
            if (base_>std::numeric_limits<std::size_t>::max()/2)
                throw std::length_error("RangeModuloSum capacity");
            base_*=2;
        }
        if (base_>tree_.max_size()/2) throw std::length_error("RangeModuloSum capacity");
        tree_.resize(base_*2);
        for (std::size_t i=0;i<n_;++i) tree_[base_+i]={a[i],a[i]};
        for (auto i=base_;--i;) pull(i);
    }
    void set(std::size_t i,UInt v) {
        if (i>=n_) throw std::out_of_range("RangeModuloSum index");
        auto p=base_+i;
        tree_[p]={v,v};
        while ((p/=2)!=0) pull(p);
    }
    void modulo(std::size_t l,std::size_t r,UInt d) {
        check(l,r);
        if (!d) throw std::invalid_argument("RangeModuloSum divisor");
        if (l<r) reduce(1,0,base_,l,r,d);
    }
    Sum sum(std::size_t l,std::size_t r) const {
        check(l,r);
        Sum result=0;
        for (l+=base_,r+=base_;l<r;l/=2,r/=2) {
            if (l%2) result+=tree_[l++].sum;
            if (r%2) result+=tree_[--r].sum;
        }
        return result;
    }
};

} // namespace eez::daily
