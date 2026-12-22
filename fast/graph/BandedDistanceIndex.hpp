#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/BandedDistanceIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/BandedDistanceIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::fast {

// Static exact distance oracle on a directed graph whose supplied vertex order
// puts arc endpoints at most B positions apart. No bandwidth-order search.
class BandedDistanceIndex {
public:
    struct Arc { int from,to; std::int64_t weight; };
private:
    using Cost=std::uint64_t;
    static constexpr Cost none=std::numeric_limits<Cost>::max();
    static constexpr Cost too_far=Cost{1}<<63; // reachable but not representable as int64
    static Cost add(Cost a,Cost b) noexcept {
        if(a==none || b==none) return none;
        if(a==too_far || b==too_far) return too_far;
        return std::min(a+b,too_far); // both operands <= INT64_MAX
    }
    struct Node { int lo,hi,mid,pivots,left=-1,right=-1; std::size_t offset; };
    struct Hop { int v;Cost w; };
    struct Graph {
        std::vector<std::size_t> first;
        std::vector<Hop> to;
        Graph(int n,std::span<const Arc> arcs,bool reverse)
            :first(static_cast<std::size_t>(n)+1),to(arcs.size()) {
            for(auto a:arcs) ++first[static_cast<std::size_t>(reverse?a.to:a.from)+1];
            for(int i=0;i<n;++i) first[static_cast<std::size_t>(i)+1]+=first[i];
            auto next=first;
            for(auto a:arcs) to[next[reverse?a.to:a.from]++]={reverse?a.from:a.to,static_cast<Cost>(a.weight)};
        }
    };
    struct Heap {
        std::vector<int> q,pos;
        Cost* dist=nullptr;
        void reset(Cost* d,int n) {dist=d;q.clear();pos.assign(n,-1);}
        // Every vertex has at most one live heap entry, even with parallel arcs.
        void decrease(int v,Cost w) {
            dist[v]=w;
            int old=pos[v];
            std::size_t i=old<0?q.size():static_cast<std::size_t>(old);
            if(old<0) q.push_back(v);
            while(i) {
                std::size_t p=(i-1)/2;
                if(dist[q[p]]<=w) break;
                pos[q[i]=q[p]]=static_cast<int>(i); i=p;
            }
            pos[q[i]=v]=static_cast<int>(i);
        }
        int pop() {
            int u=q.front(),v=q.back();q.pop_back();pos[u]=-1;
            if(q.empty()) return u;
            std::size_t i=0;
            // Test i < size/2 before doubling (also safe on 32-bit targets).
            while(i<q.size()/2) {
                std::size_t j=2*i+1;
                if(j+1<q.size() && dist[q[j+1]]<dist[q[j]]) ++j;
                if(dist[v]<=dist[q[j]]) break;
                pos[q[i]=q[j]]=static_cast<int>(i);i=j;
            }
            pos[q[i]=v]=static_cast<int>(i);return u;
        }
    };
    int n_,band_=0;
    std::vector<Node> nodes_;
    std::vector<Cost> table_;
    void vertex(int i) const {
        if(i<0 || i>=n_) throw std::out_of_range("band distance vertex");
    }
    static void dijkstra(const Graph& g,int lo,int hi,int s,Cost* dist,Heap& heap) {
        std::fill_n(dist,hi-lo,none);
        heap.reset(dist,hi-lo);heap.decrease(s-lo,0);
        while(!heap.q.empty()) {
            const int x=heap.pop(),u=lo+x;
            const Cost d=dist[x];
            for(std::size_t j=g.first[u];j<g.first[static_cast<std::size_t>(u)+1];++j) {
                const auto [v,w]=g.to[j];
                if(v<lo || hi<=v) continue;
                const Cost sum=add(d,w);
                if(sum<dist[v-lo]) heap.decrease(v-lo,sum);
            }
        }
    }
public:
    BandedDistanceIndex(int n,std::span<const Arc> arcs,int max_bandwidth,
                        std::size_t max_table_bytes=std::numeric_limits<std::size_t>::max()):n_(n) {
        if(n<0 || max_bandwidth<0) throw std::invalid_argument("negative size or bandwidth");
        for(auto [u,v,w]:arcs) {
            vertex(u);vertex(v);
            if(w<0) throw std::invalid_argument("negative arc weight");
            band_=std::max(band_,u<v?v-u:u-v);
        }
        if(band_>max_bandwidth) throw std::invalid_argument("arc exceeds bandwidth limit");
        if(!band_) return;
        const auto limit=std::min(table_.max_size(),max_table_bytes/sizeof(Cost));
        std::size_t cells=0;
        auto plan=[&](auto&& self,int lo,int hi)->int {
            const int len=hi-lo,k=std::min(len,band_),mid=lo+(len-k)/2;
            const auto twice_len=std::size_t{2}*static_cast<std::size_t>(len);
            if(static_cast<std::size_t>(k)>(limit-cells)/twice_len)
                throw std::length_error("band distance table exceeds budget");
            int i=static_cast<int>(nodes_.size());
            nodes_.push_back({lo,hi,mid,k,-1,-1,cells});
            cells+=twice_len*static_cast<std::size_t>(k);
            if(lo<mid) { const int child=self(self,lo,mid); nodes_[i].left=child; }
            if(mid+k<hi) { const int child=self(self,mid+k,hi); nodes_[i].right=child; }
            return i;
        };
        plan(plan,0,n);table_.resize(cells);
        const Graph out(n,arcs,false),in(n,arcs,true);
        Heap heap;
        for(const Node& v:nodes_) {
            const int len=v.hi-v.lo;
            Cost* row=table_.data()+v.offset;
            for(int p=0;p<v.pivots;++p) {
                dijkstra(in,v.lo,v.hi,v.mid+p,row,heap);
                dijkstra(out,v.lo,v.hi,v.mid+p,row+len,heap);
                row+=std::size_t{2}*static_cast<std::size_t>(len);
            }
        }
    }
    int bandwidth() const noexcept { return band_; }
    std::size_t table_bytes() const noexcept { return table_.size()*sizeof(Cost); }
    // nullopt = unreachable; overflow_error = reachable but shortest distance > INT64_MAX.
    std::optional<std::int64_t> distance(int s,int t) const {
        vertex(s);vertex(t);
        if(s==t) return 0;
        Cost best=none;
        for(int i=nodes_.empty()?-1:0;i!=-1;) {
            const auto& v=nodes_[i];
            const auto len=static_cast<std::size_t>(v.hi-v.lo);
            const Cost* row=table_.data()+v.offset;
            for(int p=0;p<v.pivots;++p,row+=2*len)
                best=std::min(best,add(row[s-v.lo],row[len+static_cast<std::size_t>(t-v.lo)]));
            if(!best) return 0;
            if(s<v.mid && t<v.mid) i=v.left;
            else if(s>=v.mid+v.pivots && t>=v.mid+v.pivots) i=v.right;
            else break;
        }
        if(best==none) return std::nullopt;
        if(best==too_far) throw std::overflow_error("band shortest distance exceeds INT64_MAX");
        return static_cast<std::int64_t>(best);
    }
};

} // namespace eez::fast
