#include "../data-structure/DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <utility>
#include <vector>

static std::uint64_t bit_checks, value_checks, edits;
using Byte=std::uint8_t;
using U=std::uint64_t;
using Bits=eez::DynamicBitVector;

static void check_bits(const Bits& b,const std::vector<Byte>& a,std::mt19937_64& rng,bool exhaustive) {
    std::array<std::vector<int>,2> pos;
    for(int i=0;i<int(a.size());++i)pos[a[i]].push_back(i);
    for(int t=0;t<2;++t){
        const auto& p=pos[t];
        const auto query=[&](int k){
            const int got=t?b.select1(k):b.select0(k);
            const int want=k>=0&&k<int(p.size())?p[k]:-1;
            assert(got==want);
            if(got>=0){
                assert(b.access(got)==bool(t));
                assert((t?b.rank1(got):b.rank0(got))==k);
            }
            ++bit_checks;
        };
        query(-1);query(int(p.size()));query(std::numeric_limits<int>::max());
        if(exhaustive)for(int k=0;k<int(p.size());++k)query(k);
        else if(!p.empty()){
            query(0);query(int(p.size())-1);
            for(int q=0;q<47;++q)query(int(rng()%p.size()));
        }
    }
}

static void bit_tests(std::mt19937_64& rng){
    Bits b;
    std::vector<Byte> a;
    check_bits(b,a,rng,true);
    for(int n=1;n<=11;++n)for(int mask=0;mask<(1<<n);++mask){
        a.assign(n,0);
        for(int i=0;i<n;++i)a[i]=Byte((mask>>i)&1);
        b.build(a,bool(mask&1));check_bits(b,a,rng,true);
    }
    for(int n:{31,63,64,65,127,128,129,255,256,257,3263,3264,3265,4095,4096,4097,8191,8192,8193,65535,65536,65537,160001})for(int kind=0;kind<8;++kind){
        a.assign(n,0);
        // Pack with dirty high tail bits. Zeros must never select padding.
        std::vector<U> packed((std::size_t(n)+63)/64,~U(0));
        for(int i=0;i<n;++i){
            bool v=kind==0?false:kind==1?true:kind==2?i==n-1:kind==3?i!=0:
                kind==4?(i/4096)%2==0:kind==5?i%257==0:
                kind==6?i%257!=0:(rng()&1)!=0;
            a[i]=Byte(v);
            if(!v)packed[i/64]&=~(U(1)<<(i%64));
        }
        b.build_packed(packed,n,bool(kind&1));
        check_bits(b,a,rng,n<10000);
        if(kind==7){
            b.prepare_queries();
            Bits old=b;
            const auto snapshot=a;
            for(int q=0;q<850;++q){
                const int i=int(rng()%a.size());
                const bool v=(rng()&1)!=0;
                switch(q%4){
                case 0:b.insert_rank(i,v);a.insert(a.begin()+i,Byte(v));break;
                case 1:b.erase_rank(i);a.erase(a.begin()+i);break;
                case 2:b.set_rank(i,v);a[i]=Byte(v);break;
                default:{
                    const int j=int(rng()%a.size());
                    b.move_rank(i,j,v);
                    a.erase(a.begin()+i);a.insert(a.begin()+j,Byte(v));break;
                }
                }
                ++edits;
                if((q%73)==0){
                    check_bits(b,a,rng,false);
                    if(q%2)b.prepare_queries();
                    check_bits(b,a,rng,false);check_bits(old,snapshot,rng,false);
                }
            }
        }
    }
    const int cap=EEZ_BV_WORDS*64;
    a.assign(cap-5,0);
    for(int i=0;i<int(a.size());++i)a[i]=Byte(i%3==2);
    b.build(a,false);
    for(int i=0;i<1150;++i){
        const int p=i%2?std::min(i,int(a.size())):int(a.size());
        if(i%7==0){b.erase_rank(p-1);a.erase(a.begin()+p-1);}
        else{b.insert_rank(p,i%3!=0);a.insert(a.begin()+p,Byte(i%3!=0));}
        ++edits;
        if(i%19==0)check_bits(b,a,rng,false);
    }
    while(!a.empty()){
        const int p=(a.size()&1)?0:int(a.size())-1;
        b.erase_rank(p);a.erase(a.begin()+p);++edits;
        if(a.size()%257==0)check_bits(b,a,rng,true);
    }
    check_bits(b,a,rng,true);
    b.clear();b.insert_rank(0,true);a.push_back(1);check_bits(b,a,rng,true);
}

