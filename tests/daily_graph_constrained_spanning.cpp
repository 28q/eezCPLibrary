#include "../daily/graph/ShortestPathCriticality.hpp"
#include "../daily/graph/KBestSpanningTrees.hpp"
#include "../daily/tree/SignedMaximumTreePath.hpp"
#include "../daily/tree/TreeMassPartition.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <vector>
using namespace eez::daily;
using W=std::int64_t;
int main() {
    std::mt19937 rng(56987);
    auto r=[&](unsigned n){return static_cast<int>(rng()%n);};
    for(int it=0;it<1800;++it) {
        const int n=1+r(8),m=r(24),s=r(n),inf=1000;
        std::vector<CriticalShortestArc> e;
        for(int j=0;j<m;++j) e.push_back({r(n),r(n),r(6)});
        ShortestPathCriticality p(n,e,s);
        auto dist=[&](int vertex,int edge) {
            std::vector<int> d(n,inf);
            if(vertex!=s) d[s]=0;
            for(int j=0;j<n;++j) for(int k=0;k<m;++k) {
                auto [u,v,w]=e[k];
                if(k!=edge && u!=vertex && v!=vertex) d[v]=std::min(d[v],d[u]+static_cast<int>(w));
            }
            return d;
        };
        auto d=dist(-1,-1);
        for(int v=0;v<n;++v) {
            auto list=p.requirements(v);
            assert(bool(list)==(d[v]!=inf));
            assert(p.distance(v).value_or(inf)==d[v]);
            for(int u=0;u<n;++u) {
                const bool req=d[v]!=inf&&dist(u,-1)[v]>d[v];
                assert(p.vertex_required(v,u)==req);
                if(list) assert((std::find(list->vertices.begin(),list->vertices.end(),u)!=list->vertices.end())==req);
            }
            for(int j=0;j<m;++j) {
                const bool req=d[v]!=inf&&dist(-1,j)[v]>d[v];
                assert(p.edge_required(v,j)==req);
                if(list) assert((std::find(list->edges.begin(),list->edges.end(),j)!=list->edges.end())==req);
            }
        }
    }
    for(int it=0;it<1600;++it) {
        const int n=1+r(10);
        std::vector<TreeLengthEdge> e;
        std::vector<MassCutEdge> ce;
        std::vector<W> w(n);
        std::vector<std::size_t> mass(n);
        for(int i=0;i<n;++i) {
            if(i && r(4)) {
                const int p=r(i);
                e.push_back({i,p,r(41)-20});
                ce.push_back({i,p,static_cast<std::uint64_t>(r(12))});
            }
            w[i]=r(41)-20; mass[i]=r(5);
        }
        W best=-2000;
        for(int s=0;s<n;++s) {
            auto dfs=[&](auto self,int u,int p,W val)->void {
                val+=w[u];best=std::max(best,val);
                for(auto [a,b,c]:e) {
                    if(a==u && b!=p) self(self,b,u,val+c);
                    if(b==u && a!=p) self(self,a,u,val+c);
                }
            };
            dfs(dfs,s,-1,0);
        }
        auto path=maximum_signed_tree_path(w,e);
        assert(path && path->weight==best && path->vertices.size()==path->edges.size()+1);
        W val=0;
        std::set<int> seen;
        for(int v:path->vertices) { assert(seen.insert(v).second);val+=w[v]; }
        for(std::size_t i=0;i<path->edges.size();++i) {
            auto [a,b,c]=e.at(path->edges[i]);
            assert((a==path->vertices[i] && b==path->vertices[i+1]) ||
                   (b==path->vertices[i] && a==path->vertices[i+1]));
            val+=c;
        }
        assert(val==best);
        const auto cap=static_cast<std::size_t>(r(14));
        auto oracle=[&](unsigned cut,std::vector<int>* out)->std::uint64_t {
            std::vector<int> label(n);std::iota(label.begin(),label.end(),0);
            std::uint64_t cost=0;
            for(std::size_t i=0;i<ce.size();++i) {
                auto [a,b,c]=ce[i];
                if(cut>>i&1U) cost+=c;
                else { const int x=label[a],y=label[b];for(int& z:label) if(z==x) z=y; }
            }
            std::vector<std::size_t> sums(n);
            for(int i=0;i<n;++i) {
                sums[label[i]]+=mass[i];
                if(sums[label[i]]>cap) return 10000;
            }
            if(out) *out=label;
            return cost;
        };
        std::uint64_t opt=10000;
        for(unsigned subset=0;subset<(1U<<ce.size());++subset) opt=std::min(opt,oracle(subset,nullptr));
        auto part=partition_tree_mass(mass,ce,cap);
        assert(bool(part)==(opt!=10000));
        if(part) {
            unsigned cut=0;
            for(auto x:part->cut_edges) {assert(!(cut>>x&1U));cut|=1U<<x;}
            std::vector<int> label;
            assert(part->cost==opt && oracle(cut,&label)==opt);
            for(int i=0;i<n;++i) for(int j=0;j<n;++j)
                assert((label[i]==label[j])==(part->component[i]==part->component[j]));
        }
    }
    for(int it=0;it<2100;++it) {
        const int n=1+r(6),m=r(12),k=r(26);
        std::vector<KruskalEdge> e;
        for(int i=0;i<m;++i) e.push_back({r(n),r(n),r(21)-10});
        auto weight=[&](unsigned subset)->std::optional<W> {
            if(std::popcount(subset)!=n-1) return std::nullopt;
            std::vector<int> label(n);std::iota(label.begin(),label.end(),0);
            W w=0;
            for(int j=0;j<m;++j) if(subset>>j&1U) {
                auto [u,v,c]=e[j];
                const int a=label[u],b=label[v];
                if(a==b) return std::nullopt;
                for(int& x:label) if(x==a) x=b;
                w+=c;
            }
            return w;
        };
        std::vector<W> expected;
        for(unsigned mask=0;mask<(1U<<m);++mask) if(auto x=weight(mask)) expected.push_back(*x);
        std::sort(expected.begin(),expected.end());
        expected.resize(std::min(expected.size(),static_cast<std::size_t>(k)));
        const auto got=k_best_spanning_trees(n,e,k);
        assert(got.size()==expected.size());
        std::set<unsigned> seen;
        for(std::size_t j=0;j<got.size();++j) {
            unsigned mask=0;
            for(auto id:got[j].edges) { assert(id<e.size() && !(mask>>id&1U));mask|=1U<<id; }
            assert(seen.insert(mask).second && weight(mask)==got[j].weight && got[j].weight==expected[j]);
        }
    }
    constexpr W high=std::numeric_limits<W>::max(),low=std::numeric_limits<W>::min();
    const std::vector<W> weights{-high,high};
    const std::vector<TreeLengthEdge> lengths{{0,1,high}};
    assert(maximum_signed_tree_path(weights,lengths)->weight==high);
    const std::vector<KruskalEdge> edges{{0,1,high},{1,2,high},{2,3,low}};
    assert(k_best_spanning_trees(4,edges,3).at(0).weight==high-1);
    assert(!maximum_signed_tree_path({},{}));
    assert(partition_tree_mass({}, {}, 0)->component.empty());
    assert(k_best_spanning_trees(0,{},4).size()==1);
}
