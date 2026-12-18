#include "../daily/graph/BatchEdgeFailureConnectivity.hpp"
#include "../daily/graph/CanonicalShortestRoutes.hpp"
#include "../daily/graph/CriticalPathSchedule.hpp"
#include "../daily/tree/TreeDiameterPartition.hpp"
#include "../daily/tree/TreeRadiusCover.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <tuple>
using namespace eez::daily;
using P=std::pair<int,int>;
using W=std::uint64_t;

int main() {
    std::mt19937 rng(2017578);
    auto r=[&](int n) { return int(rng()%unsigned(n)); };
    for (int rep=0;rep<1350;++rep) {
        const int n=1+r(18),m=1+r(31);
        std::vector<P> e;
        for (int i=0;i<m;++i) e.emplace_back(r(n),r(n));
        std::vector<BatchEdgeFailureQuery> qs;
        for (int i=0;i<45;++i) {
            BatchEdgeFailureQuery q{r(n),r(n),{}};
            for (int k=r(m+1);k--; ) q.removed_edges.push_back(r(m));
            qs.push_back(std::move(q));
        }
        const auto got=batch_edge_failure_connectivity(n,e,qs);
        for (std::size_t i=0;i<qs.size();++i) {
            const auto& [a,b,removed]=qs[i];
            std::vector<bool> omit(m);
            for (auto id:removed) omit[id]=true;
            std::vector<int> id(n),size(n);
            std::iota(id.begin(),id.end(),0);
            int components=n;
            for (int j=0;j<m;++j) if (!omit[j]) {
                const auto [u,v]=e[j]; const int x=id[u],y=id[v];
                if (x!=y) { --components; for (int& k:id) if (k==x) k=y; }
            }
            for (int u:id) ++size[u];
            const auto x=got[i];
            assert(x.connected==(id[a]==id[b]) && x.components==components && x.size_a==size[id[a]] && x.size_b==size[id[b]]);
        }
    }
    for (int rep=0;rep<1350;++rep) {
        const int n=1+r(8),target=r(n);
        std::vector<CanonicalRouteArc> e;
        for (int m=r(25);m--;) e.push_back({r(n),r(n),std::uint64_t(r(12))});
        CanonicalShortestRoutes index(n,e,target);
        for (int s=0;s<n;++s) {
            using Key=std::tuple<W,int,std::vector<int>,std::vector<std::size_t>>;
            std::optional<Key> expect;
            std::vector<int> seq{s};std::vector<std::size_t> ids;
            auto dfs=[&](auto&& self,int v,int mask,W weight)->void {
                if (v==target) {
                    Key x{weight,int(ids.size()),seq,ids};
                    if (!expect || x<*expect) expect=std::move(x);
                    return;
                }
                for (std::size_t i=0;i<e.size();++i) if (e[i].from==v && !(mask&(1<<e[i].to))) {
                    seq.push_back(e[i].to);ids.push_back(i);
                    self(self,e[i].to,mask|(1<<e[i].to),weight+e[i].weight);
                    ids.pop_back();seq.pop_back();
                }
            };
            dfs(dfs,s,1<<s,0);
            const auto got=index.route(s);
            assert(bool(got)==bool(expect));
            if (got) assert((Key{got->metric.weight,got->metric.hops,got->vertices,got->edges}==*expect));
        }
    }
    {
        constexpr auto max=std::numeric_limits<W>::max();
        const std::vector<CanonicalRouteArc> e{ {0,1,max},{1,2,1},{0,2,max} };
        const CanonicalShortestRoutes index(3,e,2);
        assert(index.metric(0)->weight==max && index.metric(0)->hops==1);
    }
    for (int rep=0;rep<1450;++rep) {
        const int n=1+r(10);
        std::vector<P> e;
        std::vector<TreeLengthEdge> weighted;
        std::vector<int> terminal;
        for (int i=0;i<n;++i) {
            if (i && r(6)) { const int v=r(i); e.emplace_back(i,v);weighted.push_back({i,v,r(8)}); }
            if (r(4)) terminal.push_back(i);
        }
        std::vector<std::vector<int>> d(n,std::vector<int>(n,1000000));
        for (int i=0;i<n;++i) d[i][i]=0;
        for (auto [a,b]:e) d[a][b]=d[b][a]=1;
        for (int k=0;k<n;++k) for (int i=0;i<n;++i) for (int j=0;j<n;++j) d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
        const int radius=r(n+1);
        const auto got=cover_tree_terminals(n,e,terminal,radius);
        int best=n;
        for (unsigned s=0;s<(1u<<n);++s) {
            bool valid=true;
            for (int v:terminal) {
                bool hit=false;
                for (int u=0;u<n;++u) if ((s&(1u<<u)) && d[u][v]<=radius) hit=true;
                valid&=hit;
            }
            if (valid) best=std::min(best,std::popcount(s));
        }
        assert(int(got.centers.size())==best && got.separated.size()==got.centers.size());
        for (int v:terminal) {
            bool hit=false; for (int c:got.centers) if (d[c][v]<=radius) hit=true;
            assert(hit);
        }
        for (int u:got.separated) for (int v:got.separated) if (u!=v) assert(d[u][v]>2*radius);
        const int bound=r(22),m=int(weighted.size());
        auto diameter_ok=[&](unsigned mask,const auto* parts) {
            std::vector<std::vector<int>> dd(n,std::vector<int>(n,1000000));
            for (int i=0;i<n;++i) dd[i][i]=0;
            for (int j=0;j<m;++j) if (!(mask&(1u<<j))) {
                const auto [u,v,w]=weighted[j];dd[u][v]=dd[v][u]=static_cast<int>(w);
            }
            for (int k=0;k<n;++k) for (int u=0;u<n;++u) for (int v=0;v<n;++v) dd[u][v]=std::min(dd[u][v],dd[u][k]+dd[k][v]);
            bool ok=true;
            for (int u=0;u<n;++u) for (int v=0;v<n;++v) {
                if (parts) assert(((*parts)[u]==(*parts)[v])==(dd[u][v]<1000000));
                if (dd[u][v]<1000000 && dd[u][v]>bound) ok=false;
            }
            return ok;
        };
        int optimum=m;
        for (unsigned mask=0;mask<(1u<<m);++mask)
            if (std::popcount(mask)<optimum && diameter_ok(mask,static_cast<std::vector<int>*>(nullptr)))
                optimum=std::popcount(mask);
        const auto parts=partition_tree_diameter(n,weighted,bound);
        assert(int(parts.cut_edges.size())==optimum && parts.components==n-m+optimum);
        unsigned mask=0;
        for (auto x:parts.cut_edges) mask|=1u<<x;
        assert(diameter_ok(mask,&parts.component));
    }
    {
        constexpr auto max=std::numeric_limits<std::int64_t>::max();
        const std::vector<TreeLengthEdge> e{ {0,1,max},{1,2,max} };
        assert(partition_tree_diameter(3,e,max).cut_edges.size()==1);
    }
    for (int rep=0;rep<1500;++rep) {
        const int n=1+r(10);
        std::vector<int> perm(n);
        std::iota(perm.begin(),perm.end(),0);std::shuffle(perm.begin(),perm.end(),rng);
        std::vector<PrecedenceTask> tasks(n);
        for (auto& t:tasks) t={W(r(8)),W(r(6))};
        std::vector<PrecedenceLag> e;
        for (int a=0;a<n;++a) for (int b=a+1;b<n;++b) if (r(3)==0)
            e.push_back({perm[a],perm[b],W(r(8))});
        auto brute=[&](int delayed,W release) {
            std::vector<W> start;
            for (auto task:tasks) start.push_back(task.release);
            if (delayed>=0) start[delayed]=std::max(start[delayed],release);
            for (int step=0;step<n;++step)
                for (auto [a,b,z]:e) start[b]=std::max(start[b],start[a]+tasks[a].duration+z);
            W time=0;
            for (int i=0;i<n;++i) time=std::max(time,start[i]+tasks[i].duration);
            return std::pair{start,time};
        };
        const auto [start,finish]=brute(-1,0);
        const auto got=critical_path_schedule(tasks,e);
        assert(got.earliest==start && got.makespan==finish);
        for (int i=0;i<n;++i) {
            assert(got.latest[i]>=got.earliest[i] && got.slack[i]==got.latest[i]-got.earliest[i]);
            assert(brute(i,got.latest[i]).second==finish && brute(i,got.latest[i]+1).second>finish);
        }
        assert(!got.critical_path.empty());
        const auto& p=got.critical_path;
        assert(got.earliest[p.front()]==tasks[p.front()].release);
        assert(got.earliest[p.back()]+tasks[p.back()].duration==finish);
        for (std::size_t i=1;i<p.size();++i) {
            bool found=false;
            for (auto [a,b,z]:e) if (a==p[i-1] && b==p[i] && got.earliest[a]+tasks[a].duration+z==got.earliest[b]) found=true;
            assert(found);
        }
    }
}
