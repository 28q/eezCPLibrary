#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EdgeRangeConnectivity.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/EdgeRangeConnectivity.hpp.html
#include "../../daily/data-structure/PotentialUnionFind.hpp"
#include "../../daily/data-structure/StaticBitVector.hpp"
#include "../../daily/data-structure/UnionFind.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

struct EdgeRangeEdge { int u,v; };
struct EdgeRangeParityEdge { int u,v; bool parity=true; };
struct EdgeRangeEndpointQuery { std::size_t l,r; int u,v; };

struct EdgeRangeConnectivityStats {
    int components,forest_edges;
    std::size_t cycle_rank;
    bool acyclic() const { return cycle_rank==0; }
    friend bool operator==(const EdgeRangeConnectivityStats&,const EdgeRangeConnectivityStats&)=default;
};
struct EdgeRangeParityStats {
    EdgeRangeConnectivityStats graph;
    int inconsistent_components;
    bool consistent() const { return inconsistent_components==0; }
    friend bool operator==(const EdgeRangeParityStats&,const EdgeRangeParityStats&)=default;
};
enum class EdgeRangeParityRelation { disconnected, same, opposite, inconsistent };

namespace edge_range_detail {

inline constexpr int max_index=std::numeric_limits<std::int32_t>::max();

inline void check_vertex(int n,int v) {
    if (v<0 || v>=n) throw std::out_of_range("edge-range vertex");
}
inline void check_range(std::size_t m,std::size_t l,std::size_t r) {
    if (l>r || r>m) throw std::out_of_range("edge-range interval");
}
inline int edge_slots(int n,std::size_t m) {
    if (n<0) throw std::invalid_argument("negative edge-range vertex count");
    if (m>static_cast<std::size_t>(max_index)) throw std::length_error("edge-range edge count");
    const int slots=std::min(n>0?n-1:0,static_cast<int>(m));
    if (slots>max_index-n) throw std::length_error("edge-range forest node count");
    return slots;
}
template<class Edge>
void validate(int n,std::span<const Edge> edges) {
    (void)edge_slots(n,edges.size());
    for (const auto& [u,v]:edges) {
        check_vertex(n,u);
        check_vertex(n,v);
    }
}
inline void validate(int n,std::span<const EdgeRangeParityEdge> edges) {
    if (n<0) throw std::invalid_argument("negative edge-range vertex count");
    if (n>max_index/2 || edges.size()>static_cast<std::size_t>(max_index/2))
        throw std::length_error("edge-range lifted graph size");
    (void)edge_slots(2*n,2*edges.size());
    for (const auto& [u,v,p]:edges) {
        (void)p;
        check_vertex(n,u);
        check_vertex(n,v);
    }
}

// Incremental newest-edge forest. Unlike two generic cuts and two links,
// the replacement detaches both neighboring trees from the exposed splay.
class PrefixForest {
    using Key=std::uint64_t;
    static constexpr Key infinity=std::numeric_limits<Key>::max();
    struct Node {
        int c[2]{},p=0;
        bool flipped=false;
        Key edge=infinity,best=infinity;
    };
    int n_,used_=0;
    eez::daily::UnionFind prefix_;
    std::vector<Node> node_;
    std::vector<int> spine_;

    bool auxiliary_root(int x) const {
        const int p=node_[x].p;
        return !p||(node_[p].c[0]!=x&&node_[p].c[1]!=x);
    }
    void pull(int x) {
        auto& a=node_[x];
        a.best=std::min(a.edge,std::min(node_[a.c[0]].best,node_[a.c[1]].best));
    }
    void flip(int x) {
        if (!x) return;
        auto& a=node_[x];
        std::swap(a.c[0],a.c[1]);
        a.flipped=!a.flipped;
    }
    void rotate(int x) {
        const int p=node_[x].p,g=node_[p].p;
        const int d=node_[p].c[1]==x;
        const int move=node_[x].c[d^1];
        if (!auxiliary_root(p)) node_[g].c[node_[g].c[1]==p]=x;
        node_[x].p=g;
        node_[p].p=x;node_[x].c[d^1]=p;
        node_[p].c[d]=move;
        if (move) node_[move].p=p;
        pull(p);pull(x);
    }
    void splay(int x) {
        spine_.clear();
        spine_.push_back(x);
        for (int u=x;!auxiliary_root(u);) {u=node_[u].p;spine_.push_back(u);}
        for (auto it=spine_.rbegin();it!=spine_.rend();++it) {
            auto& a=node_[*it];
            if (a.flipped) {
                flip(a.c[0]);flip(a.c[1]);a.flipped=false;
            }
        }
        while (!auxiliary_root(x)) {
            const int p=node_[x].p,g=node_[p].p;
            if (!auxiliary_root(p))
                rotate((node_[p].c[1]==x)==(node_[g].c[1]==p)?p:x);
            rotate(x);
        }
    }
    void access(int x) {
        int last=0;
        for (int v=x;v;v=node_[v].p) {
            splay(v);
            node_[v].c[1]=last; // Last already has v as its path parent.
            pull(v);
            last=v;
        }
        splay(x);
    }
    void make_root(int x) {access(x);flip(x);}
    Key expose_min(int u,int v) {
        make_root(u);access(v);
        return node_[v].best;
    }

public:
    PrefixForest(int n,std::size_t m)
        : n_(n),prefix_(n),node_(static_cast<std::size_t>(n)+edge_slots(n,m)+1) {}

