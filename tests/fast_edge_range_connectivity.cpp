#include "../fast/graph/EdgeRangeConnectivity.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <random>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {

struct Colors {
    std::vector<int> component,color;
    std::vector<bool> bad;
};

Colors independent_coloring(int n,std::span<const EdgeRangeParityEdge> edges) {
    std::vector<std::vector<std::pair<int,bool>>> adj(n);
    for (auto [u,v,p]:edges) {
        adj[u].emplace_back(v,p);
        adj[v].emplace_back(u,p);
    }
    Colors out{std::vector<int>(n,-1),std::vector<int>(n,-1),{}};
    std::vector<int> bfs;
    for (int v=0;v<n;++v) if (out.component[v]<0) {
        bfs={v};
        const int id=static_cast<int>(out.bad.size());
        out.component[v]=id; out.color[v]=0;
        bool bad=false;
        for (std::size_t i=0;i<bfs.size();++i) {
            const int u=bfs[i];
            for (const auto& [x,p]:adj[u]) {
                const int c=out.color[u]^p;
                if (out.component[x]<0) {
                    out.color[x]=c;out.component[x]=id;bfs.push_back(x);
                } else if (out.color[x]!=c) bad=true;
            }
        }
        out.bad.push_back(bad);
    }
    return out;
}

EdgeRangeParityStats stats(int n,std::size_t width,const Colors& c) {
    const int components=static_cast<int>(c.bad.size()), rank=n-components;
    return {{components,rank,width-static_cast<std::size_t>(rank)},
            static_cast<int>(std::count(c.bad.begin(),c.bad.end(),true))};
}

EdgeRangeParityRelation relation(const Colors& c,int u,int v) {
    using R=EdgeRangeParityRelation;
    if (c.component[u]!=c.component[v]) return R::disconnected;
    if (c.bad[c.component[u]]) return R::inconsistent;
    return c.color[u]==c.color[v]?R::same:R::opposite;
}

struct Counts { std::size_t windows{},endpoint_queries{},cutoffs{}; };

void check(int n,const std::vector<EdgeRangeParityEdge>& e,
           const std::vector<EdgeRangeEndpointQuery>& q,Counts& tested,bool check_all_cutoffs) {
    std::vector<EdgeRangeEdge> plain;
    for (const auto [u,v,p]:e) { (void)p;plain.push_back({u,v}); }
    const EdgeRangeConnectivityIndex graph(n,plain);
    const EdgeRangeParityIndex signed_graph(n,e);
    assert(graph.size()==e.size()&&signed_graph.size()==e.size());
    const auto connected=edge_range_connected(n,plain,q);
    const auto parity=edge_range_parity_relations(n,e,q);
    const auto view=std::span<const EdgeRangeParityEdge>(e);
    for (std::size_t i=0;i<q.size();++i) {
        const auto [l,r,u,v]=q[i];
        const auto colors=independent_coloring(n,view.subspan(l,r-l));
        const auto expect=stats(n,r-l,colors);
        assert(graph.query(l,r)==expect.graph&&signed_graph.query(l,r)==expect);
        assert(connected[i]==(colors.component[u]==colors.component[v]));
        assert(parity[i]==relation(colors,u,v));
        assert(graph.query(l,r).acyclic()==(expect.graph.cycle_rank==0));
        assert(signed_graph.query(l,r).consistent()==(expect.inconsistent_components==0));
        ++tested.windows;
        tested.endpoint_queries+=2;
    }
    if (check_all_cutoffs) for (std::size_t i=0;i<e.size();++i) {
        std::optional<std::size_t> last;
        const auto [u,v,p]=e[i];
        (void)p;
        for (std::size_t l=0;l<=i;++l) {
            const auto colors=independent_coloring(n,view.subspan(l,i-l));
            if (colors.component[u]==colors.component[v]) last=l;
        }
        assert(graph.last_redundant_left(i)==last);
        ++tested.cutoffs;
    }
}

template<class Error,class F>
void throws(F f) {
    try { f();assert(false); }
    catch (const Error&) {}
}

