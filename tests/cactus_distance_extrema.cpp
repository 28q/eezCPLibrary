#include "../fast/graph/CactusDistanceExtrema.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
using S=eez::fast::CactusDistanceExtrema;
using W=S::Wide;using Edge=S::Edge;using Prize=S::Prize;
using E=std::vector<Edge>;using P=std::vector<Prize>;
using R=std::vector<S::Result>;
using Obj=S::Objective;
static bool prefer(const S::Result& a,const S::Result& b,bool far){
    if(!b)return true;
    if(a.score==b.score)return a.vertex<b.vertex;
    return far?a.score>b.score:a.score<b.score;
}
static void check(int n,const E& es,const P& rewards){
    const W inf=W(1)<<120;
    std::vector<std::vector<W>> d(n,std::vector<W>(n,inf));
    for(int i=0;i<n;++i)d[i][i]=0;
    for(auto e:es)d[e.u][e.v]=d[e.v][e.u]=std::min(d[e.u][e.v],W(e.length));
    for(int i=0;i<n;++i)for(int u=0;u<n;++u)for(int v=0;v<n;++v)
        d[u][v]=std::min(d[u][v],d[u][i]+d[i][v]);
    const S index(n,es);
    for(bool far:{false,true})for(bool exclude:{false,true}){
        R a(n),b(n);
        for(int u=0;u<n;++u)for(int v=0;v<n;++v){
            if(d[u][v]==inf || (exclude && u==v))continue;
            S::Result simple{d[u][v],v};
            if(prefer(simple,b[u],far))b[u]=simple;
            if(rewards[v]){
                S::Result weighted{d[u][v]+*rewards[v],v};
                if(prefer(weighted,a[u],far))a[u]=weighted;
            }
        }
        const Obj mode=far?Obj::maximum:Obj::minimum;
        assert(index.solve(rewards,mode,exclude)==a);
        assert(index.solve(mode,exclude)==b);
    }
}
int main(){
    std::mt19937_64 gen(12828104);
    long long total=0;
    for(int t=0;t<1700;++t){
        int n=gen()%57;
        P p(n);E ans;
        std::vector<int> id(n);std::iota(id.begin(),id.end(),0);std::shuffle(id.begin(),id.end(),gen);
        for(auto& x:p)if(gen()%5)x=t%5==0 && gen()%2?INT64_MIN:t%7==0 && gen()%2?INT64_MAX:
                                    std::int64_t(gen()%59)-30;
        auto w=[&]()->std::uint64_t{return t%3==0?0:t%4==0 && gen()%2?UINT64_MAX-gen()%64:gen()%12;};
        for(int i=1;i<n;){
            if(gen()%5==0){++i;continue;}
            int root=gen()%i,k=1+gen()%std::min(15,n-i),prev=root;
            if(gen()%4==0){ans.push_back({id[root],id[i],w()});++i;}
            else{
                for(int j=0;j<k;++j){ans.push_back({id[prev],id[i+j],w()});prev=i+j;}
                ans.push_back({id[root],id[prev],w()});i+=k;
            }
        }
        std::shuffle(ans.begin(),ans.end(),gen);
        check(n,ans,p);total+=8*n;
    }
    check(3,E{ {0,1,UINT64_MAX},{0,1,UINT64_MAX-2} },P{INT64_MIN,INT64_MAX,std::nullopt});
    check(1,{},P{INT64_MIN});
    {
        const int n=80000;E es;es.reserve(n);
        for(int i=0;i<n;++i)es.push_back({i,(i+1)%n,0});
        P p(n);p[432]=7;p[21563]=7;
        const S index(n,es);
        auto v=index.solve(p,Obj::maximum,true);
        for(int i=0;i<n;++i)assert(v[i].score==7 && v[i].vertex==(i==432?21563:432));
        v=index.solve(Obj::minimum,true);
        for(int i=0;i<n;++i)assert(v[i].score==0 && v[i].vertex==(i==0?1:0));
        std::fill(p.begin(),p.end(),std::nullopt);
        v=index.solve(p,Obj::maximum,true);
        for(auto z:v)assert(!z);
    }
    for(auto es:{E{ {0,1,2},{0,1,3},{0,1,4} },
                 E{ {0,1,1},{0,2,1},{2,1,1},{0,3,1},{3,1,1} },E{ {0,0,0} }}){
        bool bad=false;try{(void)S(4,es);}catch(const std::invalid_argument&){bad=true;}
        assert(bad);
    }
    bool bad=false;try{(void)S(2,E{ {0,2,0} });}catch(const std::out_of_range&){bad=true;}
    assert(bad);bad=false;
    try{(void)S(1,{}).solve(P{},Obj::minimum);}catch(const std::invalid_argument&){bad=true;}
    assert(bad);
    std::cout<<total<<" Floyd distance/target answers for both prize modes and self rules passed, plus zero-cycle and guard controls\n";
}