template<class T,int W>
static void expect(const eez::DynamicWaveletMatrix<T,W>& wm,const std::vector<T>& a,int l,int r,T x,int k,int want){
    const int got=wm.range_select(l,r,x,k);
    assert(got==want);
    if(got>=0){
        assert(l<=got&&got<r&&a[got]==x);
        assert(wm.rank(x,l,got)==k);
    }
    if(l==0&&r==int(a.size()))assert(wm.select(x,k)==want);
    ++value_checks;
}

template<class T,int W>
static void check_range(const eez::DynamicWaveletMatrix<T,W>& wm,const std::vector<T>& a,int l,int r,T x,std::mt19937_64& rng,bool all){
    std::vector<int> p;
    for(int i=l;i<r;++i)if(a[i]==x)p.push_back(i);
    expect(wm,a,l,r,x,-1,-1);
    expect(wm,a,l,r,x,int(p.size()),-1);
    if(all){
        for(int k=0;k<int(p.size());++k)expect(wm,a,l,r,x,k,p[k]);
    }else if(!p.empty()){
        const int k=int(rng()%p.size());
        expect(wm,a,l,r,x,0,p.front());expect(wm,a,l,r,x,k,p[k]);
        expect(wm,a,l,r,x,int(p.size())-1,p.back());
    }
}

template<int W,int MaxN>
static void exhaustive(std::mt19937_64& rng){
    for(int n=0,states=1;n<=MaxN;++n,states<<=W)for(int code=0;code<states;++code){
        std::vector<int> a(n);
        for(int i=0;i<n;++i)a[i]=(code>>(W*i))&((1<<W)-1);
        const eez::DynamicWaveletMatrix<int,W> wm(a);
        for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)
            for(int x=-1;x<=(1<<W);++x)check_range(wm,a,l,r,x,rng,true);
    }
}

template<class T,int W>
static void edited(std::mt19937_64& rng){
    constexpr int bits=std::min(W,std::numeric_limits<T>::digits);
    constexpr U mask=~U(0)>>(64-bits);
    const auto val=[&](int mod){return T((mod?rng()%unsigned(mod):rng())&mask);};
    for(int kind=0;kind<5;++kind){
        const int n=kind==0?0:kind==1?63:kind==2?4097:kind==3?19000:65569;
        std::vector<T> a(n);
        for(int i=0;i<n;++i)
            a[i]=kind==1?T(mask):kind==2?T((i/67)%2?mask:0):kind==3?val(13):val(0);
        eez::DynamicWaveletMatrix<T,W> wm(a);
        auto old=wm;const auto snapshot=a;
        auto query=[&](const auto& h,const auto& data,int z){
            const int size=int(data.size());
            int l=int(rng()%U(size+1)),r=int(rng()%U(size+1));
            if(l>r)std::swap(l,r);
            if(z%3==0){l=0;r=size;}
            else if(z%7==0)r=std::min(r,l+1);
            T x= l<r&&z%4?data[l+int(rng()%U(r-l))]:val(z%2?5:0);
            if constexpr(std::numeric_limits<T>::is_signed)if(z%43==0)x=T(-1);
            check_range(h,data,l,r,x,rng,false);
            expect(h,data,l,r,x,std::numeric_limits<int>::max(),-1);
        };
        for(int q=0;q<830;++q){
            if(q%10==1){
                const int i=int(rng()%U(a.size()+1));
                const T x=q&1?val(7):val(0);
                wm.insert(i,x);a.insert(a.begin()+i,x);++edits;
            }else if(!a.empty()&&q%10==2){
                const int i=int(rng()%a.size());
                assert(wm.erase(i)==a[i]);a.erase(a.begin()+i);++edits;
            }else if(!a.empty()&&q%10<=6){
                const int i=int(rng()%a.size());
                const T x=q%4==0?a[i]:q%2?val(9):val(0);
                assert(wm.set(i,x)==a[i]);a[i]=x;++edits;
            }
            if(q%113==0)wm.prepare_queries();
            if(q%113==2)wm.prepare_quad_queries();
            if(q%3==0)query(wm,a,q);
            if(q%53==0)query(old,snapshot,q);
        }
        auto moved=std::move(wm);
        for(int i=0;i<61;++i)query(moved,a,i);
        wm.clear();wm.push_back(T(mask));assert(wm.select(T(mask),0)==0);
    }
}

