#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PosetZetaPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PosetZetaPlan.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class PosetZetaPlan {
    using I=std::size_t;
    using U=std::uint64_t;
    std::vector<std::vector<U>> later_;

    template<class Visit>
    void for_each_successor(I i,Visit&& visit) const {
        for(I k=0;k<later_[i].size();++k)
            for(auto w=later_[i][k];w;w&=w-1) visit(64*k+std::countr_zero(w));
    }

    template<class T>
    std::vector<T> copy(std::span<const T> f) const {
        if(f.size()!=later_.size()) throw std::invalid_argument("poset value table length mismatch");
        return {f.begin(),f.end()};
    }

public:
    // Input is topologically numbered; edges i -> j require i < j.
    explicit PosetZetaPlan(const std::vector<std::vector<I>>& edges)
        : later_(edges.size(),std::vector<U>(edges.size()/64+(edges.size()%64!=0))) {
        const auto n=edges.size();
        for(auto i=n;i-- >0;) for(auto j:edges[i]) {
            if(j<=i || j>=n) throw std::invalid_argument("poset edges must be topologically ordered");
            later_[i][j/64]|=U{1}<<(j%64);
            for(I k=0;k<later_[i].size();++k) later_[i][k]|=later_[j][k];
        }
    }

    bool less(I i,I j) const {
        if(i>=later_.size() || j>=later_.size()) throw std::out_of_range("poset element index");
        return ((later_[i][j/64]>>(j%64))&1)!=0;
    }

    template<class T>
    std::vector<T> lower_zeta(std::span<const T> f) const {
        auto out=copy(f);
        for(I i=0;i<out.size();++i)
            for_each_successor(i,[&](I j){ out[j]=out[j]+f[i]; });
        return out;
    }

    template<class T>
    std::vector<T> lower_mobius(std::span<const T> f) const {
        auto out=copy(f);
        for(I i=0;i<out.size();++i)
            for_each_successor(i,[&](I j){ out[j]=out[j]-out[i]; });
        return out;
    }

    template<class T>
    std::vector<T> upper_zeta(std::span<const T> f) const {
        auto out=copy(f);
        for(I i=0;i<out.size();++i)
            for_each_successor(i,[&](I j){ out[i]=out[i]+f[j]; });
        return out;
    }

    template<class T>
    std::vector<T> upper_mobius(std::span<const T> f) const {
        auto out=copy(f);
        for(auto i=out.size();i-- >0;)
            for_each_successor(i,[&](I j){ out[i]=out[i]-out[j]; });
        return out;
    }
};
}  // namespace eez::daily
