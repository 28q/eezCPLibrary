#include "../fast/tree/IncrementalNearestTreeVertex.hpp"
#include "../daily/tree/NearestActiveTreeVertex.hpp"
#include <cassert>
#include <numeric>
#include <random>

using namespace std;
using eez::fast::LinearVertexDecomposition;
using eez::fast::IncrementalNearestTreeVertex;
using Edges = vector<pair<int,int>>;

template<class Error, class F> void rejects(F f) {
    try { f(); } catch (const Error&) { return; }
    assert(false);
}

void check(int n, const Edges& edges, mt19937& rng) {
    LinearVertexDecomposition t(n,edges);
    IncrementalNearestTreeVertex x(n,edges);
    eez::daily::NearestActiveTreeVertex ref(n,edges);
    assert(t.size()==n && t.roots().size()==size_t(n)-edges.size());
    assert(t.get_root()==(n ? t.roots().front() : -1));
    vector<vector<int>> g(n), dist(n,vector<int>(n,-1));
    for (auto [a,b] : edges) { g[a].push_back(b); g[b].push_back(a); }
    vector<int> seen(n);
    for (int r : t.roots()) { assert(t.parent(r)==-1); ++seen[r]; }
    for (int u=0; u<n; ++u) {
        for (int v : t.get()[u]) {
            ++seen[v];
            assert(t.parent(v)==u && t.level(u)>t.level(v));
        }
        assert(t.priority(u)%2==1 && t.level(u)<int(bit_width(unsigned(n))));
        assert(!x.active(u) && !x.nearest(u));
        vector<int> q{u}, peak(n,-1);
        dist[u][u]=0;
        peak[u]=u;
        for (size_t i=0; i<q.size(); ++i) {
            int v=q[i];
            // Check the maximum rank on every path against the decomposition LCA.
            int a=u,b=v;
            while (a!=b) {
                assert(a!=-1 && b!=-1);
                if (t.level(a)<t.level(b)) a=t.parent(a);
                else b=t.parent(b);
            }
            assert(a==peak[v]);
            for (int w : g[v]) if (dist[u][w]<0) {
                dist[u][w]=dist[u][v]+1;
                assert(t.level(w)!=t.level(peak[v]));
                peak[w]=t.level(w)>t.level(peak[v]) ? w : peak[v];
                q.push_back(w);
            }
        }
    }
    for (int count : seen) assert(count==1);
    vector<int> order(n);
    iota(order.begin(),order.end(),0);
    shuffle(order.begin(),order.end(),rng);
    vector<int> on;
    for (int u : order) {
        assert(x.activate(u) && x.active(u) && !x.activate(u));
        ref.set_active(u);
        on.push_back(u);
        for (int v=0; v<n; ++v) {
            pair<int,int> best{n,-1};
            for (int w : on) if (dist[v][w]>=0) best=min(best,pair{dist[v][w],w});
            auto hit=x.nearest(v);
            auto other=ref.nearest(v);
            assert(bool(hit)==(best.second!=-1) && bool(hit)==bool(other));
            if (hit) {
                assert(hit->vertex==best.second && hit->distance==best.first);
                assert(hit->vertex==other->vertex && hit->distance==other->distance);
            }
        }
    }
}

int main() {
    mt19937 rng(812345);
    check(0,{},rng);
    check(1,{},rng);
    for (int n=2; n<=7; ++n) {
        int total=1;
        for (int i=2; i<n; ++i) total*=n;
        for (int code=0; code<total; ++code) {
            int x=code;
            vector<int> degree(n,1), seq;
            for (int i=2; i<n; ++i) {
                seq.push_back(x%n);
                ++degree[x%n];
                x/=n;
            }
            seq.push_back(n-1);
            Edges edges;
            for (int v : seq) {
                int u=int(find(degree.begin(),degree.end(),1)-degree.begin());
                edges.emplace_back(u,v);
                --degree[u]; --degree[v];
            }
            check(n,edges,rng);
        }
    }
    for (int run=0; run<500; ++run) {
        int n=2+rng()%75;
        Edges e;
        for (int i=1; i<n; ++i) if (run%2 || rng()%5) e.emplace_back(i,rng()%i);
        shuffle(e.begin(),e.end(),rng);
        check(n,e,rng);
    }
    rejects<invalid_argument>([]{ LinearVertexDecomposition t(-1,{}); });
    for (Edges e : vector<Edges>{{{0,0}},{{0,1},{1,0}},{{0,1},{1,2},{2,0}}}) {
        rejects<invalid_argument>([&]{ IncrementalNearestTreeVertex t(4,e); });
    }
    rejects<out_of_range>([]{ LinearVertexDecomposition t(3,Edges{{0,3}}); });
    rejects<out_of_range>([]{ IncrementalNearestTreeVertex(1,{}).activate(-1); });
    rejects<out_of_range>([]{ IncrementalNearestTreeVertex(0,{}).nearest(0); });
    for (int star : {0,1}) {
        constexpr int n=200001;
        Edges e;
        for (int i=1; i<n; ++i) e.emplace_back(i,star ? 0 : i-1);
        IncrementalNearestTreeVertex t(n,e);
        t.activate(n-1);
        assert(t.nearest(0)->distance==(star ? 1 : n-1));
        t.activate(0);
        auto h=t.nearest(n/2);
        assert(h && h->vertex==0 && h->distance==(star ? 1 : n/2));
    }
}
