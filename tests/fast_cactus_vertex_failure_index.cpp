#include "../fast/graph/CactusVertexFailureIndex.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {
using Edge=std::pair<int,int>;
using Opt=std::optional<int>;
struct Components { std::vector<int> component,size; };

Components brute(int n,const std::vector<Edge>& edges,Opt a,Opt b) {
    std::vector<std::vector<int>> graph(n);
    for (const auto& [u,v]:edges) {
        if (u==a||v==a||u==b||v==b) continue;
        graph[u].push_back(v);graph[v].push_back(u);
    }
    Components answer{std::vector<int>(n,-1),{}};
    std::vector<int> q;
    for (int s=0;s<n;++s) if (s!=a&&s!=b&&answer.component[s]<0) {
        const auto i=static_cast<int>(answer.size.size());
        answer.component[s]=i;
        q={s};
        for (std::size_t j=0;j<q.size();++j)
            for (int v:graph[q[j]]) if (answer.component[v]<0) {
                answer.component[v]=i;
                q.push_back(v);
            }
        answer.size.push_back(static_cast<int>(q.size()));
    }
    return answer;
}

bool simple_cactus(int n,const std::vector<Edge>& edges) {
    std::vector<std::vector<std::pair<int,std::size_t>>> graph(n);
    for (std::size_t i=0;i<edges.size();++i) {
        const auto [u,v]=edges[i];
        graph[u].emplace_back(v,i);graph[v].emplace_back(u,i);
    }
    // A simple graph is a cactus exactly when every edge has at most
    // one alternative simple path between its endpoints.
    for (std::size_t i=0;i<edges.size();++i) {
        const auto [u,v]=edges[i];
        int paths=0;
        const auto walk=[&](auto&& self,int x,unsigned used)->void {
            if (x==v) {++paths;return;}
            if (paths>1) return;
            for (const auto& [y,id]:graph[x])
                if (id!=i&&!(used&(1u<<y))) self(self,y,used|(1u<<y));
        };
        walk(walk,u,1u<<u);
        if (paths>1) return false;
    }
    return true;
}

std::size_t check(const CactusVertexFailureIndex& index,int n,const std::vector<Edge>& e,
                  Opt a,Opt b,bool full,std::mt19937_64& rng) {
    const auto ref=brute(n,e,a,b);
    const int groups=static_cast<int>(ref.size.size());
    assert(index.components_after(a,b)==groups);
    const auto verify=[&](int u,int v) {
        const int x=ref.component[u],y=ref.component[v];
        const int sx=x<0?0:ref.size[x],sy=y<0?0:ref.size[y];
        assert((index.query(u,v,a,b)==CactusVertexFailureAnswer{x>=0&&x==y,groups,sx,sy}));
        assert(index.component_size_after(u,a,b)==sx);
    };
    std::size_t trials=0;
    if (full) {
        for (int u=0;u<n;++u) for (int v=0;v<n;++v) {verify(u,v);++trials;}
    } else if (n) {
        for (int i=0;i<25;++i) {
            const int u=i%5==0&&a?*a:static_cast<int>(rng()%n);
            const int v=i%5==0&&b?*b:static_cast<int>(rng()%n);
            verify(u,v);
            ++trials;
        }
    }
    return trials;
}

template<class Error,class F>
void throws(F f) {
    try { f();assert(false); }
    catch (const Error&) {}
}

void boundary_tests() {
    const CactusVertexFailureIndex none(0,{});
    assert(none.size()==0&&none.components_after()==0);
    throws<std::out_of_range>([&]{(void)none.query(0,0);});
    throws<std::out_of_range>([&]{(void)none.components_after(0);});
    throws<std::invalid_argument>([]{const CactusVertexFailureIndex x(-1,{});});
    throws<std::length_error>([]{const CactusVertexFailureIndex x(std::numeric_limits<int>::max(),{});});
    const Edge bad[]{{0,4}},loop[]{{0,0}},parallel[]{{0,1},{1,0},{0,1}},
               chord[]{{0,1},{1,2},{2,3},{3,0},{0,2}};
    throws<std::out_of_range>([&]{const CactusVertexFailureIndex x(4,bad);});
    throws<std::invalid_argument>([&]{const CactusVertexFailureIndex x(2,loop);});
    throws<std::invalid_argument>([&]{const CactusVertexFailureIndex x(2,parallel);});
    throws<std::invalid_argument>([&]{const CactusVertexFailureIndex x(4,chord);});

    std::vector<Edge> e{{0,1},{1,2},{2,3},{3,0},{0,4},{2,5},{5,6},{6,5}};
    const CactusVertexFailureIndex g(8,e);
    assert((g.query(1,3,0,2)==CactusVertexFailureAnswer{false,5,1,1}));
    assert((g.query(3,3,0,2)==CactusVertexFailureAnswer{true,5,1,1}));
    assert((g.query(0,5,0,2)==CactusVertexFailureAnswer{false,5,0,2}));
    assert((g.query(1,3,0,0)==g.query(1,3,0)));
    assert((g.query(1,3,std::nullopt,0)==g.query(1,3,0)));
    assert((g.query(1,3,5,6)==CactusVertexFailureAnswer{true,2,5,5}));
    assert((g.query(7,7,7,7)==CactusVertexFailureAnswer{false,1,0,0}));
    throws<std::out_of_range>([&]{(void)g.query(7,8);});
    throws<std::out_of_range>([&]{(void)g.query(0,0,0,8);});
    throws<std::out_of_range>([&]{(void)g.component_size_after(8);});
    throws<std::out_of_range>([&]{(void)g.components_after(-1);});
    const auto old=g.query(2,4,1,3);e.clear();
    assert(old==g.query(2,4,1,3));
}

