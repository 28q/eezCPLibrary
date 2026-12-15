#include "../fast/tree/ForestTypes.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <utility>

using V=std::vector<int>;
using D=eez::fast::ForestTypes;
int iso(const V& x,V y,const V& vertex,const std::vector<V>& edge,int u=-1,int v=-1){
    if(x.size()!=y.size())return 0;
    int ans=0;
    do{
        int n=int(x.size()),ok=1;
        for(int i=0;i<n&&ok;++i){
            if(vertex[x[i]]!=vertex[y[i]]||(x[i]==u&&y[i]!=v)){ok=0;break;}
            for(int j=0;j<i&&ok;++j)if(edge[x[i]][x[j]]!=edge[y[i]][y[j]])ok=0;
        }
        ans+=ok;
    }while(std::next_permutation(y.begin(),y.end()));
    return ans;
}
int main(){
    std::mt19937 rng(630974);
    constexpr int mod=12;
    for(int t=0;t<440;++t){
        int n=1+rng()%7;
        V perm(n),p(n,-1),c(n),e(n),root(n);
        std::iota(perm.begin(),perm.end(),0);
        std::shuffle(perm.begin(),perm.end(),rng);
        std::vector<V> edges(n,V(n,0));
        for(int i=0;i<n;++i){
            int x=perm[i];
            c[x]=t%2?int(rng()%3)-1:0;
            e[x]=t%3?int(rng()%2)-4:-4;
            if(i&&rng()%5){
                int y=p[x]=perm[rng()%i];root[x]=root[y];
                edges[x][y]=edges[y][x]=e[x];
            }else root[x]=x;
        }
        D d(p,c,e,t%5?mod:1);
        std::vector<V>s(n),f(n);
        for(int v=0;v<n;++v)
            for(int j=0;j<n;++j){
                if(root[j]==root[v])f[v].push_back(j);
                for(int x=j;x>=0;x=p[x])if(x==v){s[v].push_back(j);break;}
            }
        V types;
        for(int u=0;u<n;++u){
            auto a=d.subtree(u),b=d.rooted(u),g=d.component(u);
            types.push_back(a.type);
            auto m=t%5?mod:1;
            assert(a.count==unsigned(iso(s[u],s[u],c,edges,u,u)%m));
            assert(b.count==unsigned(iso(f[u],f[u],c,edges,u,u)%m));
            assert(g.count==unsigned(iso(f[u],f[u],c,edges)%m));
            for(int v=u;v<n;++v){
                assert((a.type==d.subtree(v).type)==(iso(s[u],s[v],c,edges,u,v)>0));
                bool pinned=iso(f[u],f[v],c,edges,u,v)>0;
                assert((b.type==d.rooted(v).type)==pinned);
                assert((g.type==d.component(v).type)==(iso(f[u],f[v],c,edges)>0));
                auto map=d.mapping(u,v);
                assert(bool(map)==pinned);
                if(!map)continue;
                auto y=*map;
                assert(y[u]==v);
                V ids;
                for(int i=0;i<n;++i)if(root[i]==root[u]){
                    assert(y[i]>=0&&y[i]<n&&c[i]==c[y[i]]);
                    ids.push_back(y[i]);
                    for(int j=0;j<i;++j)if(root[j]==root[u])assert(edges[i][j]==edges[y[i]][y[j]]);
                }else assert(y[i]==-1);
                std::sort(ids.begin(),ids.end());
                assert(ids==f[v]);
            }
        }
        std::sort(types.begin(),types.end());
        assert(d.subtree_types()==int(std::unique(types.begin(),types.end())-types.begin()));
    }
    D empty({}, {}, {}, 1);
    assert(empty.subtree_types()==0);
    bool threw=false;
    try{D bad({1,0},{0,0},{0,0},11);}catch(const std::invalid_argument&){threw=true;}
    assert(threw);
    threw=false;
    try{D bad({},{},{},0);}catch(const std::invalid_argument&){threw=true;}
    assert(threw);
    threw=false;
    try{empty.rooted(0);}catch(const std::out_of_range&){threw=true;}
    assert(threw);
    constexpr int n=120000;
    V p(n),w(n);std::iota(p.begin(),p.end(),-1);
    D line(p,w,w,6);
    assert(line.component(0).count==2&&line.rooted(0).count==1);
    auto r=line.mapping(0,n-1);
    assert(r&&r->size()==p.size());
    for(int v=0;v<n;++v)assert((*r)[v]==n-1-v);
}
