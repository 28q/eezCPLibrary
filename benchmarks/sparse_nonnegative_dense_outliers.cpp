#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <string_view>
#include <vector>
using namespace eez::fast;
using U=std::uint64_t;
using W=__uint128_t;
using T=SparseNonnegativeTerm;
using V=std::vector<T>;
struct Test{V a,b,expected;};
static Test make(std::string_view name,U seed){
    const bool scattered=name=="scatter";
    const bool heavy=name=="heavy"||name=="heavy-stride";
    const bool strided=name=="stride"||name=="heavy-stride";
    const U n=name=="clean"?100'000:name=="one"?50'000:scattered?443:25'000;
    const U width=strided?1'000'000'007ULL:1;
    const U exceptions=name=="clean"||scattered?0:name=="one"?1:3;
    const U fa=heavy?170'000:1,fb=heavy?160'000:1;
    std::mt19937_64 g(seed);
    Test f;
    for (unsigned side=0;side<2;++side) {
        auto& x=side ? f.b:f.a;
        for(U i=0;i<n;++i)
            x.push_back({i*(scattered? (side?100'000'007ULL:1'000'000'000'000'000ULL) : width)+
                         (scattered ? g()%131'071 : 0), side?fb:fa});
        for(U i=0;i<exceptions;++i)
            x.push_back({(U(1)<<58)+g()%(U(1)<<61),2+(g()%31)});
    }
    if(scattered){for(T a:f.a)for(T b:f.b)f.expected.push_back({a.exponent+b.exponent,a.coefficient*b.coefficient});}
    else{
        for(U i=0;i<2*n-1;++i)
            f.expected.push_back({i*width,fa*fb*(i<n?1+i:2*n-1-i)});
        for(U i=n;i<f.a.size();++i)for(auto y:f.b)
            f.expected.push_back({f.a[i].exponent+y.exponent,f.a[i].coefficient*y.coefficient});
        for(U i=n;i<f.b.size();++i)for(U j=0;j<n;++j)
            f.expected.push_back({f.b[i].exponent+f.a[j].exponent,f.b[i].coefficient*f.a[j].coefficient});
    }
    std::sort(f.expected.begin(),f.expected.end(),[](auto a,auto b){return a.exponent<b.exponent;});
    std::size_t k=0;W mass=0;
    for(T t:f.expected){
        if(k&&f.expected[k-1].exponent==t.exponent)f.expected[k-1].coefficient+=t.coefficient;
        else f.expected[k++]=t;
        mass+=t.coefficient;
    }
    assert(mass<=~U(0));
    f.expected.resize(k);
    std::shuffle(f.a.begin(),f.a.end(),g);std::shuffle(f.b.begin(),f.b.end(),g);
    return f;
}
int main(int argc,char** argv) {
    auto name=argc>1? std::string_view(argv[1]):"raw";
    U seed=argc>2?std::strtoull(argv[2],nullptr,10):202612230131ULL;
    Test t=make(name,seed);
    SparseNonnegativeOptions o;
    if(name=="scatter")o.max_pair_products=0;
    if(argc>3&&std::string_view(argv[3])=="fold")o.method=SparseNonnegativeMethod::folded;
    const auto start=std::chrono::steady_clock::now();
    const auto r=sparse_nonnegative_convolution(t.a,t.b,o);
    const double s=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    if(r.status!=SparseNonnegativeStatus::exact||r.terms!=t.expected){std::cerr<<"mismatch\n";return 1;}
    std::cout<<name<<" nA="<<t.a.size()<<" nB="<<t.b.size()<<" t="<<t.expected.size()<<" got="<<r.terms.size()
             <<" status="<<int(r.status)<<" method="<<int(r.method)<<" folds="<<r.folds<<" maxL="<<r.largest_transform
             <<" s="<<std::setprecision(8)<<s<<'\n';
}
