#include "../fast/graph/HypergraphPotts.hpp"
#include <bit>
#include <cassert>
#include <numeric>
#include <random>

template<int Mod> struct R {
    int x;
    R(int v=0):x((v%Mod+Mod)%Mod){}
    R& operator+=(R b){x=(x+b.x)%Mod;return *this;}
    R& operator-=(R b){x=(x-b.x+Mod)%Mod;return *this;}
    friend R operator*(R a,R b){return a.x*b.x;}
    friend bool operator==(R,R)=default;
};
using Mask = std::size_t;
template<class T> static void test(int n,const std::vector<std::pair<Mask,T>>& e,int q) {
    eez::fast::HypergraphPotts<T> p(n,e);
    std::vector<T> exact(n+1);
    for (unsigned s=0;s<(1u<<e.size());++s){
        std::vector<int> label(n);std::iota(label.begin(),label.end(),0);
        int c=n;T z(1);
        for (unsigned k=0;k<e.size();++k) if(s>>k&1u){
            auto [set,value]=e[k];z=z*value;
            const int v=std::countr_zero(set);
            for(auto b=set&(set-1);b;b&=b-1){
                const int x=label[std::countr_zero(b)],y=label[v];
                if(x==y)continue;
                for(int& t:label)if(t==x)t=y;
                --c;
            }
        }
        exact[c]+=z;
    }
    assert(p.polynomial()==exact);
    std::vector<T> mono(Mask(1)<<n);
    int count=1;for(int j=0;j<n;++j)count*=q;
    for (int s=0;s<count;++s){
        std::vector<Mask> g(q);int code=s;
        for (int i=0;i<n;++i){g[code%q]|=Mask(1)<<i;code/=q;}
        T x(1);
        for(auto [set,w]:e)for(Mask b:g)if((set&b)==set){T z(1);z+=w;x=x*z;break;}
        mono[0]+=x;
        for(Mask b:g)for(Mask a=b;a;a=(a-1)&b)mono[a]+=x;
    }
    assert(p.monochromatic(T(q))==mono);
    if(n && !e.empty()){
        auto a=e;auto [mask,w]=e[0];a.emplace_back(mask,w);
        auto d=eez::fast::HypergraphPotts<T>(n,a).monochromatic(T(q));
        T old=mono[0];old+=w*mono[mask];
        assert(d[0]==old);
    }
}
template<int Mod> static void run(std::mt19937& rng) {
    using T=R<Mod>;
    for(int t=0;t<420;++t){
        int n=int(rng()%8),m=n?int(rng()%11):0;
        std::vector<std::pair<Mask,T>> e;
        for(int i=0;i<m;++i)e.emplace_back(1+rng()%((1u<<n)-1),int(rng()%21)-10);
        test(n,e,t%5);
    }
    test(0,std::vector<std::pair<Mask,T>>{},0);
    test(1,std::vector<std::pair<Mask,T>>{{1,-1}},2);
    test(3,std::vector<std::pair<Mask,T>>{{7,-1},{7,3},{2,-1}},3);
}
template<class E,class Check> static void rejects(Check f) {
    try{f();}catch(const E&){return;}assert(false);
}
int main(){
    std::mt19937 r(33351);
    run<2>(r);run<12>(r);run<101>(r);
    using F=eez::fast::HypergraphPotts<R<101>>;
    rejects<std::invalid_argument>([]{F x(-1,{});});
    rejects<std::length_error>([]{F x(25,{});});
    rejects<std::invalid_argument>([]{F x(3,{{0,1}});});
    rejects<std::invalid_argument>([]{F x(3,{{8,1}});});
}
