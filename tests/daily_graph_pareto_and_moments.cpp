#include "../daily/graph/MaximumDensitySubgraph.hpp"
#include "../daily/graph/ParetoShortestPaths.hpp"
#include "../daily/tree/OfflineSubtreeColorStatistics.hpp"
#include "../daily/tree/TreeDistanceMoments.hpp"
#include "../daily/tree/TreeIndependentSetSensitivity.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <map>
#include <numeric>
#include <random>
using namespace eez::daily;
using P=std::pair<int,int>;

int main() {
    std::mt19937 rng(706724);
    auto r=[&](int n) { return int(rng()%unsigned(n)); };
    for (int rep=0;rep<1450;++rep) {
        const int n=1+r(9);
        std::vector<DensityEdge> e;
        for (int m=r(25);m--; ) e.push_back({r(n),r(n),r(15)});
        long long p=0,q=1;
        for (int mask=1;mask<(1<<n);++mask) {
            int count=0; long long w=0;
            for (int u=0;u<n;++u) count+=bool(mask&(1<<u));
            for (auto [u,v,c]:e) if ((mask&(1<<u)) && (mask&(1<<v))) w+=c;
            if (w*q>p*count) { p=w;q=count; }
        }
        const auto got=maximum_density_subgraph(n,e);
        assert(got.numerator*q==p*got.denominator && std::gcd(got.numerator,got.denominator)==1);
        std::vector<bool> seen(n);
        for (int v:got.vertices) { assert(!seen.at(v));seen[v]=true; }
        long long w=0;
        for (auto [a,b,c]:e) if (seen[a] && seen[b]) w+=c;
        assert(!got.vertices.empty() && w*got.denominator==got.numerator*static_cast<long long>(got.vertices.size()));
    }
    for (int rep=0;rep<1550;++rep) {
        const int n=1+r(9),bound=r(12),s=r(n),width=bound+1;
        std::vector<ParetoPathEdge> e;
        for (int m=r(40);m--; ) e.push_back({r(n),r(n),std::uint64_t(r(7)),std::uint64_t(r(17))});
        constexpr int inf=900000;
        std::vector<int> dist(n*width,inf);
        dist[s*width]=0;
        for (int pass=0;pass<n*width;++pass) {
            const auto old=dist;
            for (auto [u,v,w,c]:e) for (int b=0;b+int(w)<=bound;++b) {
                auto& d=dist[v*width+b+int(w)];
                d=std::min(d,old[u*width+b]+int(c));
            }
        }
        const ParetoShortestPaths index(n,e,s,bound);
        for (int v=0;v<n;++v) {
            const auto got=index.frontier(v);
            int best=inf, j=0;
            for (int b=0;b<=bound;++b) {
                if (dist[v*width+b]<best) {
                    best=dist[v*width+b];
                    assert(j<int(got.size()) && got[j].resource==unsigned(b) && got[j].cost==unsigned(best));
                    const auto path=index.route(got[j++].handle);
                    assert(path.vertices.front()==s && path.vertices.back()==v && path.vertices.size()==path.edges.size()+1);
                    std::uint64_t cost=0,used=0;
                    for (std::size_t i=0;i<path.edges.size();++i) {
                        const auto [x,y,w,c]=e.at(path.edges[i]);
                        assert(x==path.vertices[i] && y==path.vertices[i+1]);
                        used+=w;cost+=c;
                    }
                    assert(cost==unsigned(best) && used==unsigned(b));
                }
                const auto a=index.best_with_budget(v,b);
                assert(bool(a)==(best!=inf));
                if (a) assert(a->cost==unsigned(best));
            }
            assert(j==int(got.size()));
        }
    }
    {
        constexpr auto max=std::numeric_limits<std::uint64_t>::max();
        std::vector<ParetoPathEdge> e{ {0,1,max,max},{1,2,1,0},{0,2,0,0} };
        ParetoShortestPaths index(3,e,0,max);
        assert(index.best_with_budget(1,max)->cost==max && index.frontier(2).size()==1);
    }
    for (int rep=0;rep<1200;++rep) {
        const int n=1+r(15);
        std::vector<std::vector<P>> g(n);
        std::vector<MomentTreeEdge> e;
        std::vector<std::int64_t> mass(n);
        for (auto& m:mass) m=r(11)-5;
        for (int v=1;v<n;++v) if (r(6)) {
            const int u=r(v),d=r(8); e.push_back({u,v,d}); g[u].emplace_back(v,d); g[v].emplace_back(u,d);
        }
        const auto got=tree_distance_moments<std::int64_t>(mass,e,4);
        for (int v=0;v<n;++v) {
            std::vector<int> d(n,-1),todo{v}; d[v]=0;
            for (std::size_t i=0;i<todo.size();++i) for (auto [u,w]:g[todo[i]]) if (d[u]<0) {
                d[u]=d[todo[i]]+w;todo.push_back(u);
            }
            std::vector<std::int64_t> want(5);
            for (int u=0;u<n;++u) if (d[u]>=0) {
                std::int64_t p=1;
                for (auto& x:want) { x+=mass[u]*p; p*=d[u]; }
            }
            assert(got[v]==want);
        }
    }
    for (int rep=0;rep<1350;++rep) {
        const int n=1+r(49);
        std::vector<int> p(n,-1),a(n),perm(n);
        std::iota(perm.begin(),perm.end(),0); std::shuffle(perm.begin(),perm.end(),rng);
        for (int i=1;i<n;++i) if (r(6)) p[perm[i]]=perm[r(i)];
        for (int& x:a) x=r(11)-5;
        std::vector<SubtreeColorQuery> q;
        for (int i=0;i<55;++i) q.push_back({r(n),1+r(n+4)});
        const auto got=offline_subtree_color_statistics(p,a,q);
        for (int i=0;i<int(q.size());++i) {
            auto [target,k]=q[i];
            std::map<int,int> freq;
            for (int v=0;v<n;++v) for (int u=v;u!=-1;u=p[u]) if (u==target) { ++freq[a[v]]; break; }
            int at=0,max=0;
            for (auto [color,count]:freq) { (void)color;at+=count>=k;max=std::max(max,count); }
            assert(got[i].distinct==int(freq.size()) && got[i].max_frequency==max && got[i].at_least_threshold==at);
        }
    }
    for (int rep=0;rep<1450;++rep) {
        const int n=1+r(11);
        constexpr auto low=std::numeric_limits<std::int64_t>::min();
        std::vector<P> e;
        std::vector<std::int64_t> w(n),yes(n,low),no(n,low);
        for (int i=1;i<n;++i) if (r(6)) e.emplace_back(i,r(i));
        for (auto& x:w) x=r(53)-26;
        std::int64_t best=0;
        for (int mask=0;mask<(1<<n);++mask) {
            bool ok=true;
            for (auto [a,b]:e) if ((mask&(1<<a)) && (mask&(1<<b))) ok=false;
            if (!ok) continue;
            std::int64_t value=0;
            for (int i=0;i<n;++i) if (mask&(1<<i)) value+=w[i];
            best=std::max(best,value);
            for (int i=0;i<n;++i) {
                auto& want=(mask&(1<<i)) ? yes[i] : no[i];
                want=std::max(want,value);
            }
        }
        const TreeIndependentSetSensitivity index(w,e);
        assert(index.optimum()==best);
        for (int i=0;i<n;++i) for (bool pin:{false,true}) {
            const auto got=index.witness(P{i,int(pin)});
            assert(index.pinned_value(i,pin)==(pin ? yes[i] : no[i]));
            std::int64_t value=0;
            std::vector<bool> seen(n);
            for (int v:got.vertices) { assert(!seen.at(v)); seen[v]=true; value+=w[v]; }
            for (auto [a,b]:e) assert(!seen[a] || !seen[b]);
            assert(seen[i]==pin && got.weight==value && value==(pin ? yes[i] : no[i]));
        }
    }
    {
        const int n=200000;
        std::vector<int> parent(n),color(n,1);
        std::iota(parent.begin(),parent.end(),-1);
        const std::vector<SubtreeColorQuery> q{ {0,n},{n-1,2} };
        const auto a=offline_subtree_color_statistics(parent,color,q);
        assert(a[0].at_least_threshold==1 && a[0].max_frequency==n && a[1].at_least_threshold==0);
    }
}
