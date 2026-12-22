// https://28q.github.io/eezCPLibrary/fast/string/MinCostBackcopyParse.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/string/MinCostBackcopyParse.hpp
#pragma once
#include "../../daily/string/SuffixIndex.hpp"
#include <algorithm>
#include <bit>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::fast {

// Partition a sequence into one-symbol literals and copies from earlier positions.
struct MinCostBackcopyParse {
    using I64=std::int64_t;
    using Wide=__int128_t;
    struct Tier {
        int min_distance,max_distance,min_length,max_length;
        I64 base,per_symbol;
        bool allow_overlap=true;
    };
    // Literals have source=tier=-1; copies use a zero-based original tier ID.
    struct Token { int start,length,source,tier; };
    struct Result { Wide cost=0; std::vector<Token> tokens; };
    struct Options { bool restore=true; std::uint64_t max_tier_starts=8'000'000; };

private:
    static constexpr int missing=std::numeric_limits<int>::max();
    struct Reach { int end=0,source=-1; };
    struct Active { Tier t; int id; std::vector<Reach> reach; };
    struct MinTree {
        std::size_t z;
        std::vector<int> a;
        explicit MinTree(int n):z(std::bit_ceil(std::size_t(n))),a(2*z,missing) {}
        void set(int i,int v){
            std::size_t p=z+std::size_t(i);
            a[p]=v;
            while(p>1){
                p>>=1; int m=std::min(a[2*p],a[2*p+1]);
                if(a[p]==m)break;
                a[p]=m;
            }
        }
        int min(int l,int r) const {
            int v=missing;
            for(std::size_t i=z+std::size_t(l),j=z+std::size_t(r);i<j;i>>=1,j>>=1){
                if(i&1) v=std::min(v,a[i++]);
                if(j&1) v=std::min(v,a[--j]);
            }
            return v;
        }
    };

    template<class Seq> static void narrow(Seq a,Active& d){
        int n=int(a.size());
        const auto& t=d.t;
        for(int dist=t.min_distance;dist<=t.max_distance;++dist){
            const int limit=t.allow_overlap?t.max_length:std::min(t.max_length,dist);
            int run=0;
            for(int i=n-1;i>=dist;--i){
                run=a[i]==a[i-dist]?std::min(limit,run+1):0;
                if(run>=t.min_length){
                    Reach& r=d.reach[i-t.min_distance];
                    if(i+run>r.end)r={i+run,i-dist};
                }
            }
        }
    }
    static void wide(const eez::daily::SuffixIndex& sa,Active& d) {
        const auto suff=sa.suffix_array(), rank=sa.inverse_ranks();
        int n=sa.size(),right=0,witness=-1;
        const auto& t=d.t;
        MinTree tree(n);
        const int maxlen=t.allow_overlap?t.max_length:std::min(t.max_length,t.max_distance);
        for(int i=t.min_distance;i<=n-t.min_length;++i){
            tree.set(rank[i-t.min_distance],i-t.min_distance);
            if(i>t.max_distance)tree.set(rank[i-t.max_distance-1],missing);
            if(right>i)++witness;
            else {right=i;witness=-1;}
            const int far=i+std::min(maxlen,n-i);
            int r=rank[i];
            while(right<far){
                int need=std::max(t.min_length,right-i+1);
                int left=r,hi=r+1;
                if(r && sa.lce(i,suff[r-1])>=need) {
                    int lo=0; --left;
                    while(lo<left){int m=lo+(left-lo)/2;if(sa.lce(i,suff[m])>=need)left=m;else lo=m+1;}
                }
                if(hi<n && sa.lce(i,suff[hi])>=need) {
                    int end=n;
                    while(hi<end){int m=hi+(end-hi)/2;if(sa.lce(i,suff[m])>=need)hi=m+1;else end=m;}
                }
                int src=tree.min(left,hi);
                if(src==missing || (!t.allow_overlap && i-src<need))break;
                int cap=std::min(far-i,sa.lce(i,src));
                if(!t.allow_overlap)cap=std::min(cap,i-src);
                right=i+cap;witness=src;
            }
            if(right-i>=t.min_length)d.reach[i-t.min_distance]={right,witness};
        }
    }

