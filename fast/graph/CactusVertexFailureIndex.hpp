#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CactusVertexFailureIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/CactusVertexFailureIndex.hpp.html
#include "../../daily/data-structure/UnionFind.hpp"
#include "../../daily/graph/BlockCutForest.hpp"
#include "../../daily/tree/HeavyLightDecomposition.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

struct CactusVertexFailureAnswer {
    bool connected;
    int components,size_u,size_v;
    friend bool operator==(const CactusVertexFailureAnswer&,const CactusVertexFailureAnswer&)=default;
};

class CactusVertexFailureIndex {
    struct Cycle { std::size_t prefix=0; int length=0,parent_position=-1; };
    struct Failures {
        int a=-1,b=-1,cycle=-1,lo=-1,hi=-1,joined_edges=0;
    };
    struct Loss {
        int l=0,r=0,count=0;
        bool complement=false;
        bool contains(int position) const {
            return count&&((l<=position&&position<r)!=complement);
        }
    };
    struct Component {
        int size=0,side=-1;
        Loss a,b;
    };

    int n_,edge_count_=0,cycle_count_=0;
    std::vector<int> root_,subtree_,degrees_,cycle_degrees_,child_position_,prefix_;
    std::vector<Cycle> cycles_;
    std::optional<eez::daily::HeavyLightDecomposition> tree_;

    [[noreturn]] static void not_cactus() {
        throw std::invalid_argument("vertex-failure graph is not a cactus forest");
    }
    void check(int v) const {
        if (v<0||v>=n_) throw std::out_of_range("cactus vertex-failure vertex");
    }

    int cycle_position(int b,int v) const {
        return tree_->parent(b)==v?cycles_[b-n_].parent_position:child_position_[v];
    }

    Failures prepare(std::optional<int> first,std::optional<int> second) const {
        if (first) check(*first);
        if (second) check(*second);
        Failures f;
        f.a=first.value_or(second.value_or(-1));
        if (first&&second&&*first!=*second) f.b=*second;
        if (f.b<0||root_[f.a]!=root_[f.b]) return f;
        const int p=tree_->lca(f.a,f.b),dep=tree_->depth(p);
        if (tree_->depth(f.a)-dep+tree_->depth(f.b)-dep!=2) return f;
        const int block=p==f.a?tree_->parent(f.b):(p==f.b?tree_->parent(f.a):p);
        const int width=cycles_[block-n_].length;
        if (!width) {
            f.joined_edges=1; // Shared bridge block.
        } else {
            f.cycle=block;
            f.lo=cycle_position(block,f.a);
            f.hi=cycle_position(block,f.b);
            if (f.lo>f.hi) std::swap(f.lo,f.hi);
            if (width==2) f.joined_edges=2; // Two parallel edges form a cycle.
            else if (f.hi-f.lo==1||f.hi-f.lo==width-1) f.joined_edges=1;
        }
        return f;
    }

    int count_components(const Failures& f) const {
        std::int64_t remaining_n=n_,remaining_m=edge_count_,remaining_cycles=cycle_count_;
        for (int vertex:{f.a,f.b}) if (vertex>=0) {
            --remaining_n;
            remaining_m-=degrees_[vertex];
            remaining_cycles-=cycle_degrees_[vertex];
        }
        remaining_m+=f.joined_edges;
        remaining_cycles+=f.cycle>=0;
        // Each remaining simple/parallel cycle contributes one to cycle rank.
        return static_cast<int>(remaining_n-remaining_m+remaining_cycles);
    }

    Loss loss_for(int u,int f) const {
        if (f<0||root_[u]!=root_[f]) return {};
        const auto [l,r]=tree_->subtree(f);
        const int p=tree_->position(u);
        if (p<l||p>=r) return {l,r,subtree_[f],false};
        const int child=tree_->ancestor(u,tree_->depth(u)-tree_->depth(f)-1);
        const auto [a,b]=tree_->subtree(child);
        return {a,b,subtree_[root_[u]]-subtree_[child],true};
    }