void boundaries() {
    const EdgeRangeConnectivityIndex nothing(0,{});
    const EdgeRangeParityIndex no_constraints(0,{});
    assert(nothing.size()==0&&(nothing.query(0,0)==EdgeRangeConnectivityStats{0,0,0}));
    assert(no_constraints.query(0,0).consistent());
    assert(edge_range_connected(0,{},{}).empty());
    assert(edge_range_parity_relations(0,{},{}).empty());
    const EdgeRangeParityIndex isolated(111,{});
    assert(isolated.query(0,0).graph.components==111);
    const EdgeRangeEndpointQuery stops[]{{0,0,0,0},{0,0,0,2}};
    assert((edge_range_connected(3,{},stops)==std::vector<bool>{true,false}));
    using R=EdgeRangeParityRelation;
    assert((edge_range_parity_relations(3,{},stops)==std::vector<R>{R::same,R::disconnected}));

    const EdgeRangeEdge edge[]{{0,1}};
    const EdgeRangeParityEdge opposite[]{{0,1,true}};
    const EdgeRangeEndpointQuery bad_v[]{{0,0,1,2}},bad_l[]{{1,0,0,0}},bad_r[]{{0,2,0,0}};
    throws<std::invalid_argument>([] { const EdgeRangeConnectivityIndex x(-1,{}); });
    throws<std::invalid_argument>([] { const EdgeRangeParityIndex x(-1,{}); });
    throws<std::out_of_range>([&] { const EdgeRangeConnectivityIndex x(1,edge); });
    throws<std::out_of_range>([&] { const EdgeRangeParityIndex x(1,opposite); });
    throws<std::out_of_range>([&] { (void)nothing.last_redundant_left(0); });
    throws<std::out_of_range>([&] { (void)nothing.query(1,0); });
    throws<std::out_of_range>([&] { (void)no_constraints.query(0,1); });
    throws<std::out_of_range>([&] { (void)edge_range_connected(2,edge,bad_v); });
    throws<std::out_of_range>([&] { (void)edge_range_connected(2,edge,bad_l); });
    throws<std::out_of_range>([&] { (void)edge_range_parity_relations(2,opposite,bad_v); });
    throws<std::out_of_range>([&] { (void)edge_range_parity_relations(2,opposite,bad_r); });
    const int limit=std::numeric_limits<int>::max();
    const EdgeRangeConnectivityIndex many_isolated(limit,{});
    assert(many_isolated.query(0,0).components==limit);
    throws<std::length_error>([&] { const EdgeRangeConnectivityIndex x(limit,edge); });
    throws<std::length_error>([&] { const EdgeRangeParityIndex x(limit/2+1,{}); });

    // Two separate contradictions, then joined into one; loops with p=0
    // still increase ordinary cycle rank but never cause a contradiction.
    Counts count;
    const std::vector<EdgeRangeParityEdge> multi{
        {0,0,true},{1,1,false},{2,3,true},{2,3,false},{0,2,false},{1,3,true}
    };
    std::vector<EdgeRangeEndpointQuery> q;
    for (std::size_t r=0;r<=multi.size();++r) for (std::size_t l=0;l<=r;++l)
        for (int u=0;u<5;++u) for (int v=0;v<5;++v) q.push_back({l,r,u,v});
    std::reverse(q.begin(),q.end());
    check(5,multi,q,count,true);
}

