#include "../fast/data-structure/WidePrefixSum.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

template<class U> void test_width() {
    using Tree=eez::fast::WidePrefixSum<U>;
    using I=unsigned __int128;
    std::mt19937_64 rng(0xff270051u+sizeof(U));
    for(int n: {0,1,2,7,8,9,15,16,17,31,32,33,63,64,65,127,128,129,255,256,257,511,512,513,4095,4096,4097,65535,65536,65537}) {
        std::vector<U> a(n);
        for(auto& x:a) x=static_cast<U>(rng());
        Tree x(a),z(n);
        assert(x.size()==n && z.size()==n && z.sum(0,n)==0);
        for(int it=0;it<12;++it) {
            for(int j=0;j<70 && n;++j) {
                int pos=(j==0)?0:(j==1?n-1:int(rng()%n));
                U val=j%3==0?~U(0):static_cast<U>(rng());
                x.add(pos,val);a[pos]+=val;
            }
            std::vector<I> p(n+1,0);
            for(int j=0;j<n;++j) p[j+1]=p[j]+static_cast<I>(a[j]);
            for(int j=0;j<=n;++j) assert(x.prefix_sum(j)==static_cast<U>(p[j]));
            auto range=[&](int l,int r){assert(x.sum(l,r)==static_cast<U>(p[r]-p[l]));};
            for(int j=0;j<=n;++j){range(j,j);if(j<n)range(j,j+1);}
            range(0,n); if(n<=65) for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)range(l,r);
            for(int j=0;j<888;++j) {
                int l=int(rng()%(n+1)),r=int(rng()%(n+1)); if(l>r)std::swap(l,r);
                range(l,r);
            }
        }
        if(n){Tree copy(x);copy.add(n-1,1);assert(copy.sum(n-1,n)==U(x.sum(n-1,n)+U(1)));}
    }
    bool threw=false;
    try{Tree negative(-1);}catch(const std::length_error&){threw=true;}
    assert(threw);
    const int n=1<<20;
    Tree t(n);
    for(int i:{0,7,15,63,255,4095,65535,262143,n-1})t.add(i,~U(0));
    assert(t.prefix_sum(n)==U(0)-U(9));
    assert(t.sum(n-1,n)==~U(0));
}
int main(){test_width<std::uint32_t>();test_width<std::uint64_t>();std::cout<<"wide prefix sum: OK\n";}
