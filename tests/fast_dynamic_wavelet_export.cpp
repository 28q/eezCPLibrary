#include "../data-structure/DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <vector>
namespace {
using U=std::uint64_t;
std::uint64_t arrays=0,values=0,mutations=0;
template<class T,int W>T sample(std::mt19937_64& g,int mode){
    constexpr U limit=std::min<U>(~U(0)>>(64-W),U(std::numeric_limits<T>::max()));
    const U x=g()&limit;
    if(mode==0)return T(x);
    if(mode==1)return T(0);
    if(mode==2)return T(limit);
    if(mode==3)return T(g()%13==0?limit:0);
    if(mode==4)return T((x&(limit&1023))|(limit&~U(2047)));
    return T(x&63);
}
template<class T,int W>void eq(const eez::DynamicWaveletMatrix<T,W>& index,const std::vector<T>& truth){
    assert(index.to_vector()==truth);
    ++arrays;values+=truth.size();
    if(!truth.empty()){
        const int n=int(truth.size()),m=n/2;
        assert(index.access(0)==truth.front()&&index.access(m)==truth[m]&&index.access(n-1)==truth.back());
        assert(index.rank(truth[m],n)==std::count(truth.begin(),truth.end(),truth[m]));
    }
}
template<class T,int W>void verify(int n,int dist){
    std::mt19937_64 g(123529+1827*n+113*W+11*dist);
    std::vector<T> v(n);for(T& x:v)x=sample<T,W>(g,dist);
    eez::DynamicWaveletMatrix<T,W> a(v);
    a.reserve(n+120);
    eq(a,v);
    if(n){assert(a.set(n/2,T(U(v[n/2])^1U))==v[n/2]);v[n/2]=T(U(v[n/2])^1U);++mutations;}
    eq(a,v);
    a.prepare_queries();eq(a,v);
    a.prepare_quad_queries();eq(a,v);
    int loops=n>16000?18:n>5000?25:103;
    for(int step=0;step<loops;++step){
        int size=int(v.size());
        const int kind=int(g()%11);
        if(size==0||kind<3){
            const int at=kind==1?size:kind==2?0:int(g()%(size+1));
            const T x=sample<T,W>(g,int(g()%6));a.insert(at,x);v.insert(v.begin()+at,x);++mutations;
        }else if(kind<5){
            const int at=kind==3?int(g()%size):size-1;
            assert(a.erase(at)==v[at]);v.erase(v.begin()+at);++mutations;
        }else if(kind<9){
            const int at=int(g()%size);
            const T x=kind==8?v[at]:sample<T,W>(g,int(g()%6));
            assert(a.set(at,x)==v[at]);v[at]=x;++mutations;
        }else if(kind==9)a.prepare_queries();
        else a.prepare_quad_queries();
        eq(a,v);
        if(step%23==0)eq(a,v);
    }
    auto clone=a;
    eq(clone,v);
    a.clear();eq(a,{});
    auto moved=std::move(clone);eq(moved,v);
    for(T& x:v)x=sample<T,W>(g,(dist+2)%6);
    moved.build(v);eq(moved,v);
}
}
int main(){
    assert((eez::QuadIndex<std::uint32_t,1>().to_vector().empty()));
    const int sizes[]={0,1,2,7,31,63,64,65,127,128,129,255,256,257,767,1023,1024,1025,2047,3263,3264,3265,53248};
    for(int n:sizes){
        verify<std::uint32_t,1>(n,n%6);
        verify<std::uint8_t,64>(n,(n+1)%6);
        verify<std::int8_t,64>(n,(n+2)%6);
        verify<std::uint32_t,2>(n,(n+3)%6);
        verify<std::uint32_t,3>(n,(n+4)%6);
        verify<std::int32_t,31>(n,(n+5)%6);
        verify<std::uint64_t,64>(n,(n+2)%6);
    }
    std::cout<<arrays<<" exact arrays, "<<values<<" values, "<<mutations<<" edits\n";
}
