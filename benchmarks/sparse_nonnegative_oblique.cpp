// Oblique sparse supports: verify every output against an independently implemented
// convolution on the underlying nonoverlapping integer grid. No candidate support,
// library roots, packing plan, or output from another library run is used as oracle.
// Usage: ./bench [rank: 2|3] [scale] [seed] [mode: default|deterministic] [mass: normal|heavy]
// Example: ./bench 2 1640 117 deterministic normal  (about 200,000 output terms)
//          ./bench 3 52   117 deterministic heavy   (total mass exactly UINT64_MAX)
#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#if defined(__linux__)
#include <sys/resource.h>
#endif

namespace {
using U=std::uint64_t;
using W=__uint128_t;
using Term=eez::fast::SparseNonnegativeTerm;
struct Cell { int i,j,k; U coefficient; };
struct Data {
    int x,y,z;
    U d,e,f;
    std::vector<Cell> a,b;
};
Data make_data(int rank,int scale,U seed,bool heavy) {
    Data g=rank==2 ? Data{scale,31,1,1000000000007ULL,618033988767ULL,0,{},{}}
                   : Data{22,23,scale,395769072937709ULL,752549721647045ULL,309231581326395ULL,{},{}};
    std::mt19937_64 rng(seed);
    for (int side=0;side<2;++side) {
        auto& v=side?g.b:g.a;
        U sum=0;
        for(int i=0;i<g.x;++i)for(int j=0;j<g.y;++j)for(int k=0;k<g.z;++k) {
            if(rng()%100<(side?11u:7u)) continue;
            U w=1+rng()%23;
            v.push_back({i,j,k,w});sum+=w;
        }
        if(heavy) v.at(v.size()/3).coefficient+=(side?0x100000001ULL:0xffffffffULL)-sum;
    }
    return g;
}
U power(U a,unsigned b,unsigned p) {
    U x=1;
    while(b){if(b&1)x=x*a%p;a=a*a%p;b>>=1;}
    return x;
}
void transform(std::vector<unsigned>& a,bool inverse,unsigned p) {
    const auto n=a.size();
    for(std::size_t i=1,j=0;i<n;++i){
        auto bit=n/2;while(j&bit){j^=bit;bit>>=1;}j^=bit;
        if(i<j)std::swap(a[i],a[j]);
    }
    for(std::size_t h=1;h<n;h*=2){
        U step=power(3,unsigned((p-1)/(2*h)),p);
        if(inverse)step=power(step,p-2,p);
        for(std::size_t off=0;off<n;off+=2*h){
            U w=1;
            for(auto k=off;k<off+h;++k){
                const unsigned u=a[k],v=unsigned(a[k+h]*w%p);
                a[k]=u+v>=p?u+v-p:u+v;
                a[k+h]=u>=v?u-v:u+p-v;
                w=w*step%p;
            }
        }
    }
    if(inverse){const U s=power(n,p-2,p);for(auto& x:a)x=unsigned(x*s%p);}
}
template<class Result> unsigned moment_count(const Result& r) {
    if constexpr(requires { r.support_moment_sketches; }) return r.support_moment_sketches;
    else return 0;
}
std::size_t verify(const Data& g,const std::vector<Term>& out) {
    const int ny=2*g.y-1,nz=2*g.z-1;
    const auto index=[&](int i,int j,int k){return (std::size_t(i)*ny+j)*nz+k;};
    const auto length=std::size_t(2*g.x-1)*ny*nz;
    std::size_t n=1;while(n<length)n*=2;
    std::vector<std::pair<U,std::size_t>> keys;
    for(int i=0;i<2*g.x-1;++i)for(int j=0;j<ny;++j)for(int k=0;k<nz;++k)
        keys.emplace_back(28+g.d*i+g.e*j+g.f*k,index(i,j,k));
    std::sort(keys.begin(),keys.end());
    for(std::size_t i=1;i<keys.size();++i)if(keys[i].first==keys[i-1].first)
        throw std::runtime_error("noninjective fixture");
    U sa=0,sb=0;for(auto t:g.a)sa+=t.coefficient;for(auto t:g.b)sb+=t.coefficient;
    W returned_mass=0;
    for(auto t:out){if(!t.coefficient)throw std::runtime_error("zero term");returned_mass+=t.coefficient;}
    if(returned_mass!=W(sa)*sb)throw std::runtime_error("wrong total mass");
    W modulus=1;
    for(unsigned p:{998244353u,1004535809u,469762049u}) {
        if((p-1)%n)throw std::runtime_error("unsupported reference transform length");
        std::vector<unsigned> x(n),y(n);
        for(auto t:g.a)x[index(t.i,t.j,t.k)]=unsigned(t.coefficient%p);
        for(auto t:g.b)y[index(t.i,t.j,t.k)]=unsigned(t.coefficient%p);
        transform(x,false,p);transform(y,false,p);
        for(std::size_t i=0;i<n;++i)x[i]=unsigned(U(x[i])*y[i]%p);
        transform(x,true,p);
        std::size_t at=0;
        for(auto [e,k]:keys) {
            if(at<out.size()&&out[at].exponent<e)throw std::runtime_error("unexpected exponent");
            const U actual=at<out.size()&&out[at].exponent==e?out[at++].coefficient:0;
            if(actual%p!=x[k])throw std::runtime_error("wrong coefficient");
        }
        if(at!=out.size())throw std::runtime_error("unexpected tail");
        modulus*=p;
        if(modulus>W(sa)*sb)break;
    }
    return length;
}
} // namespace

