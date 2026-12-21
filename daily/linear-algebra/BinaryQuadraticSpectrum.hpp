#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/BinaryQuadraticSpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/BinaryQuadraticSpectrum.hpp.html
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct BinaryQuadraticBias {
    int sign;       // 0, +1, or -1
    unsigned exponent;
};
struct BinaryQuadraticCount { std::uint64_t value=0;bool two_to_64=false; };

// q(x) = constant + linear*x + sum_{i<j} upper[i][j]*x_i*x_j over F2.
class BinaryQuadraticSpectrum {
    using U=std::uint64_t;
    struct Step { U first,second,a,b; };
    unsigned n_=0;
    U all_=0,remaining_=0,linear_;
    bool constant_;
    std::vector<Step> steps_;

public:
    explicit BinaryQuadraticSpectrum(std::span<const U> upper,U linear=0,bool constant=false)
        : linear_(linear),constant_(constant) {
        if(upper.size()>64) throw std::invalid_argument("quadratic form dimension exceeds 64");
        n_=static_cast<unsigned>(upper.size());
        all_=n_==64?~U{0}:(U{1}<<n_)-1;
        remaining_=all_;
        if(linear_&~all_) throw std::invalid_argument("quadratic linear mask outside dimension");
        std::array<U,64> adj{};
        for(unsigned i=0;i<n_;++i) {
            const auto bit=U{1}<<i;
            if(upper[i]&(~all_|bit|(bit-1))) throw std::invalid_argument("quadratic row not upper triangular");
            adj[i]|=upper[i];
            for(auto b=upper[i];b;b&=b-1) adj[std::countr_zero(b)]|=bit;
        }
        while(remaining_) {
            auto p=remaining_;
            while(p && !(adj[std::countr_zero(p)]&remaining_)) p&=p-1;
            if(!p) break;
            const auto i=std::countr_zero(p),j=std::countr_zero(adj[i]&remaining_);
            const U x=U{1}<<i,y=U{1}<<j;
            remaining_^=x|y;
            const auto a=adj[i]&remaining_,b=adj[j]&remaining_;
            steps_.push_back({x,y,a,b});
            for(auto r=remaining_;r;r&=r-1) {
                const auto k=std::countr_zero(r);
                const auto bit=U{1}<<k;
                if(a&bit) adj[k]^=b&~bit;
                if(b&bit) adj[k]^=a&~bit;
            }
        }
    }

    BinaryQuadraticBias walsh(std::uint64_t frequency=0) const {
        if(frequency&~all_) throw std::out_of_range("quadratic frequency mask outside dimension");
        auto l=linear_^frequency;
        bool c=constant_;
        for(const auto& s:steps_) {
            const bool a0=(l&s.first)!=0,b0=(l&s.second)!=0;
            c^=a0 && b0;
            l^=s.a&s.b;
            if(a0) l^=s.b;
            if(b0) l^=s.a;
        }
        if(l&remaining_) return {0,0};
        return {c?-1:1,n_-static_cast<unsigned>(steps_.size())};
    }

    // Result indexes 0 and 1 for q(x)+dot(frequency,x).
    std::array<BinaryQuadraticCount,2> counts(std::uint64_t frequency=0) const {
        const auto bias=walsh(frequency);
        std::array<BinaryQuadraticCount,2> out{};
        if(bias.sign && bias.exponent==n_) {
            out[bias.sign<0]=n_==64?BinaryQuadraticCount{0,true}:BinaryQuadraticCount{U{1}<<n_,false};
        } else {
            const auto half=U{1}<<(n_-1);
            const auto delta=bias.sign?U{1}<<(bias.exponent-1):0;
            out[0].value=bias.sign<0?half-delta:half+delta;
            out[1].value=bias.sign<0?half+delta:half-delta;
        }
        return out;
    }
};
}  // namespace eez::daily
