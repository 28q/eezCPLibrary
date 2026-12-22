#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/InternalSpanPartition.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/InternalSpanPartition.hpp.html
#include <algorithm>
#include <bit>
#include <climits>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Partition [0,n) into nonempty segments. Opening a segment at l costs fee[l].
// Each listed pair pays its signed weight iff both endpoints share a segment.
class InternalSpanPartition {
public:
    using Wide = __int128_t;
    struct Span { int first, last; std::int64_t weight; };  // inclusive endpoints
    struct Result { Wide cost; std::vector<int> cuts; };
private:
    struct Event { int first; std::int64_t weight; };
    int n_{};
    bool narrow_{};
    std::vector<std::int64_t> fee_;
    std::vector<int> offset_;
    std::vector<Event> events_;

    // Tags are relative to children; query carries ancestor tags. A new leaf
    // l is installed before events with last=l and gives no contribution to
    // any previous prefix update (whose end is at most l).
    template<class T> class Tree {
        static constexpr T inf = std::numeric_limits<T>::max();
        using Z = std::size_t;
        struct Node { T value=inf, tag=0; int arg=-1; };
        std::vector<Node> a_;
        int n_;
        void pull(Z p) {
            const Node &l=a_[2*p], &r=a_[2*p+1];
            const Node &b=l.value<=r.value?l:r;
            a_[p].value=b.arg<0?inf:b.value+a_[p].tag;
            a_[p].arg=b.arg;
        }
        void insert(Z p,int l,int r,int x,T cost) {
            if(r-l==1) { a_[p]={cost,0,x}; return; }
            const int m=l+(r-l)/2;
            if(x<m) insert(2*p,l,m,x,cost);
            else insert(2*p+1,m,r,x,cost);
            pull(p);
        }
        void add(Z p,int l,int r,int end,T w) {
            if(a_[p].arg<0) return;
            if(r<=end) { a_[p].value+=w; a_[p].tag+=w; return; }
            const int m=l+(r-l)/2;
            add(2*p,l,m,end,w);
            if(end>m) add(2*p+1,m,r,end,w);
            pull(p);
        }
        void read(Z p,int l,int r,int lo,int hi,T extra,T& best,int& arg) const {
            if(a_[p].arg<0) return;
            if(lo<=l && r<=hi) {
                const T cur=a_[p].value+extra;
                if(cur<best) { best=cur; arg=a_[p].arg; }
                return;
            }
            extra+=a_[p].tag;
            const int m=l+(r-l)/2;
            if(lo<m) read(2*p,l,m,lo,hi,extra,best,arg);
            if(hi>m) read(2*p+1,m,r,lo,hi,extra,best,arg);
        }
    public:
        explicit Tree(int n): n_(n) {
            const Z z=std::bit_ceil(Z(n));
            if(z>a_.max_size()/2) throw std::length_error("internal span tree size");
            a_.resize(2*z);
        }
        void clear() { std::fill(a_.begin(),a_.end(),Node{}); }
        void insert(int x,T cost) { insert(1,0,n_,x,cost); }
        void add(int end,T v) { if(v) add(1,0,n_,end,v); }
        std::pair<T,int> read(int lo,int hi) const {
            T best=inf; int arg=-1;
            read(1,0,n_,lo,hi,0,best,arg);
            return {best,arg};
        }
    };
    template<class T> Result run(int k,int lo,int hi,bool restore) const {
        constexpr T inf=std::numeric_limits<T>::max();
        const int layers=k<0?1:k;
        // A short maximum length or many events favors a simple contiguous scan.
        const bool direct=std::int64_t(n_)*std::min(n_,hi) <=
            2*(std::int64_t(n_)+std::int64_t(events_.size()))*std::bit_width(unsigned(n_));
        std::optional<Tree<T>> tree;
        std::vector<T> endpoint_cost;
        if(direct) endpoint_cost.resize(n_);
        else tree.emplace(n_);
        std::vector<T> prev, dp(std::size_t(n_)+1, inf);
        std::vector<std::vector<int>> parent;
        if(restore) parent.resize(layers);
        dp[0]=0;
        if(k>=0) prev=dp;
        for(int t=0;t<layers;++t) {
            if(t) {
                if(direct) std::fill(endpoint_cost.begin(),endpoint_cost.end(),T{});
                else tree->clear();
            }
            if(restore) parent[t].resize(std::size_t(n_)+1);
            if(k>=0) dp[0]=inf;
            for(int j=0;j<n_;++j) {
                const auto& base=k<0?dp:prev;
                const int r=j+1, start=std::max(0,r-hi);
                std::pair<T,int> best{inf,-1};
                if(direct) {
                    for(int e=offset_[j];e<offset_[j+1];++e)
                        endpoint_cost[events_[e].first]+=T(events_[e].weight);
                    T inside=0;
                    for(int l=j;l>=start;--l) {
                        inside+=endpoint_cost[l];
                        if(r-l>=lo && base[l]!=inf) {
                            const T v=base[l]+T(fee_[l])+inside;
                            if(v<=best.first) best={v,l};
                        }
                    }
                } else {
                    if(base[j]!=inf) tree->insert(j,base[j]+T(fee_[j]));
                    for(int e=offset_[j];e<offset_[j+1];++e)
                        tree->add(events_[e].first+1,T(events_[e].weight));
                    if(r>=lo) best=tree->read(start,r-lo+1);
                }
                dp[r]=best.first;
                if(restore) parent[t][r]=best.second;
            }
            if(k>=0 && t+1<layers) prev.swap(dp);
        }
        Result ans{Wide(dp[n_]),{}};
        if(restore) {
            int t=layers-1;
            for(int r=n_;r;) {
                ans.cuts.push_back(r);
                r=parent[t][r];
                if(k>=0) --t;
            }
            ans.cuts.push_back(0);
            std::reverse(ans.cuts.begin(),ans.cuts.end());
        }
        return ans;
    }
    std::optional<Result> solve(int k,int lo,int hi,bool restore) const {
        if(lo<1 || lo>hi) throw std::invalid_argument("internal span segment lengths");
        if(n_==0) {
            if(k>0) return std::nullopt;
            return Result{0,restore?std::vector<int>{0}:std::vector<int>{}};
        }
        const int minimum=n_/hi+(n_%hi!=0), maximum=n_/lo;
        if(minimum>maximum || (k>=0 && (k<minimum || k>maximum))) return std::nullopt;
        return narrow_?run<std::int64_t>(k,lo,hi,restore):run<Wide>(k,lo,hi,restore);
    }
public:
    InternalSpanPartition(std::span<const std::int64_t> opening_fee,
                          std::span<const Span> spans) {
        if(opening_fee.size()>=INT_MAX || spans.size()>=INT_MAX)
            throw std::length_error("internal span partition size");
        n_=int(opening_fee.size());
        fee_.assign(opening_fee.begin(),opening_fee.end());
        offset_.assign(std::size_t(n_)+1,0);
        const auto abs=[](Wide x){return x<0?-x:x;};
        Wide bound=0;
        for(auto x:fee_) bound+=abs(x);
        for(auto [first,last,w]:spans) {
            if(first<0 || first>last || last>=n_)
                throw std::out_of_range("internal span endpoints");
            ++offset_[last+1];
            bound+=abs(w);
        }
        narrow_=bound<Wide(std::numeric_limits<std::int64_t>::max());
        for(int i=0;i<n_;++i) offset_[i+1]+=offset_[i];
        auto write=offset_;
        events_.resize(spans.size());
        for(auto [first,last,w]:spans) events_[write[last]++]={first,w};
    }
    std::optional<Result> any_groups(int min_length=1,int max_length=INT_MAX,
                                     bool restore=true) const {
        return solve(-1,min_length,max_length,restore);
    }
    std::optional<Result> exact_groups(int k,int min_length=1,int max_length=INT_MAX,
                                       bool restore=true) const {
        if(k<0) throw std::invalid_argument("negative group count");
        return solve(k,min_length,max_length,restore);
    }
};
} // namespace eez::fast
