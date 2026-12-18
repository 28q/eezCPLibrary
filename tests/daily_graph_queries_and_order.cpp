#include "../daily/graph/EdgeFailureConnectivity.hpp"
#include "../daily/graph/KShortestSimplePaths.hpp"
#include "../daily/graph/StrongConnectivityAugmentation.hpp"
#include "../daily/graph/TopologicalOrderIndex.hpp"
#include "../daily/tree/OfflineTreePathPositions.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <set>

using P=std::pair<int,int>;
using namespace eez::daily;

static std::vector<std::vector<bool>> reach(std::vector<std::vector<bool>> adj) {
    const int n=int(adj.size());
    for (int i=0;i<n;++i) adj[i][i]=true;
    for (int k=0;k<n;++k) for (int i=0;i<n;++i) for (int j=0;j<n;++j)
        if (adj[i][k] && adj[k][j]) adj[i][j]=true;
    return adj;
}

int main() {
    std::mt19937 rng(15673);
    auto rnd=[&](int n) { return int(rng()%unsigned(n)); };
    for (int rep=0;rep<1200;++rep) {
        const int n=1+rnd(12);
        std::vector<P> e;
        for (int m=1+rnd(25);m--; ) e.emplace_back(rnd(n),rnd(n));
        EdgeFailureConnectivity index(n,e);
        for (int removed=0;removed<int(e.size());++removed) {
            std::vector<std::vector<bool>> a(n,std::vector<bool>(n));
            for (int i=0;i<int(e.size());++i) if (i!=removed) {
                const auto [u,v]=e[i]; a[u][v]=a[v][u]=true;
            }
            const auto connected=reach(a);
            int count=0;
            for (int i=0;i<n;++i) {
                bool leader=true;
                for (int j=0;j<i;++j) if (connected[i][j]) leader=false;
                count+=int(leader);
                for (int j=0;j<n;++j) assert(index.connected_without(i,j,removed)==connected[i][j]);
            }
            assert(index.components_without(removed)==count);
        }
    }
    for (int rep=0;rep<1500;++rep) {
        const int n=1+rnd(16);
        std::vector<std::vector<int>> g(n);
        std::vector<std::vector<bool>> a(n,std::vector<bool>(n));
        for (int m=rnd(80);m--; ) {
            const int u=rnd(n),v=rnd(n);
            g[u].push_back(v); a[u][v]=true;
        }
        auto closure=reach(a);
        std::vector<int> comp(n,-1);
        int size=0;
        for (int i=0;i<n;++i) if (comp[i]==-1) {
            for (int j=i;j<n;++j) if (closure[i][j] && closure[j][i]) comp[j]=size;
            ++size;
        }
        std::vector<bool> in(size),out(size);
        for (int i=0;i<n;++i) for (int j:g[i]) if (comp[i]!=comp[j]) in[comp[j]]=out[comp[i]]=true;
        std::size_t optimum=size==1 ? 0 : std::max(std::count(in.begin(),in.end(),false),std::count(out.begin(),out.end(),false));
        auto aug=augment_strong_connectivity(g);
        assert(aug.size()==optimum && minimum_strong_augmentation_size(g)==optimum);
        for (auto [u,v]:aug) a[u][v]=true;
        for (const auto& row:reach(a)) assert(std::all_of(row.begin(),row.end(),[](bool b){return b;}));
    }
    for (int rep=0;rep<700;++rep) {
        const int n=rnd(8);
        std::vector<P> e;
        if (n) for (int m=rnd(19);m--; ) {
            int a=rnd(n),b=rnd(n);
            if (rep%2 && a>b) std::swap(a,b);
            if (rep%2 && a==b) continue;
            e.emplace_back(a,b);
        }
        TopologicalOrderIndex idx(n,e);
        std::vector<int> p(n),pos(n);
        std::iota(p.begin(),p.end(),0);
        std::uint64_t k=0;
        do {
            for (int i=0;i<n;++i) pos[p[i]]=i;
            if (!std::all_of(e.begin(),e.end(),[&](P edge){return pos[edge.first]<pos[edge.second];})) continue;
            assert(idx.kth(k)==p);
            const auto r=idx.rank(p);
            assert(!r.excess && r.value==k++);
        } while (std::next_permutation(p.begin(),p.end()));
        assert(!idx.count().excess && idx.count().value==k && !idx.kth(k));
    }
    {
        const TopologicalOrderIndex big(22,{});
        constexpr auto k=std::numeric_limits<std::uint64_t>::max();
        assert(big.count().excess && big.count().value==k);
        const auto p=big.kth(k);
        assert(p);
        assert(!big.rank(*p).excess && big.rank(*p).value==k);
        std::vector<int> reverse(22); std::iota(reverse.rbegin(),reverse.rend(),0);
        assert(big.rank(reverse).excess);
    }
    for (int rep=0;rep<1600;++rep) {
        const int n=1+rnd(8),s=rnd(n),t=rnd(n);
        std::vector<SimplePathEdge> e;
        for (int m=rnd(19);m--; ) e.push_back({rnd(n),rnd(n),rnd(12)});
        std::vector<std::int64_t> all;
        auto dfs=[&](auto&& self,int u,int mask,std::int64_t w)->void {
            if (u==t) { all.push_back(w); return; }
            for (auto x:e) if (x.from==u && !(mask&(1<<x.to))) self(self,x.to,mask|(1<<x.to),w+x.weight);
        };
        dfs(dfs,s,1<<s,0);
        std::sort(all.begin(),all.end());
        const std::size_t k=rnd(24);
        auto got=k_shortest_simple_paths(n,e,s,t,k);
        assert(got.size()==std::min(k,all.size()));
        std::set<std::vector<std::size_t>> seen;
        for (std::size_t i=0;i<got.size();++i) {
            const auto& p=got[i];
            assert(p.weight==all[i] && p.vertices.front()==s && p.vertices.back()==t);
            assert(seen.insert(p.edges).second && std::set<int>(p.vertices.begin(),p.vertices.end()).size()==p.vertices.size());
            assert(p.vertices.size()==p.edges.size()+1);
            std::int64_t w=0;
            for (std::size_t j=0;j<p.edges.size();++j) {
                const auto x=e.at(p.edges[j]);
                assert(x.from==p.vertices[j] && x.to==p.vertices[j+1]);
                w+=x.weight;
            }
            assert(w==p.weight);
        }
    }
    {
        constexpr auto max=std::numeric_limits<std::int64_t>::max();
        const std::vector<SimplePathEdge> e{{0,1,max},{1,2,1},{0,2,max}};
        auto got=k_shortest_simple_paths(3,e,0,2,3);
        assert(got.size()==1 && got.front().weight==max && got.front().edges==std::vector<std::size_t>{2});
    }
    for (int rep=0;rep<1200;++rep) {
        const int n=1+rnd(60);
        std::vector<int> p(n,-1), perm(n);
        std::iota(perm.begin(),perm.end(),0);
        std::shuffle(perm.begin(),perm.end(),rng);
        for (int i=1;i<n;++i) if (rnd(6)) p[perm[i]]=perm[rnd(i)];
        std::vector<TreePathPositionQuery> qs;
        std::vector<int> expected;
        for (int j=0;j<80;++j) {
            const int a=rnd(n),b=rnd(n);
            std::vector<int> path,tail;
            for (int v=a;v!=-1;v=p[v]) path.push_back(v);
            int v=b;
            while (v!=-1 && std::find(path.begin(),path.end(),v)==path.end()) {
                tail.push_back(v); v=p[v];
            }
            if (v==-1) path.clear();
            else {
                path.erase(std::find(path.begin(),path.end(),v)+1,path.end());
                path.insert(path.end(),tail.rbegin(),tail.rend());
            }
            const int k=rnd(int(path.size())+4)-1;
            qs.push_back({a,b,k});
            expected.push_back(k>=0 && k<int(path.size()) ? path[k] : -1);
        }
        assert(offline_tree_path_positions(p,qs)==expected);
    }
    const int big=200000;
    std::vector<int> chain(big); std::iota(chain.begin(),chain.end(),-1);
    const std::vector<TreePathPositionQuery> q{{0,big-1,big/2},{big-1,0,big/2},{0,0,1}};
    assert((offline_tree_path_positions(chain,q)==std::vector<int>{big/2,big/2-1,-1}));
}