void structured_stress(Counts& tested) {
    constexpr std::size_t w=25012,m=5*w;
    constexpr int n=static_cast<int>(w+1);
    std::vector<EdgeRangeEdge> plain;
    std::vector<EdgeRangeParityEdge> parity;
    for (std::size_t i=0;i<m;++i) {
        const auto u=static_cast<int>(i%w);
        plain.push_back({u,u+1});
        parity.push_back({u,u+1,true});
    }
    const EdgeRangeConnectivityIndex graph(n,plain);
    const EdgeRangeParityIndex signed_graph(n,parity);
    std::mt19937_64 rng(221754);
    std::vector<EdgeRangeEndpointQuery> q;
    for (int i=0;i<12000;++i) {
        auto l=rng()%(m+1),r=rng()%(m+1);
        if (l>r) std::swap(l,r);
        if (i%3==0) r=std::min(m,l+r%w);
        if (i%13==0) r=l;
        q.push_back({l,r,static_cast<int>(rng()%n),static_cast<int>(rng()%n)});
    }
    const auto c=edge_range_connected(n,plain,q);
    const auto p=edge_range_parity_relations(n,parity,q);
    using R=EdgeRangeParityRelation;
    for (std::size_t i=0;i<q.size();++i) {
        const auto [l,r,u,v]=q[i];
        const auto count=std::min(w,r-l);
        const EdgeRangeConnectivityStats expected{n-static_cast<int>(count),static_cast<int>(count),r-l-count};
        assert(graph.query(l,r)==expected);
        assert((signed_graph.query(l,r)==EdgeRangeParityStats{expected,0}));
        const std::size_t a=std::min(u,v),b=std::max(u,v),start=l%w;
        const bool connected=u==v||r-l>=w||(start+r-l<=w
            ?a>=start&&b<=start+r-l
            :a>=start||b<=start+r-l-w);
        assert(c[i]==connected);
        const auto rel=!connected?R::disconnected:((b-a)%2?R::opposite:R::same);
        assert(p[i]==rel);
        ++tested.windows;
        tested.endpoint_queries+=2;
    }
    for (std::size_t i=0;i<m;++i) {
        assert(graph.last_redundant_left(i)==(i<w?std::nullopt:std::optional<std::size_t>{i-w}));
        ++tested.cutoffs;
    }

    // A late contradiction forces the full lifted index even though every
    // earlier window remains consistent. This also reaches long rank words.
    const int at=static_cast<int>(w/2);
    parity.push_back({at,at,true});
    const EdgeRangeParityIndex late(n,parity);
    for (std::size_t i=0;i<q.size();i+=6) {
        const auto [l,r,u,v]=q[i];
        (void)u;(void)v;
        assert(late.query(l,r)==signed_graph.query(l,r));
        auto to_end=graph.query(l,m);
        ++to_end.cycle_rank;
        assert((late.query(l,m+1)==EdgeRangeParityStats{to_end,1}));
        tested.windows+=2;
    }
    const EdgeRangeEndpointQuery last[]{ {m,m+1,at,at}, {m,m+1,at,at+1}, {0,m+1,0,n-1} };
    assert((edge_range_parity_relations(n,parity,last)==
        std::vector<R>{R::inconsistent,R::disconnected,R::inconsistent}));
    tested.endpoint_queries+=3;
}

} // namespace

int main() {
    boundaries();
    Counts checked;
    for (int n=1;n<=3;++n) {
        std::vector<EdgeRangeParityEdge> opts;
        for (int u=0;u<n;++u) for (int v=u;v<n;++v)
            for (bool p:{false,true}) opts.push_back({u,v,p});
        const std::size_t limit=n==3?3:4;
        for (std::size_t m=0,sets=1;m<=limit;++m,sets*=opts.size())
            for (std::size_t id=0;id<sets;++id) {
                auto k=id;
                std::vector<EdgeRangeParityEdge> edges;
                for (std::size_t i=0;i<m;++i) { edges.push_back(opts[k%opts.size()]);k/=opts.size(); }
                std::vector<EdgeRangeEndpointQuery> q;
                for (std::size_t r=0;r<=m;++r) for (std::size_t l=0;l<=r;++l) {
                    const int u=static_cast<int>((l+id)%n),v=static_cast<int>((r+id)%n);
                    q.push_back({l,r,u,v});
                }
                check(n,edges,q,checked,true);
            }
    }
    std::mt19937_64 rng(221104);
    for (int rep=0;rep<1650;++rep) {
        const int n=1+static_cast<int>(rng()%90);
        const std::size_t m=rng()%110;
        std::vector<EdgeRangeParityEdge> e;
        for (std::size_t i=0;i<m;++i) {
            const int u=static_cast<int>(rng()%n);
            const int v=rep%5?static_cast<int>(rng()%n):u;
            e.push_back({u,v,bool(rng()%2)});
        }
        std::vector<EdgeRangeEndpointQuery> q;
        for (int i=0;i<70;++i) {
            auto l=rng()%(m+1),r=rng()%(m+1);
            if (l>r) std::swap(l,r);
            const int u=static_cast<int>(rng()%n),v=static_cast<int>(rng()%n);
            q.push_back({l,r,u,v});
        }
        check(n,e,q,checked,rep<190);
    }
    structured_stress(checked);
    std::cout<<checked.windows<<" exact windows, "<<checked.endpoint_queries
             <<" endpoint answers, "<<checked.cutoffs<<" redundancy thresholds\n";
}