    int insert(int u,int v,int edge_id) {
        if (u==v) return edge_id; // Empty path makes every loop redundant.
        const bool linked=prefix_.merge(u,v);
        ++u;++v;
        int replaced=-1,slot;
        if (linked) {
            slot=n_+1+used_++;
            make_root(u);
        } else {
            const auto oldest=expose_min(u,v);
            replaced=static_cast<int>(oldest>>32);
            slot=static_cast<int>(oldest&UINT64_C(0xffffffff));
            splay(slot);
            auto& s=node_[slot];
            // The removed edge node is internal on the exposed u-v path.
            // Every virtual branch stays attached to its original vertex.
            assert(s.c[0]&&s.c[1]);
            node_[s.c[0]].p=node_[s.c[1]].p=0;
            s.c[0]=s.c[1]=0;
            // u still roots its represented tree. Expose it before linking.
            access(u);
        }
        auto& s=node_[slot];
        s.p=v;
        s.best=s.edge=(Key(edge_id)<<32)|static_cast<Key>(slot);
        node_[u].p=slot;
        return replaced;
    }

    bool connected(int u,int v,std::size_t l) {
        if (u==v) return true;
        if (!prefix_.same(u,v)) return false;
        return (expose_min(u+1,v+1)>>32)>=l;
    }
};

template<class EdgeAt>
std::vector<unsigned> cutoffs(int n,std::size_t m,const EdgeAt& edge) {
    std::vector<unsigned> a(m);
    if (!m) return a;
    PrefixForest forest(n,m);
    for (std::size_t i=0;i<m;++i) {
        const auto [u,v]=edge(i);
        a[i]=static_cast<unsigned>(forest.insert(u,v,static_cast<int>(i))+1);
    }
    return a;
}
inline EdgeRangeEdge lifted_edge(std::span<const EdgeRangeParityEdge> edges,std::size_t i) {
    const auto [u,v,p]=edges[i/2];
    const int s=static_cast<int>(i%2);
    return {2*u+s,2*v+(s^int(p))};
}
inline bool globally_consistent(int n,std::span<const EdgeRangeParityEdge> edges) {
    if (edges.empty()) return true;
    using Bit=unsigned char;
    const auto inverse=[](Bit bit){return bit;};
    eez::daily::PotentialUnionFind dsu(n,Bit(0),std::bit_xor<Bit>{},inverse);
    for (const auto [u,v,p]:edges) if (!dsu.impose(u,v,Bit(p))) return false;
    return true;
}

class CutoffIndex {
    struct Level { eez::daily::StaticBitVector bits; std::size_t zeros; };
    std::vector<unsigned> a_;
    unsigned maximum_=0;
    std::vector<Level> levels_;

public:
    explicit CutoffIndex(std::vector<unsigned> a):a_(std::move(a)) {
        if (a_.size()<=16) return;
        maximum_=*std::max_element(a_.begin(),a_.end());
        const auto width=std::bit_width(maximum_);
        if (width==0) return;
        std::vector<unsigned> current=a_,next(a_.size());
        std::vector<bool> flags(a_.size());
        levels_.reserve(width);
        for (unsigned bit=width;bit--;) {
            std::size_t zeros=0;
            for (std::size_t i=0;i<current.size();++i) {
                flags[i]=(current[i]>>bit)&1;
                zeros+=!flags[i];
            }
            levels_.push_back({eez::daily::StaticBitVector(flags),zeros});
            std::size_t l=0,r=zeros;
            for (std::size_t i=0;i<current.size();++i) {
                next[flags[i]?r++:l++]=current[i];
            }
            current.swap(next);
        }
    }
    std::size_t size() const { return a_.size(); }
    std::optional<std::size_t> last_redundant_left(std::size_t i) const {
        if (i>=size()) throw std::out_of_range("edge-range edge index");
        if (a_[i]==0) return std::nullopt;
        return a_[i]-1;
    }
    int rank(std::size_t l,std::size_t r) const {
        if (r-l<=16) {
            int rank=0;
            for (auto i=l;i<r;++i) rank+=a_[i]<=l;
            return rank;
        }
        if (l>=maximum_) return static_cast<int>(r-l);
        const auto bound=l+1;
        std::size_t answer=0,bit=levels_.size();
        for (const auto& level:levels_) {
            const auto a=level.bits.rank(l),b=level.bits.rank(r);
            const auto zl=l-a,zr=r-b;
            if ((bound>>--bit)&1) {
                answer+=zr-zl;
                l=level.zeros+a; r=level.zeros+b;
            } else {
                l=zl; r=zr;
            }
        }
        return static_cast<int>(answer);
    }
};

template<class Edge>
std::vector<unsigned> original_cutoffs(int n,std::span<const Edge> edges) {
    validate(n,edges);
    return cutoffs(n,edges.size(),[&](std::size_t i) {
        return EdgeRangeEdge{edges[i].u,edges[i].v};
    });
}
inline EdgeRangeConnectivityStats stats(int n,const CutoffIndex& index,std::size_t l,std::size_t r) {
    const auto rank=index.rank(l,r);
    return {n-rank,rank,r-l-static_cast<std::size_t>(rank)};
}

template<class Answer,class EdgeAt,class Ask>
std::vector<Answer> pairs(int n,std::size_t edge_count,int stride,const EdgeAt& edge,
                          std::span<const EdgeRangeEndpointQuery> q,const Ask& ask) {
    for (const auto [l,r,u,v]:q) {
        check_range(edge_count,l,r);
        check_vertex(n,u);check_vertex(n,v);
    }
    std::vector<Answer> answer(q.size());
    if (q.empty()) return answer;
    std::vector<std::size_t> order(q.size());
    std::iota(order.begin(),order.end(),std::size_t{0});
    std::sort(order.begin(),order.end(),[&](std::size_t a,std::size_t b){return q[a].r<q[b].r;});
    const auto last=q[order.back()].r*stride;
    // Empty windows need no auxiliary forest (even if all n vertices isolated).
    if (!last) {
        for (std::size_t i=0;i<q.size();++i) {
            if constexpr (std::is_same_v<Answer,bool>) answer[i]=q[i].u==q[i].v;
            else answer[i]=q[i].u==q[i].v
                ?EdgeRangeParityRelation::same:EdgeRangeParityRelation::disconnected;
        }
        return answer;
    }
    PrefixForest forest(stride*n,last);
    std::size_t pos=0;
    for (auto id:order) {
        const auto [l,r,u,v]=q[id];
        for (;pos<r*stride;++pos) {
            const auto [x,y]=edge(pos);
            forest.insert(x,y,static_cast<int>(pos));
        }
        answer[id]=ask(forest,u,v,l*stride);
    }
    return answer;
}

} // namespace edge_range_detail

