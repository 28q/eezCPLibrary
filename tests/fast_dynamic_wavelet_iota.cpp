#include "../data-structure/DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

namespace {
using U=std::uint64_t;
using Plane=eez::detail::WaveletIotaPlane;
std::size_t planes=0, bits=0, arrays=0, queries=0, edits=0;

// Independent source-plane oracle: stable-partition explicit original values
// after checking both bitplanes in their *original* order at this stage.
void check_planes(int n,int width){
    std::vector<int> a(static_cast<std::size_t>(n));
    std::iota(a.begin(),a.end(),0);
    std::vector<U> words((std::size_t(n)+63)/64,~U(0));
    U earlier=0;
    for(int s=width-1;s>=0;--s){
        auto plan=Plane::make(n,s,earlier);
        for(int p=0;p<2&&p<=s;++p){
            const int bit_index=s-p;
            plan.emit(words,n,bit_index);
            for(int i=0;i<n;++i)
                assert(((words[i>>6]>>(i&63))&1)==((U(a[i])>>bit_index)&1));
            if(n&63)assert((words.back()>>(n&63))==0);
            ++planes;bits+=static_cast<std::size_t>(n);
        }
        const auto zero=[s](int x){return ((U(x)>>s)&1)==0;};
        assert(Plane::zeros(n,s)==int(std::count_if(a.begin(),a.end(),zero)));
        std::stable_partition(a.begin(),a.end(),zero);
        if(0<s&&s<31&&((U(n)>>s)&1))earlier+=(U(n)>>(s+1))+1;
    }
}

template<class T,int W>
void check_cases(const std::vector<int>& sizes,T max_value){
    using Matrix=eez::DynamicWaveletMatrix<T,W>;
    std::mt19937_64 rng(97191+W+5*sizeof(T));
    Matrix matrix(std::vector<T>{max_value,T(0),max_value});
    for(int n:sizes){
        assert(!n||U(n-1)<=U(max_value));
        std::vector<T> a(static_cast<std::size_t>(n));
        for(int i=0;i<n;++i)a[i]=T(i);
        matrix.build_iota(n);++arrays;
        assert(matrix.size()==n&&matrix.to_vector()==a);
        auto one=[&](){
            const int size=int(a.size());
            const int l=int(rng()%U(size+1));
            const int r=l+int(rng()%U(size-l+1));
            const T x=(r>l&&rng()%2)?a[l+int(rng()%U(r-l))]:T(rng()&U(max_value));
            const int same=int(std::count(a.begin()+l,a.begin()+r,x));
            const int less=int(std::count_if(a.begin()+l,a.begin()+r,[&](T v){return v<x;}));
            assert(matrix.rank(x,l,r)==same&&matrix.range_freq(l,r,x)==less);
            const auto all=matrix.rank_all(l,r,x);
            assert(all.less==less&&all.equal==same&&all.greater==r-l-less-same);
            const auto p=std::find(a.begin()+l,a.begin()+r,x);
            assert(matrix.range_select(l,r,x,0)==(same?int(p-a.begin()):-1));
            assert(matrix.range_select(l,r,x,same)==-1);
            if(l<r){
                int at=l+int(rng()%U(r-l)),k=int(rng()%U(r-l));
                assert(matrix.access(at)==a[at]);
                std::vector<T> range(a.begin()+l,a.begin()+r);
                std::nth_element(range.begin(),range.begin()+k,range.end());
                assert(matrix.kth_smallest(l,r,k)==range[k]);
                std::array<int,3> ids{at,l,r-1};
                std::array<T,3> v{};
                matrix.access_many(ids.data(),ids.size(),v.data());
                assert(v[0]==a[at]&&v[1]==a[l]&&v[2]==a[r-1]);
            }
            ++queries;
        };
        for(int i=0;i<10;++i)one();
        if(n){
            const int p=n/2;
            const T other=a[p]==max_value?T(0):max_value;
            assert(matrix.set(p,other)==a[p]);
            assert(matrix.set(p,a[p])==other);edits+=2;
        }
        matrix.prepare_queries();
        for(int i=0;i<10;++i)one();
        matrix.prepare_quad_queries();
        for(int i=0;i<10;++i)one();
        for(int i=0;i<50;++i){
            int op=a.empty()?0:int(rng()%4);
            if(op==0){
                const int p=int(rng()%U(a.size()+1));
                const T x=i%2==0?max_value:T(rng()&U(max_value));
                matrix.insert(p,x);a.insert(a.begin()+p,x);
            }else{
                const int p=int(rng()%U(a.size()));
                if(op==1){
                    assert(matrix.erase(p)==a[p]);a.erase(a.begin()+p);
                }else if(op==2){
                    const T x=i%2==0?T(0):T(rng()&U(max_value));
                    assert(matrix.set(p,x)==a[p]);a[p]=x;
                }else{
                    matrix.push_back(max_value);a.push_back(max_value);
                    assert(matrix.pop_back()==max_value);a.pop_back();
                }
            }
            ++edits;one();
            if(i%13==3)matrix.prepare_queries();
            if(i%13==9)matrix.prepare_quad_queries();
        }
        assert(matrix.to_vector()==a);
        const auto copy=matrix;
        assert(copy.to_vector()==a);
        matrix.build_iota(0);
        assert(matrix.empty()&&matrix.to_vector().empty());
    }
}

void check_int_boundary(){
    for(int s=0;s<64;++s)for(int width=1;width<=64;++width){
        for(U start:{U(0),U(INT_MAX)-38,U(INT_MAX)+7,(U(1)<<63)-30,U(1)<<63}){
            U expect=0;
            for(int k=0;k<width;++k)expect|=(((start+U(k))>>s)&1)<<k;
            assert(Plane::bits(start,width,s)==expect);
            ++planes;bits+=std::size_t(width);
        }
    }
    for(int s=0;s<31;++s){
        const int zero=Plane::zeros(INT_MAX,s);
        assert(zero==int(U(1)<<30));
    }
    assert(Plane::zeros(INT_MAX,31)==INT_MAX);
}
}

int main(){
    check_int_boundary();
    for(int w:{1,2,3,7,8,9,12,16,31,32,63,64}){
        for(int n=0;n<=std::min(511,1<<std::min(w,10));++n)check_planes(n,w);
    }
    for(int n:{1023,1024,1025,1709,4095,4096,4097,7777,8191,8192,8193,16123})
        check_planes(n,31);
    check_cases<unsigned,1>({0,1,2},1);
    check_cases<int,2>({0,1,2,3,4},3);
    check_cases<unsigned,3>({0,1,3,5,7,8},7);
    check_cases<std::int8_t,64>({0,1,63,64,65,126,127,128},INT8_MAX);
    check_cases<std::uint8_t,64>({0,1,63,64,65,127,129,247,255,256},UINT8_MAX);
    check_cases<std::uint16_t,9>({0,1,3,63,64,65,127,129,247,511,512},511);
    const std::vector<int> sizes{0,1,2,3,17,62,63,64,65,69,127,128,129,251,255,256,
        257,513,769,1023,1024,1025,3501,4095,4096,4097,8191,8192,8193};
    check_cases<int,31>(sizes,INT_MAX);
    check_cases<std::uint64_t,64>(sizes,UINT64_MAX);
    std::cout<<planes<<" packed planes / "<<bits<<" bit checks / "<<arrays
             <<" arrays / "<<queries<<" query bundles / "<<edits<<" edits or edit pairs\n";
}
