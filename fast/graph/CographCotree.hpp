#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CographCotree.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/CographCotree.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Leaves 0..n-1 are original vertices. Every internal node combines earlier
// nodes by disjoint union (join=false) or by joining every cross pair.
class CographCotree {
public:
    struct Node { int left=-1,right=-1; bool join=false; };
    struct WeightedChoice { std::int64_t weight=0; std::vector<int> vertices; };
    struct Coloring { int color_count=0; std::vector<int> color; };
private:
    int n_,root_;
    std::vector<Node> nodes_;
    CographCotree(int n,int root,std::vector<Node> nodes)
        :n_(n),root_(root),nodes_(std::move(nodes)) {}
    friend std::optional<CographCotree> cograph_cotree(int,std::span<const std::pair<int,int>>);

    WeightedChoice weighted(std::span<const std::int64_t> weights,bool clique) const {
        if(weights.size()!=static_cast<std::size_t>(n_))
            throw std::invalid_argument("cotree vertex weight count");
        if(root_<0) return {};
        std::vector<std::int64_t> dp(nodes_.size());
        for(int u=0;u<n_;++u) dp[u]=std::max<std::int64_t>(0,weights[u]);
        for(std::size_t u=n_;u<nodes_.size();++u) {
            const auto [a,b,join]=nodes_[u];
            if(join!=clique) dp[u]=std::max(dp[a],dp[b]);
            else {
                if(dp[a]>std::numeric_limits<std::int64_t>::max()-dp[b])
                    throw std::overflow_error("cotree optimum exceeds INT64_MAX");
                dp[u]=dp[a]+dp[b];
            }
        }
        WeightedChoice ans{dp[root_],{}};
        std::vector<int> stack{root_};
        while(!stack.empty()) {
            const int u=stack.back();stack.pop_back();
            if(!dp[u]) continue;
            if(u<n_) {ans.vertices.push_back(u);continue;}
            const auto [a,b,join]=nodes_[u];
            if(join==clique) {stack.push_back(b);stack.push_back(a);}
            else stack.push_back(dp[a]>=dp[b]?a:b);
        }
        return ans;
    }
public:
    int root() const noexcept {return root_;}
    int vertex_count() const noexcept {return n_;}
    std::span<const Node> nodes() const noexcept {return nodes_;}
    WeightedChoice maximum_weight_clique(std::span<const std::int64_t> w) const {return weighted(w,true);}
    WeightedChoice maximum_weight_independent_set(std::span<const std::int64_t> w) const {return weighted(w,false);}
    Coloring coloring() const {
        if(root_<0) return {};
        std::vector<int> dp(nodes_.size(),1);
        for(std::size_t u=n_;u<nodes_.size();++u) {
            const auto [a,b,join]=nodes_[u];
            dp[u]=join?dp[a]+dp[b]:std::max(dp[a],dp[b]);
        }
        Coloring ans{dp[root_],std::vector<int>(n_)};
        std::vector<std::pair<int,int>> stack{{root_,0}};
        while(!stack.empty()) {
            const auto [u,first]=stack.back();stack.pop_back();
            if(u<n_) {ans.color[u]=first;continue;}
            const auto [a,b,join]=nodes_[u];
            stack.emplace_back(a,first);stack.emplace_back(b,first+(join?dp[a]:0));
        }
        return ans;
    }
};