    template<class T> static Result parse(std::span<const I64> literal,const std::vector<Active>& a,bool restore) {
        int n=int(literal.size());
        std::vector<T> dp(std::size_t(n)+1);
        std::vector<Token> parent(restore?std::size_t(n)+1:0);
        std::vector<std::deque<std::pair<T,int>>> queues(a.size());
        for(int r=1;r<=n;++r){
            T best=dp[r-1]+literal[r-1];
            Token move{r-1,1,-1,-1};
            for(std::size_t h=0;h<a.size();++h) {
                const auto& d=a[h];
                int i=r-d.t.min_length;
                if(i<d.t.min_distance)continue;
                auto& q=queues[h];
                while(!q.empty() && d.reach[q.front().second-d.t.min_distance].end<r)q.pop_front();
                const Reach pair=d.reach[i-d.t.min_distance];
                if(pair.end>=r){
                    const T v=dp[i]+d.t.base-T(i)*d.t.per_symbol;
                    while(!q.empty() && q.back().first>=v)q.pop_back();
                    q.emplace_back(v,i);
                }
                if(!q.empty()){
                    T v=q.front().first+T(r)*d.t.per_symbol;
                    if(v<best){
                        best=v;
                        if(restore){
                            int start=q.front().second;
                            move={start,r-start,d.reach[start-d.t.min_distance].source,d.id};
                        }
                    }
                }
            }
            dp[r]=best;
            if(restore)parent[r]=move;
        }
        Result out{dp[n],{}};
        if(restore){
            for(int end=n;end>0;){
                out.tokens.push_back(parent[end]);end=parent[end].start;
            }
            std::reverse(out.tokens.begin(),out.tokens.end());
        }
        return out;
    }

    template<class Seq> static Result solve_impl(Seq symbols,std::span<const I64> literal,
                      std::span<const Tier> tiers,Options opt) {
        if(literal.size()!=symbols.size())throw std::invalid_argument("literal count differs from sequence length");
        if(symbols.size()>=std::size_t(missing) || tiers.size()>=std::size_t(missing))
            throw std::length_error("backcopy parse indices exceed int");
        int n=int(symbols.size());
        auto ab=[](I64 x)->Wide{return x<0?-Wide(x):x;};
        std::vector<Active> active;
        std::uint64_t starts=0;
        Wide bound=0,max_base=0,max_slope=0;
        for(I64 v:literal)bound+=ab(v);
        for(std::size_t i=0;i<tiers.size();++i){
            Tier t=tiers[i];
            if(t.min_distance<1 || t.min_distance>t.max_distance || t.min_length<1 || t.min_length>t.max_length)
                throw std::invalid_argument("invalid backcopy distance or length range");
            if(!t.allow_overlap)t.min_distance=std::max(t.min_distance,t.min_length);
            t.max_distance=std::min(t.max_distance,n-1);
            if(t.min_distance>t.max_distance || t.min_length>n-t.min_distance)continue;
            t.max_length=std::min(t.max_length,n-t.min_distance);
            std::uint64_t z=std::uint64_t(n-t.min_distance-t.min_length)+1;
            if(z>opt.max_tier_starts-starts)throw std::length_error("backcopy tier start count exceeds limit");
            starts+=z;
            active.push_back({t,int(i),{}});
            max_base=std::max(max_base,ab(t.base));max_slope=std::max(max_slope,ab(t.per_symbol));
        }
        // Every parse uses at most n tokens and the sum of copied lengths is at most n.
        // The transformed keys temporarily include both a slope*i and slope*r.
        bound+=(Wide(n)+1)*(max_base+3*max_slope);
        std::optional<eez::daily::SuffixIndex> index;
        for(auto& d:active){
            d.reach.resize(n-d.t.min_distance-d.t.min_length+1);
            if(d.t.max_distance-d.t.min_distance<16)narrow(symbols,d);
            else {
                if(!index)index.emplace(symbols);
                wide(*index,d);
            }
            if(std::none_of(d.reach.begin(),d.reach.end(),[](auto r){return r.source>=0;}))d.reach.clear();
        }
        active.erase(std::remove_if(active.begin(),active.end(),[](const auto& d){return d.reach.empty();}),active.end());
        if(active.empty()){
            Result out{0,{}};
            for(int i=0;i<n;++i){
                out.cost+=literal[i];
                if(opt.restore)out.tokens.push_back({i,1,-1,-1});
            }
            return out;
        }
        index.reset();
        if(bound<=std::numeric_limits<I64>::max())return parse<I64>(literal,active,opt.restore);
        return parse<Wide>(literal,active,opt.restore);
    }
public:
    static Result solve(std::span<const I64> symbols,std::span<const I64> literal,
                        std::span<const Tier> tiers,Options opt) {
        return solve_impl(symbols,literal,tiers,opt);
    }
    static Result solve(std::string_view symbols,std::span<const I64> literal,
                        std::span<const Tier> tiers,Options opt) {
        return solve_impl(symbols,literal,tiers,opt);
    }
    static Result solve(std::span<const I64> symbols,std::span<const I64> literal,
                        std::span<const Tier> tiers={}) { return solve(symbols,literal,tiers,Options{}); }
    static Result solve(std::string_view symbols,std::span<const I64> literal,
                        std::span<const Tier> tiers={}) { return solve(symbols,literal,tiers,Options{}); }
};
} // namespace eez::fast
