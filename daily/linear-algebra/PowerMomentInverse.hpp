#pragma once
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Inverts m[k]=sum_i w[i]*node[i]^k (0<=k<n) for a fixed list of distinct nodes.
template<class Field>
class PowerMomentInverse {
    std::vector<Field> nodes_,annihilator_{Field{1}},inverse_slope_;

public:
    explicit PowerMomentInverse(std::span<const Field> nodes)
        :nodes_(nodes.begin(),nodes.end()),inverse_slope_(nodes.size()) {
        const auto n=nodes_.size();
        if (!n) return;
        std::vector<Field> slope(n,Field{1});
        for (std::size_t i=0;i<n;++i) {
            annihilator_.push_back(Field{});
            for (std::size_t j=i+1;j>0;--j)
                annihilator_[j]=annihilator_[j-1]-nodes_[i]*annihilator_[j];
            annihilator_[0]=Field{}-nodes_[i]*annihilator_[0];
            for (std::size_t j=0;j<i;++j) {
                const Field gap=nodes_[i]-nodes_[j];
                if (gap==Field{}) throw std::invalid_argument("repeated power-moment node");
                slope[i]=slope[i]*gap;
                slope[j]=slope[j]*(Field{}-gap);
            }
        }
        Field product{1};
        for (std::size_t i=0;i<n;++i) {
            inverse_slope_[i]=product;
            product=product*slope[i];
        }
        product=Field{1}/product;
        for (std::size_t i=n;i>0;--i) {
            inverse_slope_[i-1]=inverse_slope_[i-1]*product;
            product=product*slope[i-1];
        }
    }

    std::size_t size() const { return nodes_.size(); }

    // Coefficients in increasing degree of product_i (X-node[i]).
    const std::vector<Field>& annihilator() const { return annihilator_; }

    std::vector<Field> solve(std::span<const Field> moments) const {
        const auto n=size();
        if (moments.size()!=n) throw std::invalid_argument("number of power moments");
        // Evaluate the moment functional applied to P(X)/(X-node[i]).
        std::vector<Field> dual(n),weights(n);
        for (std::size_t e=0;e<n;++e)
            for (std::size_t k=0;k<n-e;++k)
                dual[e]=dual[e]+moments[k]*annihilator_[k+e+1];
        for (std::size_t i=0;i<n;++i) {
            Field sum{};
            for (std::size_t e=n;e>0;--e) sum=sum*nodes_[i]+dual[e-1];
            weights[i]=sum*inverse_slope_[i];
        }
        return weights;
    }
};

} // namespace eez::daily
