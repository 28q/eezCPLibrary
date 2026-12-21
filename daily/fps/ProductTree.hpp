#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ProductTree.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/ProductTree.hpp.html
#include "FPS.hpp"
#include <limits>

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

// Reverse differentiation of a balanced product tree. No polynomial division:
// zero factors, zero constants and non-coprime factors are all allowed.
class ProductTree {
    usize count,limit;
    std::vector<Series> tree;

    void build(usize node,usize l,usize r,std::span<const Series> input) {
        if (r-l==1) {
            const auto length=std::min(limit,std::max(usize(1),input[l].size()));
            tree[node]=input[l].pre(length);
            return;
        }
        const usize mid=l+(r-l)/2;
        build(node*2,l,mid,input);
        build(node*2+1,mid,r,input);
        tree[node]=tree[node*2]*tree[node*2+1];
        if (tree[node].size()>limit) tree[node].resize(limit);
    }
    void visit(usize node,usize l,usize r,const Series& weight,std::vector<Series>& out) const {
        if (r-l==1) {
            out[l]=weight.pre(tree[node].size());
            return;
        }
        const usize mid=l+(r-l)/2;
        const Series rev=weight.rev();
        auto pull=[&](usize child) {
            // grad[i] = sum_j weight[i+j] * sibling[j].
            const auto len=std::min(tree[child].size(),weight.size());
            auto z=rev.mul(tree[child^1],weight.size());
            return Series(z.rbegin(),z.rbegin()+len);
        };
        visit(node*2,l,mid,pull(node*2),out);
        visit(node*2+1,mid,r,pull(node*2+1),out);
    }
public:
    explicit ProductTree(std::span<const Series> factors,
                         usize precision=std::numeric_limits<usize>::max())
        : count(factors.size()),limit(precision) {
        if (count>tree.max_size()/4) throw std::length_error("product tree size");
        tree.resize(count ? count*4 : 2);
        if (count) build(1,0,count,factors);
        else if (limit) tree[1]={1};
    }
    const Series& product() const { return tree[1]; }

    // The i-th row is the derivative w.r.t. the stored coefficients of factor i.
    std::vector<Series> pullback(const Series& reward) const {
        std::vector<Series> result(count);
        if (count) visit(1,0,count,reward.pre(std::min(product().size(),reward.size())),result);
        return result;
    }
    Series except_coefficient(usize k) const {
        Series ans(count);
        if (k>=product().size()) return ans;
        Series w(k+1);
        w[k]=1;
        auto rows=pullback(w);
        for (usize i=0; i<count; ++i) ans[i]=rows[i][0];
        return ans;
    }
};
} // namespace eez::daily::fps998