class EdgeRangeConnectivityIndex {
    int n_;
    edge_range_detail::CutoffIndex cutoffs_;
public:
    EdgeRangeConnectivityIndex(int n,std::span<const EdgeRangeEdge> edges)
        : n_(n),cutoffs_(edge_range_detail::original_cutoffs(n,edges)) {}

    std::size_t size() const { return cutoffs_.size(); }
    EdgeRangeConnectivityStats query(std::size_t l,std::size_t r) const {
        edge_range_detail::check_range(size(),l,r);
        return edge_range_detail::stats(n_,cutoffs_,l,r);
    }
    // Largest l for which edge i is redundant in [l,i+1); nullopt if none.
    std::optional<std::size_t> last_redundant_left(std::size_t i) const {
        return cutoffs_.last_redundant_left(i);
    }
};

class EdgeRangeParityIndex {
    int n_;
    edge_range_detail::CutoffIndex original_;
    std::optional<edge_range_detail::CutoffIndex> lifted_;
public:
    EdgeRangeParityIndex(int n,std::span<const EdgeRangeParityEdge> edges)
        : n_(n),original_(edge_range_detail::original_cutoffs(n,edges)) {
        if (!edge_range_detail::globally_consistent(n,edges)) {
            lifted_.emplace(edge_range_detail::cutoffs(2*n,2*edges.size(),
                [&](std::size_t i){return edge_range_detail::lifted_edge(edges,i);}));
        }
    }

    std::size_t size() const { return original_.size(); }
    EdgeRangeParityStats query(std::size_t l,std::size_t r) const {
        edge_range_detail::check_range(size(),l,r);
        const auto base=edge_range_detail::stats(n_,original_,l,r);
        if (!lifted_) return {base,0};
        const auto rank=lifted_->rank(2*l,2*r);
        return {base,static_cast<int>(std::int64_t(rank)-2*std::int64_t(base.forest_edges))};
    }
};

inline std::vector<bool> edge_range_connected(
        int n,std::span<const EdgeRangeEdge> edges,std::span<const EdgeRangeEndpointQuery> queries) {
    using namespace edge_range_detail;
    validate(n,edges);
    return pairs<bool>(n,edges.size(),1,[&](std::size_t i){return edges[i];},queries,
        [](PrefixForest& f,int u,int v,std::size_t l){return f.connected(u,v,l);});
}

inline std::vector<EdgeRangeParityRelation> edge_range_parity_relations(
        int n,std::span<const EdgeRangeParityEdge> edges,std::span<const EdgeRangeEndpointQuery> queries) {
    using namespace edge_range_detail;
    using R=EdgeRangeParityRelation;
    validate(n,edges);
    return pairs<R>(n,edges.size(),2,[&](std::size_t i){return lifted_edge(edges,i);},queries,
        [](PrefixForest& f,int u,int v,std::size_t l) {
            const bool same=f.connected(2*u,2*v,l);
            const bool opposite=f.connected(2*u,2*v+1,l);
            return same?(opposite?R::inconsistent:R::same):(opposite?R::opposite:R::disconnected);
        });
}

} // namespace eez::fast
