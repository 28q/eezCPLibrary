// https://28q.github.io/eezCPLibrary/fast/dp/TightHeightAlphabeticTree.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/dp/TightHeightAlphabeticTree.hpp
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Exact full ordered binary tree of tightly bounded height, with potentially
// different costs and admissible depths for every leaf in the given order.
struct TightHeightAlphabeticTree {
    using I64=std::int64_t;
    using Wide=__int128_t;
    using Cost=std::optional<I64>;
    struct Result { Wide cost; std::vector<int> depths; };
    struct Options {
        bool restore=true;
        std::uint64_t max_slack=1'000'000;
        std::uint64_t max_state_cells=40'000'000;
    };

private:
    using U=std::uint64_t;
    static constexpr Wide infinity=Wide(1)<<120;

    template<class F> struct Solver {
        const F& cost;
        int h;
        std::vector<int> answer;

        std::vector<Wide> sweep(int a,int b,U lo,U hi,bool reverse) const {
            const U d=hi-lo;
            std::vector<Wide> dp(d+1,infinity),next(d+1);
            dp[reverse?d:0]=0;
            const int max_exp=std::bit_width(d+1)-1;
            for(int p=0;p<b-a;++p){
                const int i=reverse?b-1-p:a+p;
                std::array<Wide,63> c;
                for(int k=0;k<=max_exp;++k)c[k]=cost(i,h-k);
                std::fill(next.begin(),next.end(),infinity);
                for(U j=0;j<=d;++j){
                    const Wide current=dp[j];
                    if(current==infinity)continue;
                    const U pos=U(i)+lo+j+unsigned(reverse);
                    const U free=1+(reverse?j:d-j);
                    const int max_k=std::min(int(std::bit_width(free))-1,std::countr_zero(pos));
                    for(int k=0;k<=max_k;++k){
                        if(c[k]==infinity)continue;
                        const U gain=(U(1)<<k)-1,t=reverse?j-gain:j+gain;
                        next[t]=std::min(next[t],current+c[k]);
                    }
                }
                dp.swap(next);
            }
            return dp;
        }

        Wide trace(int l,int r,U lo,U hi) {
            if(lo==hi){
                Wide total=0;
                for(int i=l;i<r;++i){
                    Wide w=cost(i,h);
                    if(w==infinity)return infinity;
                    total+=w;answer[i]=h;
                }
                return total;
            }
            if(r-l==1){
                U len=hi-lo+1,p=U(l)+lo;
                if(!std::has_single_bit(len) || p%len!=0)return infinity;
                int d=h-int(std::bit_width(len))+1;
                answer[l]=d;return cost(l,d);
            }
            const int mid=l+(r-l)/2;
            U cut=lo;Wide best=infinity;
            {
                auto left=sweep(l,mid,lo,hi,false),right=sweep(mid,r,lo,hi,true);
                for(U j=0;j<=hi-lo;++j){
                    if(left[j]==infinity || right[j]==infinity)continue;
                    if(left[j]+right[j]<best){best=left[j]+right[j];cut=lo+j;}
                }
            }
            if(best==infinity)return infinity;
            // Vectors from the two sweeps are gone before descending.
            if(trace(l,mid,lo,cut)==infinity || trace(mid,r,cut,hi)==infinity)return infinity;
            return best;
        }
    };

    template<class F> static std::optional<Result> run(std::size_t n,int h,const F& cost,Options o){
        if(h<0 || h>62)throw std::invalid_argument("alphabetic height must be in [0,62]");
        if(n>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many alphabetic leaves");
        if(!n)return Result{0,{}};
        h=std::min(h,int(n)-1); // No full tree reaches depth n or larger.
        const U capacity=U(1)<<h;
        if(n>capacity)return std::nullopt;
        const U slack=capacity-n;
        if(!slack){
            Wide total=0;
            for(std::size_t i=0;i<n;++i){
                const Wide w=cost(int(i),h);
                if(w==infinity)return std::nullopt;
                total+=w;
            }
            return Result{total,std::vector<int>(o.restore?n:0,h)};
        }
        if(slack>o.max_slack || (slack+1)>o.max_state_cells/n ||
           (slack+1)>U(std::numeric_limits<std::ptrdiff_t>::max())/sizeof(Wide))
            throw std::length_error("alphabetic tight-height budget exceeded");
        Solver<F> s{cost,h,{}};
        if(!o.restore){
            Wide w=s.sweep(0,int(n),0,slack,false).back();
            if(w==infinity)return std::nullopt;
            return Result{w,{}};
        }
        s.answer.resize(n);
        Wide w=s.trace(0,int(n),0,slack);
        if(w==infinity)return std::nullopt;
        return Result{w,std::move(s.answer)};
    }

public:
    // cost(leaf_index, depth) returns int64_t or optional<int64_t> (forbidden
    // if empty). It must be deterministic for repeated calls.
    template<class F>
    static std::optional<Result> solve(std::size_t n,int h,F&& cost,Options o) {
        return run(n,h,[&](int i,int d)->Wide{
            Cost v=std::invoke(cost,i,d);
            return v?Wide(*v):infinity;
        },o);
    }
    template<class F>
    static std::optional<Result> solve(std::size_t n,int h,F&& cost) {
        return solve(n,h,std::forward<F>(cost),Options{});
    }
    static std::optional<Result> weighted(std::span<const I64> weights,int h,Options o) {
        return run(weights.size(),h,[&](int i,int d){return Wide(weights[i])*d;},o);
    }
    static std::optional<Result> weighted(std::span<const I64> weights,int h) {
        return weighted(weights,h,Options{});
    }
};
} // namespace eez::fast
