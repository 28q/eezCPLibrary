#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueGapSwapIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueGapSwapIndex.hpp.html
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Each move can swap ANY two positions if their CURRENT values differ by <= L.
class ValueGapSwapIndex {
    using S=std::size_t; using I=std::int64_t; using U=std::uint64_t;
    std::vector<I> value_;
    std::vector<int> jump_,depth_,pre_;
    std::vector<int> order_,rank_,begin_,component_,component_begin_,representative_;
    U limit_;
    static U gap(I lo,I hi) { return static_cast<U>(hi)-static_cast<U>(lo); }
    template<class Seq,class Use>
    bool match(const Seq& q,Use use) const {
        if(q.size()!=order_.size()) return false;
        auto next=begin_;
        for (S i=0;i<q.size();++i) {
            const I x=q[i];
            auto it=std::lower_bound(value_.begin(),value_.end(),x);
            if(it==value_.end() || *it!=x) return false;
            const S b=static_cast<S>(it-value_.begin());
            if(component_[b]!=component_[rank_[i]] || next[b]==begin_[b+1]) return false;
            use(i,order_[next[b]++]);
        }
        return true;
    }
public:
    class Plan {
        friend class ValueGapSwapIndex;
        // low/high are ranks of endpoint values; mode: 0 virtual equal-label
        // relabelling, 1 direct allowed swap, 2 chain of distinct values.
        struct Move {int u,v,low,high,mode;};
        int n_=0; U count_=0;
        std::vector<int> rep_,jump_;
        std::vector<Move> moves_;
    public:
        U count() const { return count_; }
        template<class Emit> void for_each_swap(Emit emit) const {
            std::vector<int> where(n_);std::iota(where.begin(),where.end(),0);
            std::vector<int> route;
            auto exchange=[&](int a,int b) {emit(where[a],where[b]); std::swap(where[a],where[b]);};
            for(auto [u,v,l,r,mode]:moves_) {
                if(mode==0) {std::swap(where[u],where[v]); continue;}
                if(mode==1) {exchange(u,v);continue;}
                route.clear(); route.push_back(u);
                for(int x=l;jump_[x]<r;) {x=jump_[x];route.push_back(rep_[x]);}
                route.push_back(v);
                for(S j=1;j<route.size();++j) exchange(route[j-1],route[j]);
                for(S j=route.size()-2;j>0;--j) exchange(route[j-1],route[j]);
            }
        }
    };

    template<class Seq,std::integral Limit>
        requires std::signed_integral<typename Seq::value_type> && (sizeof(typename Seq::value_type)<=8 && sizeof(Limit)<=8)
    ValueGapSwapIndex(const Seq& p, Limit limit) : limit_(static_cast<U>(limit)) {
        if constexpr(std::signed_integral<Limit>)
            if(limit<0) throw std::invalid_argument("negative value gap");
        if(p.size()>static_cast<S>(std::numeric_limits<int>::max()))
            throw std::length_error("too many swap positions");
        const int n=static_cast<int>(p.size());
        order_.resize(n); rank_.resize(n); std::iota(order_.begin(),order_.end(),0);
        std::sort(order_.begin(),order_.end(),[&](int a,int b){
            return p[a]!=p[b]?p[a]<p[b]:a<b;
        });
        for(int j=0;j<n;++j) {
            const int i=order_[j]; const I x=p[i];
            if(value_.empty() || x!=value_.back()) {
                if(value_.empty() || gap(value_.back(),x)>limit_) component_begin_.push_back(j);
                component_.push_back(static_cast<int>(component_begin_.size()-1));
                begin_.push_back(j);value_.push_back(x);representative_.push_back(i);
            }
            rank_[i]=static_cast<int>(value_.size()-1);
        }
        begin_.push_back(n);component_begin_.push_back(n);

        // f(i): furthest value rank reachable in one step to the right.
        // View i -> f(i) as a rooted forest, with children ordered by rank.
        const int d=static_cast<int>(value_.size());
        jump_.resize(d);depth_.assign(d,0);pre_.resize(d);
        std::vector<std::vector<int>> child(d);
        for(int i=0,j=0;i<d;++i) {
            j=std::max(j,i);
            while(j+1<d && gap(value_[i],value_[j+1])<=limit_) ++j;
            jump_[i]=j; if(i!=j) child[j].push_back(i);
        }
        for(int i=d-1;i>=0;--i) if(jump_[i]!=i) depth_[i]=depth_[jump_[i]]+1;
        int clock=0;std::vector<int> stack;
        for(int i=0;i<d;++i) if(jump_[i]==i) {
            stack.push_back(i);
            while(!stack.empty()) {
                int v=stack.back();stack.pop_back();pre_[v]=clock++;
                stack.insert(stack.end(),child[v].rbegin(),child[v].rend());
            }
        }
    }
    template<class Seq> requires std::signed_integral<typename Seq::value_type> && (sizeof(typename Seq::value_type)<=8)
    bool reachable(const Seq& q) const { return match(q,[](S,int){}); }

    // Lexicographically smallest or largest reachable array.
    std::vector<I> lexicographic(bool largest=false) const {
        auto next=component_begin_;
        std::vector<I> out;out.reserve(order_.size());
        for(int b:rank_) {
            int c=component_[b];
            const int pos=largest?--next[c+1]:next[c]++;
            out.push_back(value_[rank_[order_[pos]]]);
        }
        return out;
    }
    // Return a compact executable witness. Its length need NOT be the minimum.
    template<class Seq> requires std::signed_integral<typename Seq::value_type> && (sizeof(typename Seq::value_type)<=8)
    std::optional<Plan> plan(const Seq& q) const {
        Plan out;out.n_=static_cast<int>(order_.size());out.rep_=representative_;out.jump_=jump_;
        std::vector<int> at(order_.size()),where(order_.size());
        std::iota(at.begin(),at.end(),0);where=at;
        bool ok=match(q,[&](S i,int v) {
            int u=at[i]; if(u==v) return;
            const int j=where[v];std::swap(at[i],at[j]);std::swap(where[u],where[v]);
            int a=rank_[u],b=rank_[v];if(a>b){std::swap(a,b);std::swap(u,v);}
            int mode=a==b?0:gap(value_[a],value_[b])<=limit_?1:2;
            out.moves_.push_back({u,v,a,b,mode});
            if(mode!=0) {
                // At depth[b], the ancestor of a is before b exactly when
                // pre[a] < pre[b]. In that case one more greedy hop is needed.
                const int hops=depth_[a]-depth_[b]+static_cast<int>(pre_[a]<pre_[b]);
                out.count_+=2*static_cast<U>(hops)-1;
            }
        });
        if(!ok) return std::nullopt;
        return out;
    }
};

} // namespace eez::daily
