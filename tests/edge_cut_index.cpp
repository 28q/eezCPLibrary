#include "../fast/graph/EdgeCutIndex.hpp"
#include <cassert>
#include <random>
#include <vector>
using E=std::pair<int,int>;
using eez::fast::EdgeCutIndex;
struct Parts { int count; std::vector<int> label; };
Parts bfs(int n,const std::vector<E>& es,int e,int f) {
    std::vector<std::vector<int>> adj(n);
    for(int i=0;i<int(es.size());++i)if(i!=e&&i!=f) {
        auto [u,v]=es[i];adj[u].push_back(v);adj[v].push_back(u);
    }
    Parts p{0,std::vector<int>(n,-1)};
    for(int i=0;i<n;++i)if(p.label[i]<0){
        std::vector<int> q{i};p.label[i]=p.count++;
        for(size_t j=0;j<q.size();++j)for(int w:adj[q[j]])if(p.label[w]<0){
            p.label[w]=p.label[i];q.push_back(w);
        }
    }
    return p;
}
int main(){
    EdgeCutIndex empty(0,{});
    assert(empty.component_count()==0 && empty.cut_classes().empty());
    std::mt19937 rng(91375);
    for(int tc=0;tc<630;++tc){
        int n=1+rng()%9,m=rng()%22;
        std::vector<E> e(m);
        for(auto&[u,v]:e){u=rng()%n;v=rng()%n;}
        EdgeCutIndex s(n,e);auto base=bfs(n,e,-1,-1);
        std::vector<int> cls(m,-1);
        auto& cc=s.cut_classes();
        for(int i=0;i<int(cc.size());++i){
            assert(cc[i].size()>=2);
            int prev=-1;
            for(int j:cc[i]){assert(j>prev&&j<m&&cls[j]<0);cls[j]=i;prev=j;}
        }
        std::vector<bool> invariant(n*n);
        for(int u=0;u<n;++u)for(int v=0;v<n;++v){
            invariant[u*n+v]=base.label[u]==base.label[v];
            assert(s.connected(u,v)==invariant[u*n+v]);
        }
        for(int a=0;a<m;++a)assert(s.bridge(a)==(bfs(n,e,a,-1).count>base.count));
        for(int a=0;a<m;++a)for(int b=a;b<m;++b){
            auto p=bfs(n,e,a,b);
            assert(p.count==s.parts_after(a,b));
            bool same=a!=b&&cls[a]>=0&&cls[a]==cls[b];
            assert(same==s.cut_pair(a,b));
            bool cut=a!=b&&!s.bridge(a)&&!s.bridge(b)&&p.count>base.count;
            assert(same==cut);
            for(int u=0;u<n;++u)for(int v=0;v<n;++v){
                bool joined=p.label[u]==p.label[v];
                assert(s.connected_after(u,v,a,b)==joined);
                invariant[u*n+v]=invariant[u*n+v]&&joined;
            }
        }
        std::vector<bool> labels(s.component_count());
        for(int u=0;u<n;++u){
            auto id=s.component(u);assert(0<=id&&id<s.component_count());
            labels[id]=true;
            for(int v=0;v<n;++v)assert((id==s.component(v))==invariant[u*n+v]);
        }
        for(bool t:labels)assert(t);
    }
    int n=100001;std::vector<E> cycle;
    for(int i=0;i<n;++i)cycle.emplace_back(i,(i+1)%n);
    EdgeCutIndex s(n,cycle);
    assert(s.component_count()==n&&s.cut_classes().size()==1);
    assert(s.parts_after(0,n-1)==2&&!s.connected_after(0,1,0,n-1));
    assert(s.connected_after(0,1,0,0));
    EdgeCutIndex outer(3,{{0,1},{1,2},{0,2},{0,2}});
    assert(outer.component(0)==outer.component(2)&&outer.component(1)!=outer.component(2));
    int bad=0;
    try { (void)s.connected(n,0); } catch(const std::out_of_range&) {++bad;}
    try { (void)s.parts_after(-1,0); } catch(const std::out_of_range&) {++bad;}
    try { (void)EdgeCutIndex(-1,{}); } catch(const std::invalid_argument&) {++bad;}
    assert(bad==3);
}
