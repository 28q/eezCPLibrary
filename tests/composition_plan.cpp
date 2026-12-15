#include "../fast/fps/CompositionPlan.hpp"
#include <cassert>
#include <random>
#include <vector>
template<int M>
struct R {
    int v;
    explicit R(int x):v((x%M+M)%M){}
    bool operator==(const R&)const=default;
    R operator+(R b)const{return R(v+b.v);}
    R operator-(R b)const{return R(v-b.v);}
    R operator*(R b)const{return R(v*b.v);}
};
const auto conv=[](const auto& a,const auto& b){
    using F=typename std::decay_t<decltype(a)>::value_type;
    std::vector<F> c(a.size()+b.size()-1,F(0));
    for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];
    return c;
};
template<class F>
std::vector<F> scalar(const std::vector<F>& f,const std::vector<F>& g){
    int n=int(g.size());
    std::vector<F> v(n,F(0));
    for(auto it=f.rbegin();it!=f.rend();++it){
        v=conv(v,g);
        v.resize(n,F(0));
        v[0]=v[0]+*it;
    }
    return v;
}
template<int M>
void run(unsigned seed){
    using F=R<M>;using V=std::vector<F>;
    std::mt19937 rng(seed);
    for(int tc=0;tc<240;++tc){
        int n=rng()%65;
        V g(n,F(0)),a(n,F(0)),w(n,F(0));
        for(int i=1;i<n;++i)g[i]=F(rng()%M);
        for(int i=0;i<n;++i){a[i]=F(rng()%M);w[i]=F(rng()%M);}
        eez::fast::CompositionPlan p(g,conv);
        assert(p.size()==n);
        auto b=p.project(w),y=p.compose(a);
        assert(y==scalar(a,g));
        if(n){
            V power(n,F(0));power[0]=F(1);
            for(int i=0;i<n;++i){
                F x(0);for(int j=0;j<n;++j)x=x+w[j]*power[j];
                assert(b[i]==x);
                power=conv(power,g);
                power.resize(n,F(0));
            }
        }
        assert(p.compose(w)==scalar(w,g));
        if(n>=2){
            // Units ±1 exist for all tested rings, incl characteristic 2.
            F inv(tc%2?-1:1);g[1]=inv;
            auto q=eez::fast::revert_series(g,inv,conv);
            V want(n,F(0));want[1]=F(1);
            assert(scalar(g,q)==want&&scalar(q,g)==want);
            if(n<=22){
                V recurrence(n,F(0));
                for(int i=1;i<n;++i){
                    F b0=scalar(g,recurrence)[i];
                    recurrence[i]=(want[i]-b0)*inv;
                }
                assert(q==recurrence);
            }
        }
    }
}
int main(){
    run<2>(2641);run<4>(2642);run<8>(2643);run<9>(2644);run<101>(2645);
    using F=R<8>;using V=std::vector<F>;
    int bad=0;
    try{(void)eez::fast::CompositionPlan(V{F(1)},conv);}
    catch(const std::invalid_argument&){++bad;}
    eez::fast::CompositionPlan p(V{F(0),F(1)},conv);
    try{(void)p.compose({});}catch(const std::invalid_argument&){++bad;}
    try{(void)p.project({F(1)});}catch(const std::invalid_argument&){++bad;}
    try{(void)eez::fast::revert_series(V{F(0),F(2)},F(1),conv);}
    catch(const std::invalid_argument&){++bad;}
    auto wrong=[](const V&,const V&){return V{};};
    try{(void)eez::fast::CompositionPlan(V{F(0),F(1),F(0)},wrong);}
    catch(const std::invalid_argument&){++bad;}
    assert(bad==5);
}
