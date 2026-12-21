#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/Convolution64.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/Convolution64.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::fast {
namespace convolution64_detail {
using U=std::uint64_t;
using W=__uint128_t;
using F=std::uint32_t;
using S=std::size_t;
constexpr U p0=998244353,p1=754974721,p2=469762049,p01=p0*p1;
constexpr W product=W(p01)*p2;
constexpr S max_length=S(1)<<23;
static_assert(W(max_length)*(W(0xffffffff)*0xffffffff)<product);

template<U P>
constexpr F power(U x,U n){
    U out=1;
    while(n){if(n&1)out=out*x%P;x=x*x%P;n>>=1;}
    return F(out);
}
template<U P,U G>
std::vector<F> roots(S n){
    std::vector<F> r(n);
    for(S k=1;k<n;k*=2){
        const U w=power<P>(G,(P-1)/(2*k));
        r[k]=1;
        for(S j=1;j<k;++j)r[k+j]=F(r[k+j-1]*w%P);
    }
    return r;
}
template<U P>
void forward(std::vector<F>& a,const std::vector<F>& r){
    const S n=a.size();
    for(S k=n/2;k;k/=2) for(S i=0;i<n;i+=2*k){
        const F u0=a[i],v0=a[i+k];
        const F sum0=u0+v0;
        a[i]=sum0>=P?sum0-P:sum0;a[i+k]=u0>=v0?u0-v0:u0+P-v0;
        for(S j=1;j<k;++j){
            const F u=a[i+j],v=a[i+k+j],sum=u+v;
            a[i+j]=sum>=P?sum-P:sum;
            a[i+k+j]=F(U(u>=v?u-v:u+P-v)*r[k+j]%P);
        }
    }
}
template<U P>
void inverse(std::vector<F>& a,const std::vector<F>& r){
    const S n=a.size();
    for(S k=1;k<n;k*=2) for(S i=0;i<n;i+=2*k){
        const F u0=a[i],v0=a[i+k];
        const F sum0=u0+v0;
        a[i]=sum0>=P?sum0-P:sum0;a[i+k]=u0>=v0?u0-v0:u0+P-v0;
        for(S j=1;j<k;++j){
            const F u=a[i+j],v=F(U(a[i+k+j])*(P-r[2*k-j])%P),sum=u+v;
            a[i+j]=sum>=P?sum-P:sum;
            a[i+k+j]=u>=v?u-v:u+P-v;
        }
    }
    const U inv=power<P>(n,P-2);
    for(auto& x:a)x=F(x*inv%P);
}
template<U P,U G,class Consume>
void diagonals(std::span<const U> a,std::span<const U> b,S n,S out,U mod,
               bool direct,int count,Consume consume){
    const auto r=roots<P,G>(n);
    std::array<std::vector<F>,4> data;
    const auto load=[&](std::span<const U> src,int lo,int hi){
        data[lo].resize(n);
        if(!direct)data[hi].resize(n);
        for(S i=0;i<src.size();++i){
            const U x=mod?src[i]%mod:src[i];
            data[lo][i]=F((direct?x:U(F(x)))%P);
            if(!direct)data[hi][i]=F((x>>32)%P);
        }
        forward<P>(data[lo],r);
        if(!direct)forward<P>(data[hi],r);
    };
    load(a,0,1);load(b,2,3);
    std::vector<F> w(n);
    for(int d=0;d<count;++d){
        if(d==0)for(S i=0;i<n;++i)w[i]=F(U(data[0][i])*data[2][i]%P);
        else if(d==1)for(S i=0;i<n;++i)
            w[i]=F((U(data[0][i])*data[3][i]+U(data[1][i])*data[2][i])%P);
        else for(S i=0;i<n;++i)w[i]=F(U(data[1][i])*data[3][i]%P);
        inverse<P>(w,r);
        for(S i=0;i<out;++i)consume(d,i,w[i]);
    }
}

inline std::vector<U> run(std::span<const U> a,std::span<const U> b,U mod,S budget){
    if(a.empty()||b.empty())return {};
    if(a.size()>max_length || b.size()>max_length-(a.size()-1))
        throw std::length_error("convolution64 transform length exceeded");
    const S out=a.size()+b.size()-1,small=std::min(a.size(),b.size());
    if(out>budget/sizeof(U))throw std::length_error("convolution64 memory budget exceeded");
    if(mod==1)return std::vector<U>(out);
    if(small<=16){
        std::vector<U> c(out);
        for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j){
            if(mod)c[i+j]=U((W(c[i+j])+W(a[i])*b[j]%mod)%mod);
            else c[i+j]+=a[i]*b[j];
        }
        return c;
    }

    U ma=0,mb=0;
    for(U x:a)ma=std::max(ma,mod?x%mod:x);
    for(U x:b)mb=std::max(mb,mod?x%mod:x);
    if(!ma||!mb)return std::vector<U>(out);
    const bool direct=W(ma)*mb<=(product-1)/small;
    const int count=direct?1:mod?3:2;
    const S n=std::bit_ceil(out);
    const W memory=W(out)*(count+1)*sizeof(U)+W(n)*(direct?4:6)*sizeof(F);
    if(memory>budget)throw std::length_error("convolution64 memory budget exceeded");
    std::vector<U> c(out),acc(S(count)*out);
    diagonals<p0,3>(a,b,n,out,mod,direct,count,[&](int d,S i,F r){acc[S(d)*out+i]=r;});
    constexpr U inv0=power<p1>(p0%p1,p1-2),inv01=power<p2>(p01%p2,p2-2);
    diagonals<p1,11>(a,b,n,out,mod,direct,count,[&](int d,S i,F r){
        U& x=acc[S(d)*out+i];
        x+=p0*((r+p1-x%p1)*inv0%p1);
    });
    const U weights[]={1,mod?U((W(1)<<32)%mod):0,mod?U((W(1)<<64)%mod):0};
    diagonals<p2,3>(a,b,n,out,mod,direct,count,[&](int d,S i,F r){
        const U x=acc[S(d)*out+i];
        const W exact=x+W(p01)*((r+p2-x%p2)*inv01%p2);
        if(mod)c[i]=U((W(c[i])+(exact%mod)*weights[d]%mod)%mod);
        else c[i]+=U(exact)<<(32*d);
    });
    return c;
}
} // namespace convolution64_detail

inline std::vector<std::uint64_t> convolution_mod_u64(
        std::span<const std::uint64_t> a,std::span<const std::uint64_t> b,std::uint64_t modulus,
        std::size_t memory_budget=std::size_t(512)<<20){
    if(!modulus)throw std::invalid_argument("zero convolution64 modulus");
    return convolution64_detail::run(a,b,modulus,memory_budget);
}
inline std::vector<std::uint64_t> convolution_wrap_u64(
        std::span<const std::uint64_t> a,std::span<const std::uint64_t> b,
        std::size_t memory_budget=std::size_t(512)<<20){
    return convolution64_detail::run(a,b,0,memory_budget);
}
} // namespace eez::fast
