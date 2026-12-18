#include "../daily/graph/DirectedSimpleCycles.hpp"
#include "../daily/graph/GomoryHuTree.hpp"
#include "../daily/graph/MinimumFeedbackArcSet.hpp"
#include "../daily/graph/OfflineDynamicBipartite.hpp"
#include "../daily/tree/TreePathOrderStatistics.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <set>

using namespace eez::daily;
using P=std::pair<int,int>;

int main() {
    std::mt19937 gen(20261219);
    auto r=[&](int n) { return int(gen()%unsigned(n)); };
    for (int rep=0;rep<1450;++rep) {
        const int n=1+r(8);
        std::vector<UndirectedCutEdge> edges;
        for (int m=r(25);m--; ) edges.push_back({r(n),r(n),r(16)});
        GomoryHuTree t(n,edges);
        for (int a=0;a<n;++a) for (int b=a+1;b<n;++b) {
            long long best=std::numeric_limits<long long>::max();
            for (int mask=0;mask<(1<<n);++mask) if ((mask&(1<<a)) && !(mask&(1<<b))) {
                long long weight=0;
                for (auto [u,v,c]:edges) if (((mask>>u)^(mask>>v))&1) weight+=c;
                best=std::min(best,weight);
            }
            const auto cut=t.source_side(a,b);
            assert(t.cut_value(a,b)==best && cut && (*cut)[a] && !(*cut)[b]);
            long long weight=0;
            for (auto [u,v,c]:edges) if ((*cut)[u]!=(*cut)[v]) weight+=c;
            assert(weight==best);
        }
    }
    {
        const std::vector<UndirectedCutEdge> edges{ {0,1,std::numeric_limits<long long>::max()} };
        GomoryHuTree t(2,edges);
        assert(t.cut_value(0,1)==std::numeric_limits<long long>::max());
        assert(!t.cut_value(1,1));
    }
    for (int rep=0;rep<1100;++rep) {
        const int n=1+r(55);
        std::vector<int> a(n);
        for (int& x:a) x=r(30)-15;
        auto less=[&](int x,int y) { return rep%2 ? x>y : x<y; };
        std::vector<P> edges;
        std::vector<std::vector<int>> g(n);
        for (int u=1;u<n;++u) if (r(6)) { int v=r(u); edges.emplace_back(u,v);g[u].push_back(v);g[v].push_back(u); }
        TreePathOrderStatistics t(a,edges,less);
        for (int it=0;it<75;++it) {
            const int u=r(n),v=r(n);
            std::vector<int> p(n,-2),q{u};
            p[u]=-1;
            for (std::size_t i=0;i<q.size();++i)
                for (int w:g[q[i]]) if (p[w]==-2) { p[w]=q[i]; q.push_back(w); }
            std::vector<int> path;
            if (p[v]!=-2) for (int w=v;w!=-1;w=p[w]) path.push_back(a[w]);
            std::sort(path.begin(),path.end(),less);
            const int k=r(int(path.size())+2)-1;
            const auto expect=k>=0 && k<int(path.size()) ? std::optional{path[k]} : std::nullopt;
            assert(t.kth(u,v,k)==expect);
            int low=r(40)-20,high=r(40)-20;
            if (less(high,low)) std::swap(low,high);
            const auto lo=std::lower_bound(path.begin(),path.end(),low,less);
            const auto hi=std::lower_bound(path.begin(),path.end(),high,less);
            assert(t.count_less(u,v,high)==hi-path.begin());
            assert(t.count_between(u,v,low,high)==hi-lo);
        }
    }
    for (int rep=0;rep<1400;++rep) {
        const int n=1+r(17);
        std::vector<ActiveBipartiteEdge> e;
        for (int m=r(45);m--; ) {
            int a=r(20)-10,b=r(20)-10;
            if (a>b) std::swap(a,b);
            e.push_back({a,b,r(n),r(n)});
        }
        std::vector<TemporalParityQuery> q;
        for (int i=0;i<45;++i) q.push_back({r(26)-13,r(n),r(n)});
        q.push_back({0});
        const auto ans=offline_dynamic_bipartite(n,e,q);
        for (int i=0;i<int(q.size());++i) {
            auto [time,a,b]=q[i];
            std::vector<std::vector<int>> g(n);
            for (auto [l,h,u,v]:e) if (l<=time && time<h) { g[u].push_back(v); g[v].push_back(u); }
            std::vector<int> comp(n,-1),color(n);
            std::vector<bool> bad(n);
            int components=0,bad_count=0;
            for (int u=0;u<n;++u) if (comp[u]==-1) {
                std::vector<int> stack{u}; comp[u]=u; ++components;
                for (std::size_t j=0;j<stack.size();++j) for (int v:g[stack[j]]) {
                    int w=stack[j];
                    if (comp[v]==-1) { color[v]=1-color[w]; comp[v]=u; stack.push_back(v); }
                    else if (color[v]==color[w]) bad[u]=true;
                }
                bad_count+=int(bad[u]);
            }
            ParityStatus rel=ParityStatus::not_queried;
            if (a!=-1) {
                if (comp[a]!=comp[b]) rel=ParityStatus::disconnected;
                else if (bad[comp[a]]) rel=ParityStatus::inconsistent;
                else rel=color[a]==color[b] ? ParityStatus::same : ParityStatus::opposite;
            }
            assert(ans[i].components==components && ans[i].non_bipartite==bad_count);
            assert(ans[i].relation==rel && ans[i].bipartite()==(bad_count==0));
        }
    }
    for (int rep=0;rep<1250;++rep) {
        const int n=1+r(8);
        std::vector<std::vector<int>> g(n);
        std::vector<std::vector<bool>> edge(n,std::vector<bool>(n));
        for (int m=r(26);m--; ) {
            const int a=r(n),b=r(n);
            g[a].push_back(b); edge[a][b]=true;
        }
        std::set<std::vector<int>> expected,actual;
        for (int s=0;s<n;++s) {
            std::vector<int> path{s};
            auto dfs=[&](auto&& self,int mask)->void {
                if (edge[path.back()][s]) expected.insert(path);
                const int u=path.back();
                for (int v=s+1;v<n;++v) if (!(mask&(1<<v)) && edge[u][v]) {
                    path.push_back(v); self(self,mask|(1<<v)); path.pop_back();
                }
            };
            dfs(dfs,1<<s);
        }
        const bool done=enumerate_directed_simple_cycles(g,[&](auto path){
            assert(actual.emplace(path.begin(),path.end()).second);
            return true;
        });
        assert(done && expected==actual);
        int found=0;
        assert(enumerate_directed_simple_cycles(g,[&](auto){ ++found; return false; })==expected.empty());
        assert(found==!expected.empty());
    }
    for (int rep=0;rep<1250;++rep) {
        const int n=1+r(7);
        std::vector<FeedbackArcEdge> e;
        for (int m=r(22);m--; ) e.push_back({r(n),r(n),std::uint64_t(r(23))});
        std::vector<int> order(n),pos(n);
        std::iota(order.begin(),order.end(),0);
        auto evaluate=[&](const std::vector<int>& p) {
            for (int j=0;j<n;++j) pos[p[j]]=j;
            std::uint64_t cost=0;
            for (auto [a,b,w]:e) if (pos[a]>=pos[b]) cost+=w;
            return cost;
        };
        auto best=std::numeric_limits<std::uint64_t>::max();
        do { best=std::min(best,evaluate(order)); } while (std::next_permutation(order.begin(),order.end()));
        const auto got=minimum_feedback_arc_set(n,e);
        assert(got.cost==best && evaluate(got.order)==best);
        for (std::size_t i=0;i<e.size();++i)
            assert(std::binary_search(got.removed.begin(),got.removed.end(),i)==(pos[e[i].from]>=pos[e[i].to]));
    }
    {
        const int n=200000;
        std::vector<std::vector<int>> g(n);
        for (int v=1;v<n;++v) g[v-1].push_back(v);
        g.back().push_back(0);
        assert(!enumerate_directed_simple_cycles(std::move(g),[&](auto path){
            assert(path.size()==static_cast<std::size_t>(n));
            return false;
        }));
    }
    {
        const std::vector<FeedbackArcEdge> e{ {0,0,std::numeric_limits<std::uint64_t>::max()} };
        assert(minimum_feedback_arc_set(1,e).cost==std::numeric_limits<std::uint64_t>::max());
    }
}
