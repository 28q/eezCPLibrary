#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StaticRangeXorBasis.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticRangeXorBasis.hpp.html
#include <array>
#include <bit>
#include <concepts>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Position-prioritized elimination; every suffix of an indexed prefix
// keeps a spanning basis by discarding pivots earlier than its left end.
template<std::unsigned_integral UInt>
requires (!std::same_as<UInt,bool>)
class StaticRangeXorBasis {
    static constexpr int B=std::numeric_limits<UInt>::digits;
    struct State {
        std::array<UInt,B> v{};
        std::array<std::size_t,B> pos{};
        void insert(UInt x,std::size_t i) {
            while (x) {
                int j=std::bit_width(x)-1;
                if (!v[j]) { v[j]=x; pos[j]=i; return; }
                if (pos[j]<i) { std::swap(v[j],x); std::swap(pos[j],i); }
                x^=v[j];
            }
        }
    };
public:
    class Basis {
        friend class StaticRangeXorBasis;
        std::array<UInt,B> v_{};
    public:
        int rank() const {
            int k=0;
            for (UInt v:v_) k+=(v!=0);
            return k;
        }
        bool contains(UInt x) const {
            while (x) {
                int j=std::bit_width(x)-1;
                if (!v_[j]) return false;
                x^=v_[j];
            }
            return true;
        }
        UInt maximum(UInt seed=0) const {
            for (int j=B-1;j>=0;--j)
                if ((seed^v_[j])>seed) seed^=v_[j];
            return seed;
        }
        UInt minimum(UInt seed=0) const {
            for (int j=B-1;j>=0;--j)
                if ((seed^v_[j])<seed) seed^=v_[j];
            return seed;
        }
    };

    explicit StaticRangeXorBasis(std::vector<UInt> data,std::size_t stride=16)
        :a_(std::move(data)),stride_(stride) {
        if (!stride_) throw std::invalid_argument("StaticRangeXorBasis stride");
        checkpoints_.reserve(a_.size()/stride_+1);
        checkpoints_.emplace_back();
        State state;
        for (std::size_t i=0;i<a_.size();++i) {
            state.insert(a_[i],i);
            if ((i+1)%stride_==0) checkpoints_.push_back(state);
        }
    }
    Basis query(std::size_t l,std::size_t r) const {
        if (l>r || r>a_.size()) throw std::out_of_range("StaticRangeXorBasis range");
        if (l==r) return {};
        auto k=r/stride_;
        auto state=checkpoints_[k];
        for (std::size_t i=k*stride_;i<r;++i) state.insert(a_[i],i);
        Basis result;
        for (int j=0;j<B;++j)
            if (state.pos[j]>=l) result.v_[j]=state.v[j];
        return result;
    }
private:
    std::vector<UInt> a_;
    std::size_t stride_;
    std::vector<State> checkpoints_;
};

} // namespace eez::daily
