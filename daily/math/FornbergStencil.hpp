#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FornbergStencil.hpp
// https://28q.github.io/eezCPLibrary/daily/math/FornbergStencil.hpp.html
#include <algorithm>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Derivative weights of the interpolating polynomial at a fixed point on distinct nodes.
template<class Field>
class FornbergStencil {
    std::vector<std::vector<Field>> weights_;

    static void check_finite(const Field& x) {
        if constexpr (std::floating_point<Field>)
            if (!std::isfinite(x)) throw std::overflow_error("finite-difference weight or gap overflow");
    }

public:
    FornbergStencil(std::span<const Field> nodes,Field point,std::size_t order) {
        const auto n=nodes.size();
        if (!n||order>=n) throw std::invalid_argument("finite-difference stencil order");
        if constexpr (std::floating_point<Field>) {
            if (!std::isfinite(point)||std::any_of(nodes.begin(),nodes.end(),[](Field x){return !std::isfinite(x);}))
                throw std::invalid_argument("nonfinite stencil node");
        }
        weights_.assign(order+1,std::vector<Field>(n));
        weights_[0][0]=Field{1};
        Field previous=nodes[0]-point;
        check_finite(previous);
        for (std::size_t i=1;i<n;++i) {
            const Field shift=nodes[i]-point;
            check_finite(shift);
            Field ratio{1};
            const auto top=std::min(i,order);
            for (std::size_t j=0;j<i;++j) {
                const Field gap=nodes[i]-nodes[j];
                if (gap==Field{}) throw std::invalid_argument("repeated stencil node");
                check_finite(gap);
                if (j+1<i) ratio=ratio*((nodes[i-1]-nodes[j])/gap);
                else {
                    // Build the new column from the old last column before overwriting it.
                    for (std::size_t k=top;k>0;--k)
                        weights_[k][i]=ratio*(Field(k)*weights_[k-1][j]-previous*weights_[k][j])/gap;
                    weights_[0][i]=ratio*((Field{}-previous)*weights_[0][j])/gap;
                }
                for (std::size_t k=top;k>0;--k)
                    weights_[k][j]=(shift*weights_[k][j]-Field(k)*weights_[k-1][j])/gap;
                weights_[0][j]=shift*weights_[0][j]/gap;
            }
            previous=shift;
        }
        if constexpr (std::floating_point<Field>)
            for (const auto& row:weights_) for (const auto& x:row) check_finite(x);
    }

    std::size_t size() const noexcept { return weights_.front().size(); }
    std::size_t max_order() const noexcept { return weights_.size()-1; }

    std::span<const Field> weights(std::size_t derivative) const {
        if (derivative>max_order()) throw std::out_of_range("finite-difference order outside stencil");
        return weights_[derivative];
    }

    Field apply(std::span<const Field> samples,std::size_t derivative) const {
        if (samples.size()!=size()) throw std::invalid_argument("finite-difference sample count");
        const auto w=weights(derivative);
        Field result{};
        for (std::size_t i=0;i<size();++i) result=result+w[i]*samples[i];
        return result;
    }
};

} // namespace eez::daily
