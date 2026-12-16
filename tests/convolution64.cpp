#include <cassert>
#include <limits>
#include <random>
#include "../fast/convolution/Convolution64.hpp"
using U=std::uint64_t;
using W=__uint128_t;
using namespace eez::fast;
int main(){
    std::mt19937_64 rng(119934);
    constexpr U hi=std::numeric_limits<U>::max();
    for(int t=0;t<1850;++t){
        std::vector<U> a(rng()%100),b(rng()%98);
        const U m=t%5==0?1:t%5==1?998244353:t%5==2?hi-t:t%5==3?U(1)<<63:1+(rng()%hi);
        for(U& x:a)x=t%5?rng():rng()%20;
        for(U& x:b)x=t%6?rng():rng()%20;
        if(t%17==0)std::fill(a.begin(),a.end(),0);
        const auto c=convolution_mod_u64(a,b,m),d=convolution_wrap_u64(a,b);
        std::vector<U> x(a.empty()||b.empty()?0:a.size()+b.size()-1),y(x.size());
        for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j){
            x[i+j]=U((x[i+j]+W(a[i])*b[j]%m)%m);
            y[i+j]+=a[i]*b[j];
        }
        assert(c==x && d==y);
    }
    const std::vector<U> x(90,hi-1),y(80,hi-2);
    try{(void)convolution_mod_u64(x,y,0);assert(false);}catch(const std::invalid_argument&){}
    try{(void)convolution_mod_u64(x,y,hi,8);assert(false);}catch(const std::length_error&){}
    try{(void)convolution_mod_u64(x,y,hi,10000);assert(false);}catch(const std::length_error&){}
    const auto z=convolution_mod_u64(x,y,hi);
    for(std::size_t i=0;i<z.size();++i)assert(z[i]==2*std::min({i+1,x.size(),y.size(),z.size()-i}));
}
