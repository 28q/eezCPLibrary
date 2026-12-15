#include "../daily/tree/TreeContourIndex.hpp"

#include <cassert>
#include <climits>
#include <queue>
#include <random>

using eez::daily::TreeContourIndex;
using Edges=std::vector<std::pair<int,int>>;
static std::vector<int> bfs(const std::vector<std::vector<int>>& g,int s) {
    std::vector<int> d(g.size(),-1);
    std::queue<int> q;
    q.push(s); d[s]=0;
    while (!q.empty()) {
        int u=q.front(); q.pop();
        for(int v:g[u]) if(d[v]==-1) {d[v]=d[u]+1;q.push(v);}
    }
    return d;
}
struct MinTree {
    int n=1;
    std::vector<int> a;
    explicit MinTree(std::size_t size) {
        while(std::size_t(n)<size)n*=2;
        a.assign(2*n,INT_MAX);
    }
    void set(int i,int x) {
        for (a[i+=n]=x;i/=2;) a[i]=std::min(a[2*i],a[2*i+1]);
    }
    int min(int l,int r) const {
        int ans=INT_MAX;
        for(l+=n,r+=n;l<r;l/=2,r/=2) {
            if(l%2) ans=std::min(ans,a[l++]);
            if(r%2) ans=std::min(ans,a[--r]);
        }
        return ans;
    }
};
int main() {
    std::mt19937 rng(759923);
    for(int t=0;t<1500;++t) {
        int n=1+rng()%42;
        Edges edges;
        std::vector<std::vector<int>> g(n);
        for(int v=1;v<n;++v) {
            int u=t%4==0?0:t%4==1?v-1:int(rng()%v);
            if(t%2) edges.emplace_back(u,v);
            else edges.emplace_back(v,u);
            g[u].push_back(v); g[v].push_back(u);
        }
        std::shuffle(edges.begin(),edges.end(),rng);
        TreeContourIndex tree(n,edges);
        auto slots=tree.slots();
        std::vector<std::vector<int>> distances;
        std::vector<int> values(n), flat(slots.size()),count_at(slots.size());
        MinTree seg(slots.size());
        auto set=[&](int v,int x) {
            values[v]=x;
            tree.for_each_position(v,[&](int i){
                assert(slots[i]==v);
                flat[i]=x;
                seg.set(i,x);
                ++count_at[i];
            });
        };
        for(int v=0;v<n;++v) {
            distances.push_back(bfs(g,v));
            set(v,v-17);
        }
        for(int c:count_at) assert(c==1);
        for(int v=0;v<n;++v) {
            for(int r=1;r<=n;++r) {
                std::vector<int> got(n);
                tree.for_each_range(v,r-1,r,[&](int l,int h){
                    for(int i=l;i<h;++i) ++got[slots[i]];
                });
                for(int u=0;u<n;++u) assert(got[u]==(distances[v][u]==r-1));
            }
        }
        for(int q=0;q<42;++q) {
            int v=rng()%n; set(v,int(rng()%600)-300);
            int s=rng()%n;
            long long l=q%7==0?LLONG_MIN:int(rng()%(n+3))-3;
            long long r=q%7==1?LLONG_MAX:int(rng()%(n+4))-2;
            int sum=0,min=INT_MAX,expect_sum=0,expect_min=INT_MAX;
            tree.for_each_range(s,l,r,[&](int a,int b) {
                min=std::min(min,seg.min(a,b));
                for(int i=a;i<b;++i) sum+=flat[i];
            });
            for(int u=0;u<n;++u) if(l<=distances[s][u] && distances[s][u]<r) {
                expect_sum+=values[u]; expect_min=std::min(expect_min,values[u]);
            }
            assert(sum==expect_sum && min==expect_min);
        }
    }
    for(bool star:{false,true}) {
        const int n=100000;
        Edges edges;
        for(int v=1;v<n;++v) edges.emplace_back(star?0:v-1,v);
        TreeContourIndex tree(n,edges);
        int count=0;
        tree.for_each_range(n-1,LLONG_MIN,LLONG_MAX,[&](int a,int b){count+=b-a;});
        assert(count==n);
        count=0;
        tree.for_each_range(n-1,1,2,[&](int a,int b){count+=b-a;});
        assert(count==1);
    }
    TreeContourIndex empty(0,{});
    assert(empty.slots().empty());
    bool rejected=false;
    try { const Edges e{{0,1},{0,1}}; TreeContourIndex inval(3,e); }
    catch(const std::invalid_argument&) {rejected=true;}
    assert(rejected);
}