static void prepared_cutoffs(std::mt19937_64& rng){
    for(int n:{0,1,4,5,15,16,17,63,64,65,132,4097}){
        std::vector<U> a(n);
        for(int i=0;i<n;++i)a[i]=i%8==0?UINT64_MAX:i%5==0?5:0;
        eez::DynamicWaveletMatrix<U,64> wm(a);
        wm.prepare_quad_queries();
        for(int l=0;l<=std::min(n,12);++l)for(int len=0;len<=20&&l+len<=n;++len)
            for(U x:{U(0),U(5),U(123456789),U(UINT64_MAX)})
                check_range(wm,a,l,l+len,x,rng,true);
        for(U x:{U(0),U(5),U(123456789),U(UINT64_MAX)})
            check_range(wm,a,0,n,x,rng,true);
    }
}

template<class T,int W>
static void quad_history(std::mt19937_64& rng){
    using M=eez::DynamicWaveletMatrix<T,W>;
    constexpr int bits=std::min(W,std::numeric_limits<T>::digits);
    constexpr U mask=~U(0)>>(64-bits);
    for(int n:{17,18,63,64,65,80,127,128,129,193,255,256,257,1023,1024,1025})for(int shape=0;shape<4;++shape){
        auto make=[&](int i)->T {
            const U fixed=U(1)<<(bits-1);
            if(shape==0)return T((U(i%4)^U((i/64)&1))&mask);
            if(shape==1)return T(i%61==0?mask:(i%64==7?fixed:0));
            if(shape==2)return T(i%65==0?0:(i/33)%2?fixed:mask);
            return T(rng()&mask);
        };
        std::vector<T> a(n);
        for(int i=0;i<n;++i)a[i]=make(i);
        M w(a);
        w.prepare_quad_queries();
        const M saved=w;
        const auto original=a;
        const auto check=[&](const M& m,const std::vector<T>& b,int step){
            const int len=int(b.size());
            int l=int(rng()%U(len+1)),r=int(rng()%U(len+1));
            if(l>r)std::swap(l,r);
            if(step%4==0){l=0;r=len;}
            if(step%4==1&&len>=18){
                const int at=std::min(len-1,((step/4)+1)*64);
                l=std::max(0,at-13-step%3);
                r=std::min(len,l+17+(step%71));
            }
            T x=l<r?b[l+int(rng()%U(r-l))]:T(0);
            if(step%5==0)x=T((U(x)^1)&mask);
            if(step%5==1)x=T(mask);
            if(step%5==2)x=T(0);
            check_range(m,b,l,r,x,rng,step%11==0);
        };
        for(int z=0;z<115;++z)check(w,a,z);
        for(int e=0;e<18;++e){
            const int i=int(rng()%a.size());
            if(e%6==0){const T x=make(i+e);w.insert(i,x);a.insert(a.begin()+i,x);}
            else if(e%6==1){assert(w.erase(i)==a[i]);a.erase(a.begin()+i);}
            else{const T x=make(i+e);assert(w.set(i,x)==a[i]);a[i]=x;}
            ++edits;
            for(int z=0;z<6;++z)check(w,a,6*e+z);
            w.prepare_quad_queries();
            for(int z=0;z<13;++z){check(w,a,13*e+z);check(saved,original,13*e+z);}
        }
    }
}

int main(){
    std::mt19937_64 rng(14204400189ull);
    bit_tests(rng);
    prepared_cutoffs(rng);
    exhaustive<1,8>(rng);exhaustive<2,4>(rng);exhaustive<3,3>(rng);
    edited<int,1>(rng);edited<int,2>(rng);edited<int,3>(rng);
    edited<std::uint8_t,64>(rng);
    edited<std::uint32_t,31>(rng);
    edited<U,64>(rng);
    quad_history<int,1>(rng);quad_history<int,2>(rng);quad_history<int,3>(rng);
    quad_history<std::uint8_t,64>(rng);quad_history<U,64>(rng);
    std::cout<<"select bit="<<bit_checks<<" value="<<value_checks<<" edits="<<edits<<'\n';
}
