#include "../fast/data-structure/DynamicWaveletMatrix.hpp"
#include <array>
#include <climits>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

namespace {
using U=std::uint64_t;
std::size_t mask_calls=0,positions=0,edits=0;
template<class T,int W>
void check_range(const eez::DynamicWaveletMatrix<T,W>& wm,const std::vector<T>& input,int l,int r,T x){
    std::vector<U> expect((std::size_t(r-l)+63)/64);
    int count=0;
    for(int i=l;i<r;++i)if(input[i]==x){const int p=i-l;++count;expect[p>>6]|=U(1)<<(p&63);}
    assert(wm.equal_positions_packed(l,r,x)==expect);
    if(l==0&&r==int(input.size()))assert(wm.equal_positions_packed(x)==expect);
    assert(wm.size()==int(input.size())&&wm.rank(x,l,r)==count);
    ++mask_calls;positions+=std::size_t(r-l);
}
template<class T,int W>
void check(const eez::DynamicWaveletMatrix<T,W>& wm,const std::vector<T>& input,T x){
    check_range(wm,input,0,int(input.size()),x);
}

void exhaustive(){
    using M=eez::DynamicWaveletMatrix<int,3>;
    std::vector<int> v;
    for(int n=0;n<=7;++n){
        v.resize(n);int num=1;for(int i=0;i<n;++i)num*=3;
        for(int code=0;code<num;++code){
            int p=code;for(auto& x:v){x=p%3;p/=3;}
            M a(v);
            for(int x=-1;x<=3;++x)check(a,v,x);
            a.prepare_quad_queries();
            for(int x=-1;x<=3;++x)check(a,v,x);
            check(a,v,8);
            if(n<=5)for(int l=0;l<=n;++l)for(int r=l;r<=n;++r){
                check_range(a,v,l,r,code%4);
                check_range(a,v,l,r,-1);
            }
        }
    }
}

template<class T,int W>
void random_edges(std::uint64_t seed,T low,T high){
    using M=eez::DynamicWaveletMatrix<T,W>;
    std::mt19937_64 rng(seed);
    for(int n:{0,1,2,7,63,64,65,66,95,127,128,129,255,256,257,511,512,513,1023,1024,1025,4095,4096,4097,8211}){
        for(int shape=0;shape<6;++shape){
            std::vector<T> input(static_cast<std::size_t>(n));
            const auto rand_value=[&](){
                if(shape==0)return low;
                if(shape==1)return high;
                if(shape==2)return rng()%21?high:low;
                if(shape==3)return rng()%2?high:low;
                if(shape==4)return T((rng()%8)&U(high));
                return T(rng()&U(high));
            };
            for(auto& x:input)x=rand_value();
            M a(input);
            const auto queries=[&](){
                for(T x:{low,high,T(7),T(1)})check(a,input,x);
                if(!input.empty()){
                    check(a,input,input[rng()%input.size()]);
                    const int nnow=int(input.size());
                    const int l=int(rng()%std::uint64_t(nnow+1));
                    const int r=l+int(rng()%std::uint64_t(nnow-l+1));
                    check_range(a,input,l,r,high);
                    for(int start:{1,31,62,63,64,65,511,512,513})if(start<nnow){
                        const int len=std::min(nnow-start,70);
                        check_range(a,input,start,start+len,low);
                        check_range(a,input,start,nnow,high);
                    }
                }
                if constexpr(std::is_signed_v<T>){
                    check(a,input,static_cast<T>(-1));
                    check(a,input,std::numeric_limits<T>::min());
                }
            };
            queries();a.prepare_queries();queries();a.prepare_quad_queries();queries();
            {
                const auto copy=a;
                check(copy,input,high);
            }
            for(int i=0;i<60;++i){
                int type=int(rng()%3);
                if(input.empty())type=0;
                const int k=type==0?int(rng()%(input.size()+1)):int(rng()%input.size());
                if(type==0){
                    const auto x=i%2?rand_value():high;
                    a.insert(k,x);input.insert(input.begin()+k,x);
                }else if(type==1){
                    assert(a.erase(k)==input[k]);input.erase(input.begin()+k);
                }else{
                    const auto x=i%2?rand_value():low;
                    assert(a.set(k,x)==input[k]);input[k]=x;
                }
                ++edits;
                if(i%5==0)queries();
                if(i%17==0)a.prepare_quad_queries();
            }
            queries();a.prepare_quad_queries();queries();
            a.clear();input.clear();queries();
        }
    }
}
void sparse_ranges(){
    using M=eez::DynamicWaveletMatrix<U,64>;
    constexpr int n=40017,left=57,right=n-63;
    for(int count:{0,1,4,8,16,17,32,256}){
        std::vector<U> a(n);
        for(int i=0;i<n;++i)a[i]=U(i)^((i%2)?(U(1)<<40):0);
        for(int j=0;j<count;++j)a[left+(right-left-1)*j/std::max(1,count-1)]=UINT64_MAX;
        a[left-1]=a[right]=UINT64_MAX; // Equal values just outside the interval.
        M wm(a);
        for(int phase=0;phase<3;++phase){
            if(phase==0){
                for(int i=2;i<n;i+=2077){
                    const auto old=a[i];
                    assert(wm.set(i,old^(U(1)<<63))==old);
                    assert(wm.set(i,old)==(old^(U(1)<<63)));
                    edits+=2;
                }
            }else if(phase==1)wm.prepare_queries();
            else wm.prepare_quad_queries();
            check_range(wm,a,left,right,UINT64_MAX);
            check_range(wm,a,0,n-2,UINT64_MAX);
            check_range(wm,a,n-3,n,UINT64_MAX);
            check_range(wm,a,n,n,UINT64_MAX);
            for(int k=0;k<count;++k)assert(wm.range_select(left,right,UINT64_MAX,k)==
                left+(right-left-1)*k/std::max(1,count-1));
            assert(wm.range_select(left,right,UINT64_MAX,count)==-1);
            assert(wm.to_vector()==a);
        }
    }
}

void int_boundary_arithmetic(){
    constexpr int l=INT_MAX-129,r=INT_MAX;
    const auto result=eez::detail::equal_mask_reverse<1>(l,r,
        [](int,int,int){return std::pair<int,int>{INT_MAX-65,INT_MAX};},
        [](int,int a,int b,const auto& emit){
            assert(a==l&&b==r);
            emit(0x5555555555555555ULL,64);emit(0x5555555555555555ULL,64);emit(1,1);
        },
        [](int,int,int,int){assert(false);return 0;},
        [](U x){int count=0;for(;x;x&=x-1)++count;return count;});
    assert(result==std::vector<U>({0x5555555555555555ULL,0x5555555555555555ULL,1}));
}

}

int main(){
    exhaustive();
    sparse_ranges();
    int_boundary_arithmetic();
    random_edges<unsigned,1>(17,0,1);
    random_edges<std::uint64_t,64>(14,0,UINT64_MAX);
    random_edges<std::uint16_t,13>(123,0,8191);
    random_edges<std::uint8_t,64>(271,0,255);
    random_edges<int,31>(595,0,INT_MAX);
    std::cout<<mask_calls<<" exact masks / "<<positions<<" checked positions, "<<edits<<" edits\n";
}
