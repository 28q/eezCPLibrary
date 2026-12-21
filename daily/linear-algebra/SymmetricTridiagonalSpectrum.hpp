#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class SymmetricTridiagonalSpectrum {
    std::vector<long double> diag_,off_;
    long double scale_=0;

    std::size_t count_scaled(long double x) const {
        constexpr auto tiny=4*std::numeric_limits<long double>::min();
        std::size_t count=0;
        long double pivot=1;
        for(std::size_t i=0;i<diag_.size();++i) {
            auto d=diag_[i]-x;
            if(i) d-=(off_[i-1]/pivot)*off_[i-1];
            if(std::abs(d)<tiny) d=d>0?tiny:-tiny;
            count+=d<0;
            pivot=d;
        }
        return count;
    }

public:
    SymmetricTridiagonalSpectrum(std::vector<long double> diagonal,std::vector<long double> off_diagonal)
        : diag_(std::move(diagonal)),off_(std::move(off_diagonal)) {
        if(off_.size()!=(diag_.empty()?0:diag_.size()-1))
            throw std::invalid_argument("tridiagonal spectrum shape mismatch");
        for(auto v:diag_) {
            if(!std::isfinite(v)) throw std::invalid_argument("nonfinite tridiagonal diagonal");
            scale_=std::max(scale_,std::abs(v));
        }
        for(auto v:off_) {
            if(!std::isfinite(v)) throw std::invalid_argument("nonfinite tridiagonal off-diagonal");
            scale_=std::max(scale_,std::abs(v));
        }
        if(scale_) {
            for(auto& v:diag_) v/=scale_;
            for(auto& v:off_) v/=scale_;
        }
    }

    std::size_t size() const { return diag_.size(); }

    std::size_t count_at_most(long double x) const {
        if(std::isnan(x)) throw std::invalid_argument("NaN eigenvalue threshold");
        if(!scale_) return x>=0?size():0;
        const auto t=x/scale_;
        if(t<=-4) return 0;
        if(t>=4) return size();
        return count_scaled(t);
    }

    long double eigenvalue(std::size_t k,
        long double tolerance=64*std::numeric_limits<long double>::epsilon()) const {
        if(k>=size()) throw std::out_of_range("eigenvalue index");
        if(!(tolerance>0 && tolerance<1)) throw std::invalid_argument("invalid eigenvalue tolerance");
        if(!scale_) return 0;
        long double l=-4,r=4;
        while(r-l>tolerance) {
            const auto mid=std::midpoint(l,r);
            if(mid==l || mid==r) break;
            if(count_scaled(mid)>k) r=mid;
            else l=mid;
        }
        const auto x=std::midpoint(l,r)*scale_;
        if(!std::isfinite(x)) throw std::overflow_error("tridiagonal eigenvalue overflows");
        return x;
    }
};

}  // namespace eez::daily
