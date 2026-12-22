#include "../fast/data-structure/DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <climits>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <type_traits>
#include <vector>

namespace {
using U=std::uint64_t;
std::size_t masks=0,positions=0,edits=0;
template<class T,int W>
void check(const eez::DynamicWaveletMatrix<T,W>& w,const std::vector<T>& a,int l,int r,T b){
    std::vector<U> want((std::size_t(r-l)+63)/64);
    int count=0;
    for(int i=l;i<r;++i)if(a[i]<b){const int k=i-l;want[k>>6]|=U(1)<<(k&63);++count;}
    assert(w.less_positions_packed(l,r,b)==want);
    if(l==0&&r==int(a.size()))assert(w.less_positions_packed(b)==want);
    assert(w.range_freq(l,r,b)==count);
    ++masks;positions+=std::size_t(r-l);
}
template<class M,class T>
void touch(M& w,const std::vector<T>& a,T mask,int step){
    for(int i=0;i<int(a.size());i+=step){
        const T other=T(a[i]^mask);
        assert(w.set(i,other)==a[i]);
        assert(w.set(i,a[i])==other);
        edits+=2;
    }
}
void exhaustive(){
    using M=eez::DynamicWaveletMatrix<int,3>;
    std::vector<int> a;
    for(int n=0;n<=7;++n){
        a.resize(n);int choices=1;for(int i=0;i<n;++i)choices*=3;
        for(int code=0;code<choices;++code){
            int p=code;for(int& x:a){x=p%3;p/=3;}
            M w(a);
            if(n)touch(w,a,7,n);
            for(int b=-1;b<=4;++b)check(w,a,0,n,b);
            w.prepare_queries();
            for(int b=-1;b<=4;++b)check(w,a,0,n,b);
            w.prepare_quad_queries();
            for(int b=-1;b<=4;++b)check(w,a,0,n,b);
            if(n<=5)for(int l=0;l<=n;++l)for(int r=l;r<=n;++r){
                check(w,a,l,r,-1);check(w,a,l,r,1);check(w,a,l,r,2);
                check(w,a,l,r,3);check(w,a,l,r,8);
            }
        }
    }
}
template<class T,int W>
void cross(std::uint64_t seed,T top){
    using M=eez::DynamicWaveletMatrix<T,W>;
    std::mt19937_64 rng(seed);
    for(int n:{0,1,2,4,5,63,64,65,66,127,128,129,511,512,513,821,4095,4096,4097,8203}){
        for(int shape=0;shape<5;++shape){
            auto draw=[&]()->T{
                if(shape==0)return top;
                if(shape==1)return T(0);
                if(shape==2)return rng()%19?top:T(0);
                if(shape==3)return T(rng()%7&U(top));
                return T(rng()&U(top));
            };
            std::vector<T> a(static_cast<std::size_t>(n));
            for(T& x:a)x=draw();
            M w(a);
            if(n)touch(w,a,top,n);
            auto check_all=[&](){
                const int size=int(a.size());
                auto ranges=[&](T b){
                    check(w,a,0,size,b);
                    const int l=int(rng()%(U(size)+1));
                    const int r=l+int(rng()%(U(size-l)+1));
                    check(w,a,l,r,b);
                };
                ranges(T(0));ranges(T(1));ranges(top);ranges(T(T(top)/T(2)));
                ranges(std::numeric_limits<T>::max());
                if constexpr(std::is_signed_v<T>) {
                    ranges(T(-1));ranges(std::numeric_limits<T>::min());
                }
                if(!a.empty())ranges(a[rng()%a.size()]);
                for(int i:{1,31,63,64,65,127,128,511,512})if(i<size){
                    check(w,a,i,std::min(size,i+66),top);
                    check(w,a,i,size,T(top/2));
                }
            };
            check_all();w.prepare_queries();check_all();w.prepare_quad_queries();check_all();
            for(int it=0;it<45;++it){
                const unsigned op=a.empty()?0:unsigned(rng()%3);
                const int p=int(rng()%(a.size()+std::size_t(op==0)));
                if(op==0){const T x=draw();w.insert(p,x);a.insert(a.begin()+p,x);}
                else if(op==1){assert(w.erase(p)==a[p]);a.erase(a.begin()+p);}
                else{const T x=draw();assert(w.set(p,x)==a[p]);a[p]=x;}
                ++edits;
                if(it%6==0)check_all();
                if(it%17==0)w.prepare_quad_queries();
            }
            check_all();w.prepare_queries();check_all();w.prepare_quad_queries();check_all();
            assert(w.to_vector()==a);
        }
    }
}
void targeted(){
    using M=eez::DynamicWaveletMatrix<int,4>;
    std::vector<int> a(8195);
    for(int i=0;i<int(a.size());++i)
        a[i]=(i%7==0)?0:i%3==0?1:i%3==1?9:10;
    M w(a);
    touch(w,a,15,67);
    // b=5 has no equal cohort early but an already-small cohort survives.
    // b=8 selects all zero-high digits; b=16 exceeds the stored bit width.
    for(int prep=0;prep<3;++prep){
        if(prep==1)w.prepare_queries();
        if(prep==2)w.prepare_quad_queries();
        for(int b:{-1,0,1,2,3,4,5,6,7,8,9,10,11,16,INT_MAX})
            for(int l:{0,1,31,32,63,64,65,127,128,129,511,512,4095})
                for(int r:{l,l+1,l+4,l+5,l+64,l+65,int(a.size())})
                    check(w,a,l,r,b);
        assert(w.to_vector()==a);
    }
}
}
int main(){
    exhaustive();targeted();
    {
        eez::DynamicWaveletMatrix<unsigned,9> wm;
        wm.build_iota(129);
        std::vector<unsigned> values(129);
        for(unsigned i=0;i<values.size();++i)values[i]=i;
        check(wm,values,0,129,64U);
        check(wm,values,63,129,128U);
        check(wm,values,0,129,512U);
        wm.prepare_quad_queries();
        check(wm,values,63,128,127U);
    }
    cross<unsigned,1>(359,1);
    cross<std::uint16_t,13>(78,8191);
    cross<std::uint8_t,64>(274,255);
    cross<int,31>(94,INT_MAX);
    cross<U,64>(15,UINT64_MAX);
    std::cout<<masks<<" exact masks / "<<positions<<" checked positions / "<<edits<<" edits\n";
}