int main(int argc,char** argv) {
    using namespace eez::fast;
    const int rank=argc>1?std::stoi(argv[1]):2;
    const int scale=argc>2?std::stoi(argv[2]):(rank==2?80:8);
    const U seed=argc>3?std::stoull(argv[3]):71;
    const std::string mode=argc>4?argv[4]:"deterministic",mass=argc>5?argv[5]:"normal";
    if((rank!=2&&rank!=3)||scale<1||scale>(rank==2?3500:200)||
       (mode!="default"&&mode!="deterministic")||(mass!="normal"&&mass!="heavy"))
        throw std::invalid_argument("invalid rank, scale, mode or mass");
    const auto g=make_data(rank,scale,seed,mass=="heavy");
    std::vector<Term>a,b;
    for(int side=0;side<2;++side){
        auto& v=side?b:a;
        for(auto t:side?g.b:g.a)v.push_back({(side?17u:11u)+g.d*t.i+g.e*t.j+g.f*t.k,t.coefficient});
        std::sort(v.begin(),v.end(),[](Term u,Term w){return u.exponent<w.exponent;});
    }
    SparseNonnegativeOptions opt;
    opt.method=SparseNonnegativeMethod::deterministic;
    const auto wall=std::chrono::steady_clock::now();const auto cpu=std::clock();
    const auto r=mode=="default"?sparse_nonnegative_convolution(a,b):sparse_nonnegative_convolution(a,b,opt);
    const double cpu_s=double(std::clock()-cpu)/CLOCKS_PER_SEC;
    const double wall_s=std::chrono::duration<double>(std::chrono::steady_clock::now()-wall).count();
    if(r.status!=SparseNonnegativeStatus::exact)throw std::runtime_error("not exact");
    std::cout<<"rank="<<rank<<" scale="<<scale<<" seed="<<seed<<" mode="<<mode<<" mass="<<mass
             <<" a="<<a.size()<<" b="<<b.size()<<" T="<<r.terms.size()<<" CPU="<<cpu_s<<" wall="<<wall_s
             <<" interpolations="<<r.support_interpolations<<" bucket_levels="<<r.support_bucket_levels
             <<" moment_sketches="<<moment_count(r);
#if defined(__linux__)
    rusage u{};getrusage(RUSAGE_SELF,&u);std::cout<<" RSS_KiB="<<u.ru_maxrss;
#endif
    std::cout<<'\n';
    std::cout<<"independently checked output bins: "<<verify(g,r.terms)<<'\n';
}