namespace cograph_detail {
using Graph=std::vector<std::vector<int>>;
struct Sweep {std::vector<int> order,size;};

// Stable ordered partition refinement. In the complemented sweep move
// original neighbors to the right: this avoids enumerating any nonedges.
inline Sweep sweep(const Graph& g,const std::vector<int>& priority,bool complement) {
    const int n=static_cast<int>(g.size());
    struct Block {
        int head=-1,tail=-1,prev=-1,next=-1,size=0,last=-1,dst=-1,moves=0;
    };
    std::vector<Block> blocks(1);
    blocks.reserve(n); // each split spends one unit of sum(size-1) over live blocks
    blocks[0].head=priority.front();blocks[0].tail=priority.back();blocks[0].size=n;
    std::vector<int> prev(n,-1),next(n,-1),group(n);
    for(int i=1;i<n;++i) {prev[priority[i]]=priority[i-1];next[priority[i-1]]=priority[i];}
    Graph reordered;
    if(complement) {
        reordered.resize(n);
        for(int u=0;u<n;++u) reordered[u].reserve(g[u].size());
        for(int v:priority) for(int u:g[v]) reordered[u].push_back(v);
    }
    const Graph& ordered=complement?reordered:g;
    int front=0;
    const auto erase=[&](int k,int v) {
        auto& b=blocks[k];
        if(prev[v]==-1) b.head=next[v];else next[prev[v]]=next[v];
        if(next[v]==-1) b.tail=prev[v];else prev[next[v]]=prev[v];
        --b.size;
    };
    const auto append=[&](int k,int v) {
        auto& b=blocks[k];
        if(b.tail==-1) b.head=v;else next[b.tail]=v;
        prev[v]=b.tail;next[v]=-1;b.tail=v;++b.size;
    };
    Sweep r; r.order.reserve(n);r.size.reserve(n);
    std::vector<int> touched;
    for(int step=0;step<n;++step) {
        const int k=front,u=blocks[k].head;
        r.order.push_back(u);r.size.push_back(blocks[k].size);
        erase(k,u);group[u]=-1;
        if(!blocks[k].size) {
            front=blocks[k].next;
            if(front!=-1) blocks[front].prev=-1;
        }
        touched.clear();
        for(int v:ordered[u]) {
            const int j=group[v];
            if(j==-1) continue;
            auto& b=blocks[j];
            if(b.last!=step) {b.last=step;b.moves=0;b.dst=-1;touched.push_back(j);}
            ++b.moves;
        }
        for(int j:touched) {
            auto& b=blocks[j];
            if(b.size==b.moves) continue;
            const int z=b.dst=static_cast<int>(blocks.size());
            const int l=complement?j:b.prev, rgt=complement?b.next:j;
            blocks.emplace_back();blocks[z].prev=l;blocks[z].next=rgt;
            if(l==-1) front=z;else blocks[l].next=z;
            if(rgt!=-1) blocks[rgt].prev=z;
        }
        for(int v:ordered[u]) {
            const int j=group[v];
            if(j==-1 || blocks[j].dst==-1) continue;
            const int z=blocks[j].dst;
            erase(j,v);append(z,v);group[v]=z;
        }
    }
    return r;
}

inline bool represents(const Graph& g,std::size_t m,int root,
                       const std::vector<CographCotree::Node>& tree) {
    const int n=static_cast<int>(g.size());
    const auto size=tree.size();
    std::vector<int> parent(size,-1),sub(size,1),heavy(size,-1),depth(size),head(size);
    std::uint64_t implied=0;
    for(std::size_t u=n;u<size;++u) {
        const auto [a,b,join]=tree[u];
        parent[a]=parent[b]=static_cast<int>(u);
        sub[u]=sub[a]+sub[b];heavy[u]=sub[a]>sub[b]?a:b;
        if(join) implied+=static_cast<std::uint64_t>(sub[a])*static_cast<std::uint64_t>(sub[b]);
    }
    if(implied!=m) return false;
    head[root]=root;
    for(int u=root;u>=n;--u) {
        const auto [a,b,join]=tree[u];
        head[a]=heavy[u]==a?head[u]:a;head[b]=heavy[u]==b?head[u]:b;
        depth[a]=depth[b]=depth[u]+1;
    }
    const auto lca=[&](int a,int b) {
        while(head[a]!=head[b]) {
            if(depth[head[a]]<depth[head[b]]) std::swap(a,b);
            a=parent[head[a]];
        }
        return depth[a]<depth[b]?a:b;
    };
    for(int u=0;u<n;++u) for(int v:g[u])
        if(u<v && !tree[lca(u,v)].join) return false;
    return true;
}
} // namespace cograph_detail