std::size_t structured() {
    constexpr int k=61000,n=2*k;
    std::vector<Edge> e;
    for (int u=0;u<k;++u) {
        e.emplace_back(u,(u+1)%k);
        e.emplace_back(u,k+u);
    }
    const CactusVertexFailureIndex g(n,e);
    assert((g.query(0,0)==CactusVertexFailureAnswer{true,1,n,n}));
    assert((g.query(k,k,0)==CactusVertexFailureAnswer{true,2,1,1}));
    assert((g.query(2,k+2,0)==CactusVertexFailureAnswer{true,2,n-2,n-2}));
    std::mt19937_64 rng(222223);
    for (int i=0;i<9000;++i) {
        int a=static_cast<int>(rng()%k),b=static_cast<int>(rng()%k);
        if (i%11==0) b=(a+1)%k;
        if (a==b) b=(b+1)%k;
        if (a>b) std::swap(a,b);
        const int inner=b-a-1,outer=k-2-inner;
        const int components=2+(inner>0)+(outer>0);
        const auto label=[&](int u) {
            if (u==a||u==b) return std::pair{-1,0};
            if (u==k+a||u==k+b) return std::pair{u,1};
            const int v=u%k;
            return a<v&&v<b ? std::pair{0,2*inner}:std::pair{1,2*outer};
        };
        const int u=i%8==0?k+a:static_cast<int>(rng()%n);
        const int v=i%9==0?b:static_cast<int>(rng()%n);
        const auto [x,sz_u]=label(u);
        const auto [y,sz_v]=label(v);
        assert((g.query(u,v,a,b)==CactusVertexFailureAnswer{x>=0&&x==y,components,sz_u,sz_v}));
    }
    return 9000;
}

} // namespace

int main() {
    boundary_tests();
    std::size_t checks=structured();
    std::mt19937_64 rng(222220);
    for (int n=0;n<=5;++n) {
        std::vector<Edge> possible;
        for (int u=0;u<n;++u) for (int v=u+1;v<n;++v) possible.emplace_back(u,v);
        for (unsigned mask=0;mask<(1u<<possible.size());++mask) {
            std::vector<Edge> e;
            for (std::size_t i=0;i<possible.size();++i) if ((mask>>i)&1) e.push_back(possible[i]);
            if (!simple_cactus(n,e)) {
                throws<std::invalid_argument>([&]{const CactusVertexFailureIndex x(n,e);});
                continue;
            }
            const CactusVertexFailureIndex x(n,e);
            checks+=check(x,n,e,{},{},true,rng);
            for (int a=0;a<n;++a) for (int b=a;b<n;++b)
                checks+=check(x,n,e,a,b,true,rng);
        }
    }
    for (int rep=0;rep<1900;++rep) {
        const int n=1+static_cast<int>(rng()%95);
        std::vector<Edge> e;
        for (int next=1;next<n;) {
            if (rng()%5==0) {++next;continue;}
            const int anchor=static_cast<int>(rng()%next);
            const int width=std::min(n-next,1+static_cast<int>(rng()%6));
            int parent=anchor;
            for (int i=0;i<width;++i) {e.emplace_back(parent,next);parent=next++;}
            if (width>1||rng()%3==0) e.emplace_back(parent,anchor);
        }
        std::shuffle(e.begin(),e.end(),rng);
        const CactusVertexFailureIndex x(n,e);
        assert(x.size()==n);
        for (int i=0;i<26;++i) {
            const auto a=i%5==0?Opt{}:Opt(static_cast<int>(rng()%n));
            const auto b=i%4==0?Opt{}:Opt(static_cast<int>(rng()%n));
            checks+=check(x,n,e,a,b,false,rng);
        }
    }
    std::cout<<checks<<" exact cactus two-failure connectivity/component-size checks\n";
}