    Component component(int u,const Failures& f) const {
        if (u==f.a||u==f.b) return {};
        if (f.cycle>=0&&root_[u]==root_[f.a]) {
            const int block=f.cycle;
            const auto [l,r]=tree_->subtree(block);
            const int p=tree_->position(u);
            const int v=l<=p&&p<r
                ?tree_->ancestor(u,tree_->depth(u)-tree_->depth(block)-1):tree_->parent(block);
            if (v!=f.a&&v!=f.b) {
                // The tree can reach this cycle. Only the open arc between
                // its failed endpoints containing v belongs to u.
                const auto c=cycles_[block-n_];
                const int pos=cycle_position(block,v);
                const bool middle=f.lo<pos&&pos<f.hi;
                const auto* pref=prefix_.data()+c.prefix;
                const int count=middle?pref[f.hi]-pref[f.lo+1]:pref[c.length]-pref[f.hi+1]+pref[f.lo];
                return {count,int(middle),{},{}};
            }
        }
        const auto a=loss_for(u,f.a),b=loss_for(u,f.b);
        int count=subtree_[root_[u]];
        // Root the incidence tree conceptually at u. The two lost branches
        // are either disjoint, or the first failure hides the second.
        if (a.count&&b.count&&a.contains(tree_->position(f.b))) count-=a.count;
        else if (a.count&&b.count&&b.contains(tree_->position(f.a))) count-=b.count;
        else count-=a.count+b.count;
        return {count,-1,a,b};
    }

public:
    CactusVertexFailureIndex(int n,std::span<const std::pair<int,int>> edges):n_(n) {
        if (n<0) throw std::invalid_argument("negative cactus vertex-failure size");
        if (n==std::numeric_limits<int>::max())
            throw std::length_error("cactus vertex-failure synthetic root");
        const eez::daily::BlockCutForest bct(n,edges);
        const auto& blocks=bct.blocks();
        const auto room=static_cast<std::size_t>(std::numeric_limits<int>::max()-n);
        if (blocks.size()>=room) throw std::length_error("cactus vertex-failure incidence tree size");
        const int block_end=n+static_cast<int>(blocks.size());
        const int synthetic=block_end;
        edge_count_=static_cast<int>(edges.size());
        eez::daily::UnionFind uf(n);
        degrees_.resize(n);cycle_degrees_.resize(n);child_position_.assign(n,-1);
        std::vector<std::vector<std::pair<int,int>>> by_block(blocks.size());
        for (std::size_t i=0;i<edges.size();++i) {
            const auto [u,v]=edges[i];
            ++degrees_[u];++degrees_[v];
            uf.merge(u,v);
            by_block[bct.edge_blocks()[i]].push_back({u,v});
        }
        std::vector<std::pair<int,int>> incidence;
        incidence.reserve(block_end);
        for (int b=n;b<block_end;++b)
            for (int v:blocks[b-n]) incidence.emplace_back(b,v);
        root_.resize(n);
        for (int v=0;v<n;++v) {
            root_[v]=uf.leader(v);
            if (root_[v]==v) incidence.emplace_back(synthetic,v);
        }
        tree_.emplace(block_end+1,incidence,synthetic);
        subtree_.resize(block_end+1);
        std::fill_n(subtree_.begin(),n,1);
        for (auto i=block_end+1;i--;) {
            const int v=tree_->vertex_at(i),p=tree_->parent(v);
            if (p>=0) subtree_[p]+=subtree_[v];
        }

        cycles_.resize(blocks.size());
        std::vector<int> degree(n),neighbor0(n),neighbor1(n);
        for (int b=n;b<block_end;++b) {
            const auto& vs=blocks[b-n];
            const auto& e=by_block[b-n];
            if (vs.size()==1&&e.empty()) continue;
            if (vs.size()==2&&e.size()==1) continue;
            if (vs.size()<2||vs.size()!=e.size()) not_cactus();
            for (int v:vs) degree[v]=0;
            const auto add=[&](int v,int u) {
                if (degree[v]==0) neighbor0[v]=u;
                else if (degree[v]==1) neighbor1[v]=u;
                else not_cactus();
                ++degree[v];
            };
            for (const auto& [u,v]:e) {add(u,v);add(v,u);}
            for (int v:vs) if (degree[v]!=2) not_cactus();
            ++cycle_count_;
            auto& c=cycles_[b-n];
            c.prefix=prefix_.size();
            c.length=static_cast<int>(vs.size());
            prefix_.push_back(0);
            int prev=-1,v=vs.front();
            for (int i=0;i<c.length;++i) {
                if (i&&v==vs.front()) not_cactus();
                ++cycle_degrees_[v];
                const bool up=tree_->parent(b)==v;
                if (up) c.parent_position=i;
                else child_position_[v]=i;
                const int branch=up?subtree_[root_[v]]-subtree_[b]:subtree_[v];
                prefix_.push_back(prefix_.back()+branch);
                const int next=neighbor0[v]==prev?neighbor1[v]:neighbor0[v];
                prev=v;v=next;
            }
            if (v!=vs.front()) not_cactus();
            assert(c.parent_position>=0&&prefix_.back()==subtree_[root_[v]]);
        }
    }

    int size() const { return n_; }

    int components_after(std::optional<int> first={},std::optional<int> second={}) const {
        return count_components(prepare(first,second));
    }
    int component_size_after(int u,std::optional<int> first={},std::optional<int> second={}) const {
        check(u);
        return component(u,prepare(first,second)).size;
    }
    CactusVertexFailureAnswer query(int u,int v,std::optional<int> first={},
                                   std::optional<int> second={}) const {
        check(u);check(v);
        const auto f=prepare(first,second);
        const auto a=component(u,f),b=component(v,f);
        bool joined=false;
        if (a.size&&b.size&&root_[u]==root_[v]) {
            if (a.side>=0||b.side>=0) joined=a.side==b.side;
            else {
                const auto p=tree_->position(v);
                joined=!a.a.contains(p)&&!a.b.contains(p);
            }
        }
        return {joined,count_components(f),a.size,b.size};
    }
};

} // namespace eez::fast