// Nullopt means a non-cograph, not malformed input. No induced P4 witness is returned.
inline std::optional<CographCotree> cograph_cotree(int n,std::span<const std::pair<int,int>> edges) {
    if(n<0) throw std::invalid_argument("negative cograph vertex count");
    if(n>std::numeric_limits<int>::max()/2)
        throw std::length_error("too many cograph vertices for signed node ids");
    cograph_detail::Graph g(n);
    {
        cograph_detail::Graph unsorted(n);
        for(auto [u,v]:edges) {
            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("cograph endpoint");
            if(u==v) throw std::invalid_argument("cograph requires a simple graph");
            unsorted[u].push_back(v);unsorted[v].push_back(u);
        }
        for(int u=0;u<n;++u) g[u].reserve(unsorted[u].size());
        // Order adjacency by scanning vertex IDs rather than sorting each list.
        for(int v=0;v<n;++v) for(int u:unsorted[v]) {
            if(!g[u].empty() && g[u].back()==v)
                throw std::invalid_argument("parallel cograph edge");
            g[u].push_back(v);
        }
    }
    if(!n) return CographCotree(0,-1,{});
    std::vector<int> id(n);std::iota(id.begin(),id.end(),0);
    auto f=cograph_detail::sweep(g,id,false);
    auto r=cograph_detail::sweep(g,f.order,true);
    const auto adj=[&](int u,int v) {return std::binary_search(g[u].begin(),g[u].end(),v);};
    cograph_detail::Graph x(n),y(n),children(n);
    // Maximal child slices of each search prefix; omit the eligible
    // first child according to the sweep's adjacency rule.
    const auto sub_slices=[&](const cograph_detail::Sweep& s,bool reverse,cograph_detail::Graph& out) {
        for(int i=0;i<n;++i) {
            const int u=s.order[i],end=i+s.size[i];
            int j=i+1;
            if(j<end && adj(u,s.order[j])!=reverse) j+=s.size[j];
            for(;j<end;j+=s.size[j]) out[u].push_back(s.order[j]);
            if(j!=end) return false;
        }
        return true;
    };
    if(!sub_slices(f,false,x) || !sub_slices(r,true,y)) return std::nullopt;
    std::vector<int> order{f.order.front()};
    std::vector<bool> seen(n),first_join(n);
    seen[order.front()]=true;
    for(std::size_t i=0;i<order.size();++i) {
        const int u=order[i];
        const auto a=x[u].size(),b=y[u].size();
        if(!a && !b) continue;
        const bool join=!a || (b && !adj(x[u].front(),y[u].front()));
        if(join ? (b!=a && b!=a+1) : (a!=b && a!=b+1)) return std::nullopt;
        first_join[u]=join;
        std::size_t k[2]{};
        for(std::size_t j=0;j<a+b;++j) {
            const bool mode=join^bool(j&1);
            const auto& list=mode?y[u]:x[u];
            if(k[mode]>=list.size()) return std::nullopt;
            const int v=list[k[mode]++];
            if(seen[v]) return std::nullopt;
            seen[v]=true;order.push_back(v);children[u].push_back(v);
        }
    }
    if(order.size()!=static_cast<std::size_t>(n)) return std::nullopt;
    std::vector<CographCotree::Node> nodes(n);
    nodes.reserve(static_cast<std::size_t>(2*n-1));
    for(auto it=order.rbegin();it!=order.rend();++it) {
        const int u=*it;
        int p=u;bool join=first_join[u];
        for(int v:children[u]) {
            nodes.push_back({p,id[v],join});
            p=static_cast<int>(nodes.size())-1;join=!join;
        }
        id[u]=p;
    }
    const int root=id[order.front()];
    // Candidate leaves each appear once. Check every supplied edge and that
    // the tree implies no additional edges; never trust the two sweeps alone.
    if(!cograph_detail::represents(g,edges.size(),root,nodes)) return std::nullopt;
    return CographCotree(n,root,std::move(nodes));
}

} // namespace eez::fast
