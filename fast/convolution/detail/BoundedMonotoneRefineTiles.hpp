#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp.html
#include <algorithm>
#include <array>
#include <utility>
#include <bit>
#include <cstdint>
#include <limits>
#include <vector>
#if !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD) && (defined(__x86_64__) || defined(__i386__)) && (defined(__GNUC__) || defined(__clang__))
# include <immintrin.h>
# define EEZ_MONOTONE_TILE_AVX2
#endif
namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail {
using U=std::uint64_t; using V=std::vector<U>; using I=__int128_t;
constexpr int B=32, W=16;
using Kernel=void(*)(const int*,const int*,int*,int,int,int);
inline void portable(const int* a,const int* b,int* best,int k,int lo,int hi) {
    for(int i=lo;i<hi;++i) {
        const int x=a[i];const int* row=b+(k-i);
        for(int t=0;t<B;++t) best[t]=std::min(best[t],x+row[t]);
    }
}
#ifdef EEZ_MONOTONE_TILE_AVX2
__attribute__((target("avx2"))) inline void avx2(const int* a,const int* b,int* best,
                                                int k,int lo,int hi) {
    __m256i c[4];
    for(int j=0;j<4;++j)c[j]=_mm256_loadu_si256(reinterpret_cast<const __m256i*>(best+8*j));
    for(int i=lo;i<hi;++i) {
        const __m256i x=_mm256_set1_epi32(a[i]); const int* row=b+(k-i);
        for(int j=0;j<4;++j) c[j]=_mm256_min_epi32(c[j],_mm256_add_epi32(x,
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(row+8*j))));
    }
    for(int j=0;j<4;++j)_mm256_storeu_si256(reinterpret_cast<__m256i*>(best+8*j),c[j]);
}
#endif
inline Kernel kernel() {
#ifdef EEZ_MONOTONE_TILE_AVX2
    return __builtin_cpu_supports("avx2")?avx2:portable;
#else
    return portable;
#endif
}
// Pair i+j=k. Apply the same rational affine slope to both operands so all
// comparisons reduce to exact int32 min/add operations. Refuse wide instances
// rather than narrowing them. The sentinel plus any stored residual fits int.
inline V run(const V& a,const V& b,const V& prev,U work,Kernel update=kernel(),U step=2) {
    constexpr int sentinel=(1<<30)-1; // larger than every feasible residual sum
    if(std::min(a.size(),b.size())<W||step<2||step>1024)return {};
    const int n=int(a.size()),m=int(b.size()),L=int(prev.size());
    // Leave room for padded leaf addresses and block arithmetic.
    if(n>(1<<30)||std::max({n,m,L})>std::numeric_limits<int>::max()-4*B)return {};
    const auto slope=[&](U scale) {
        // Median of interior secants ignores isolated jumps at the end(s).
        std::array<I,32> slopes{};int at=0;
        for(const V* v:{&a,&b})for(int t=0;t<16;++t) {
            const std::size_t i=std::size_t(t)*(v->size()-1)/16;
            const std::size_t j=std::size_t(t+1)*(v->size()-1)/16;
            const auto width=j-i;
            if(width)slopes[at++]=(I((*v)[j]-(*v)[i])*scale+width/2)/width;
        }
        std::sort(slopes.begin(),slopes.begin()+at);
        return (slopes[(at-1)/2]+slopes[at/2])/2;
    };
    std::vector<int> x(n),pad(std::size_t(m)+2*B,sentinel); int* y=pad.data()+B;
    U Q=128; I p=0,offset=0;
    for(;;Q/=8) {
        if(!Q)return {};
        p=slope(Q);
        const auto transform=[&](const V& v,int* output,I& translate)->I {
            I mn=0,mx=0;
            for(std::size_t i=0;i<v.size();++i) {const I z=I(Q)*v[i]-p*i;
                mn=std::min(mn,z);mx=std::max(mx,z);}
            translate=mn;
            if(mx-mn<=sentinel-1024)for(std::size_t i=0;i<v.size();++i)
                output[i]=int(I(Q)*v[i]-p*i-mn);
            return mx-mn;
        };
        I ax,by;const I wx=transform(a,x.data(),ax),wy=transform(b,y,by);
        if(wx+wy<=sentinel-1024){offset=ax+by;break;}
    }
    const int na=(n+W-1)/W,nb=(m+W-1)/W,sz=int(std::bit_ceil(unsigned(na)));
    std::vector<int> tree(2*sz,sentinel);
    for(int i=0;i<n;++i)tree[sz+i/W]=std::min(tree[sz+i/W],x[i]);
    for(int i=sz;i-->1;) tree[i]=std::min(tree[2*i],tree[2*i+1]);
    std::vector<std::vector<int>> tab(1,std::vector<int>(nb,sentinel));
    for(int i=0;i<m;++i)tab[0][i/W]=std::min(tab[0][i/W],y[i]);
    for(int h=1;h<=nb/2;h*=2) {
        const auto& last=tab.back();auto next=std::vector<int>(nb-2*h+1);
        for(int i=0;i<int(next.size());++i)next[i]=std::min(last[i],last[i+h]);
        tab.push_back(std::move(next));
    }
    const auto lower_b=[&](int l,int r) {
        // Expanding to covering W-aligned cells only weakens the bound.
        l=std::max(0,l)/W;r=std::min(m-1,r)/W;
        int s=std::bit_width(unsigned(r-l+1))-1;
        return std::min(tab[s][l],tab[s][r-(1<<s)+1]);
    };
    const int xa=int(std::min_element(x.begin(),x.end())-x.begin());
    const int ya=int(std::min_element(y,y+m)-y);
    V out(L);
    for(int k=0;k<L;k+=B) {
        const int count=std::min(B,L-k);
        int best[B],floor[B];
        for(int t=0;t<count;++t) {
            // Each operand's discarded part lies in [0,step-1].
            // Thus step*prev .. step*prev+2*(step-1) brackets the true
            // optimum, even when neither endpoint is attained.
            const int kt=k+t;
            floor[t]=int(I(step*Q)*prev[kt]-p*kt-offset);
            best[t]=floor[t]+int(2*(step-1)*Q);
            const int l=std::max(0,kt-m+1),r=std::min(kt,n-1);
            const auto try_i=[&](int i){best[t]=std::min(best[t],x[i]+y[kt-i]);};
            try_i(l);try_i(r);try_i(std::clamp(xa,l,r));try_i(std::clamp(kt-ya,l,r));
            if(step>2)for(int h=1;h<8;++h)try_i(l+int((std::int64_t(r-l)*h)/8));
        }
        for(int t=count;t<B;++t)floor[t]=best[t]=-(1<<29);
        const auto threshold=[&]() {
            int z=-(1<<29);
            for(int t=0;t<B;++t)if(best[t]>floor[t])z=std::max(z,best[t]);
            return z;
        };
        int lim=threshold();
        const int il=std::max(0,k-m+1),ir=std::min(n,k+count);
        const auto visit=[&](auto&& self,int node,int l,int r)->bool {
            if(!work)return false;
            --work;
            if(lim==-(1<<29)||l>=ir||r<=il)return true;
            const int l0=std::max(l,il),r0=std::min(r,ir);
            if(tree[node]+lower_b(k-(r0-1),k+count-1-l0)>=lim)return true;
            if(r-l==W) {
                const U rows=U(r0-l0);if(rows>work)return false;
                work-=rows;update(x.data(),y,best,k,l0,r0);lim=threshold();return true;
            }
            const int mid=l+(r-l)/2;
            // Smaller first (an inexpensive witness search, never a prune).
            if(tree[2*node]<=tree[2*node+1])
                return self(self,2*node,l,mid)&&self(self,2*node+1,mid,r);
            return self(self,2*node+1,mid,r)&&self(self,2*node,l,mid);
        };
        if(!visit(visit,1,0,sz*W))return {};
        for(int t=0;t<count;++t)out[k+t]=step*prev[k+t]+U(best[t]-floor[t])/Q;
    }
    return out;
}
} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail
#ifdef EEZ_MONOTONE_TILE_AVX2
# undef EEZ_MONOTONE_TILE_AVX2
#endif
