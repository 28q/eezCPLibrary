#include <cassert>
#include <iostream>
#include <random>
#include "../daily/fps/NewtonBasisPlan.hpp"
template<int MOD> struct M{
    int value;
    explicit M(int in):value((in%MOD+MOD)%MOD){}
    bool operator==(const M&)const=default;
    friend M operator+(M a,M b){return M(a.value+b.value);}
    friend M operator-(M a,M b){return M(a.value-b.value);}
    friend M operator*(M a,M b){return M(a.value*b.value);}
};
template<int MOD> std::uint64_t run(std::mt19937& rng){
    using K=M<MOD>;
    using V=std::vector<K>;
    const auto conv=[](std::span<const K> a,std::span<const K> b){
        V c(a.size()+b.size()-1,K(0));
        for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];
        return c;
    };
    std::uint64_t checks=0;
    for(int t=0;t<1550;++t){
        const std::size_t n=rng()%112,m=rng()%(n+1);
        V nodes(n,K(0)),a(m,K(0)),newton(m,K(0));
        for(auto& x:nodes)x=K(int(rng()%21)-10);
        if(t%4==0)std::fill(nodes.begin(),nodes.end(),K(1));
        for(auto& x:a)x=K(rng()%MOD);
        for(auto& x:newton)x=K(rng()%MOD);
        const eez::daily::NewtonBasisPlan<K,decltype(conv)> plan(nodes,K(0),K(1),conv);
        V f=a,want;
        f.resize(n,K(0));
        auto work=f;
        for(K x:nodes){
            for(auto j=work.size()-1;j>0;--j)work[j-1]=work[j-1]+x*work[j];
            want.push_back(work[0]);work.erase(work.begin());
        }
        assert(plan.to_newton(a)==want && plan.to_monomial(want)==f);
        work.clear();
        for(auto i=n;i--!=0;){
            V next(work.size()+1,K(0));
            for(std::size_t j=0;j<work.size();++j){
                next[j]=next[j]-nodes[i]*work[j];
                next[j+1]=next[j+1]+work[j];
            }
            if(i<m)next[0]=next[0]+newton[i];
            work=std::move(next);
        }
        assert(plan.to_monomial(newton)==work);
        checks+=2*n;
    }
    V a(1,K(0)),big(150,K(1));
    using P=eez::daily::NewtonBasisPlan<K,decltype(conv)>;
    try{(void)P(a,K(0),K(1),conv,0);assert(false);}catch(const std::length_error&){}
    try{(void)P({},K(0),K(1),conv).to_newton(a);assert(false);}catch(const std::invalid_argument&){}
    const auto broken=[](auto,auto){return V{};};
    try{(void)eez::daily::NewtonBasisPlan<K,decltype(broken)>(big,K(0),K(1),broken);
        assert(false);}catch(const std::length_error&){}
    return checks;
}
int main(){
    std::mt19937 rng(569113);
    std::cout<<run<2>(rng)+run<8>(rng)<<" direct conversion coefficients\n";
}
