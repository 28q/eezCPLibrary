#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePackedSearch.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePackedSearch.hpp.html
#include "BoundedMonotoneWork.hpp"
#if defined(__SSE2__)
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstddef>
#include <immintrin.h>
#include <limits>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::packed_search {

using Z = std::uint16_t;
inline constexpr Z inf = std::numeric_limits<std::int16_t>::max();

#if defined(__AVX512BW__)
inline constexpr int lane_count=32;
using Vec=__m512i;
using Mask=__mmask32;
inline Vec fill(Z x){return _mm512_set1_epi16(short(x));}
inline Vec load(const Z* x){return _mm512_loadu_si512(x);}
inline void store(Z* x,Vec v){_mm512_storeu_si512(x,v);}
inline Vec add(Vec x,Vec y){return _mm512_add_epi16(x,y);}
inline Vec minimum(Vec x,Vec y){return _mm512_min_epi16(x,y);}
inline Mask less(Vec x,Vec y){return _mm512_cmplt_epi16_mask(x,y);}
inline bool any(Mask c){return c!=0;}
inline Mask allowed(Vec x){return _mm512_cmpneq_epi16_mask(x,fill(0));}
inline Mask both(Mask x,Mask y){return x&y;}
inline Vec blend(Vec x,Vec y,Mask m){return _mm512_mask_blend_epi16(m,x,y);}
inline Z mid(Vec x){return Z(_mm_cvtsi128_si32(_mm512_extracti32x4_epi32(x,2)));}
#elif defined(__AVX2__)
inline constexpr int lane_count=16;
using Vec=__m256i;
inline Vec fill(Z x) {return _mm256_set1_epi16(short(x));}
inline Vec load(const Z* x){return _mm256_loadu_si256(reinterpret_cast<const Vec*>(x));}
inline void store(Z* x,Vec v){_mm256_storeu_si256(reinterpret_cast<Vec*>(x),v);}
inline Vec add(Vec x,Vec y){return _mm256_add_epi16(x,y);}
inline Vec minimum(Vec x,Vec y){return _mm256_min_epi16(x,y);}
inline Vec less(Vec x, Vec y) {
    return _mm256_cmpgt_epi16(y,x);
}
inline bool any(Vec c){return _mm256_movemask_epi8(c)!=0;}
inline Vec allowed(Vec x){return x;}
inline Vec both(Vec x,Vec y){return _mm256_and_si256(x,y);}
inline Vec blend(Vec x, Vec y, Vec mask){return _mm256_blendv_epi8(x,y,mask);}
inline Z mid(Vec x){return Z(_mm256_extract_epi16(x,7));}
#elif defined(__SSE2__)
inline constexpr int lane_count=8;
using Vec=__m128i;
inline Vec fill(Z x){return _mm_set1_epi16(short(x));}
inline Vec load(const Z* x){return _mm_loadu_si128(reinterpret_cast<const Vec*>(x));}
inline void store(Z* x,Vec v){_mm_storeu_si128(reinterpret_cast<Vec*>(x),v);}
inline Vec add(Vec x,Vec y){return _mm_add_epi16(x,y);}
inline Vec less(Vec x,Vec y){
    return _mm_cmpgt_epi16(y,x);
}
inline bool any(Vec c){return _mm_movemask_epi8(c)!=0;}
inline Vec allowed(Vec x){return x;}
inline Vec both(Vec x,Vec y){return _mm_and_si128(x,y);}
inline Vec blend(Vec x,Vec y,Vec mask){return _mm_or_si128(_mm_and_si128(mask,y),_mm_andnot_si128(mask,x));}
inline Vec minimum(Vec x,Vec y){return _mm_min_epi16(x,y);}
inline Z mid(Vec x){return Z(_mm_cvtsi128_si32(_mm_srli_si128(x,4)));}
#endif

// The input scores are residuals (already nonnegative), and b is reversed.
// init(k) returns {certified, feasible upper score}; an unknown upper bound
// may be UINT32_MAX. A hint within a preceding winner's block need not win.
// It only chooses a real pair to test; all pruning depends on exact bounds.
template<class Init>
std::vector<std::uint32_t> product(const std::vector<std::uint32_t>& a,
                                   const std::vector<std::uint32_t>& rb, Init init,
                                   std::size_t minimum_side=8192, TreeBudget* budget=nullptr) {
    const auto shorter=std::min(a.size(),rb.size()),longer=std::max(a.size(),rb.size());
    if(shorter<std::max<std::size_t>(16,minimum_side)||longer>1'000'000||longer>8*shorter)return {};
    constexpr int W=lane_count, B=16, base=4;
    const int n=int(a.size()),m=int(rb.size()),len=n+(m-1);
    const auto am=*std::max_element(a.begin(),a.end()),bm=*std::max_element(rb.begin(),rb.end());
    if(std::uint64_t(am)+bm>=inf) return {};
    // Keep the low-band shortcuts dominant when they already cover most
    // outputs; an inexact sampling estimate may only decline the fast path.
    int certified=0;
    for(int i=0;i<64;++i) certified+=init(int(std::int64_t(i)*(len-1)/63)).first;
    if(certified>=48) return {};
    const std::vector<Z> a0(a.begin(),a.end()), b0(rb.begin(),rb.end());
    const int lv=int(std::bit_width(unsigned(std::min(n,m))))-base;
    std::vector<std::vector<Z>> amin(lv),bmin(lv);
    amin[0].resize(n/B); bmin[0].resize(m-B+1);
    std::vector<Z> prefix(m);
    for(int i=0;i<n/B;++i)amin[0][i]=*std::min_element(a0.begin()+i*B,a0.begin()+(i+1)*B);
    Z u=inf;
    for(int j=0;j<m;++j) {
        if(j%B==0)u=inf;
        prefix[j]=u=std::min(u,b0[j]);
    }
    for(int j=m-1;j>=0;--j) {
        if(j==m-1||(j+1)%B==0)u=inf;
        u=std::min(u,b0[j]);
        if(j<=m-B)bmin[0][j]=std::min(u,prefix[j+B-1]);
    }
    for(int d=1;d<lv;++d) {
        const int h=B<<(d-1),D=2*h;
        amin[d].resize(n/D);bmin[d].resize(m-D+1);
        for(int i=0;i<n/D;++i)amin[d][i]=std::min(amin[d-1][i*2],amin[d-1][i*2+1]);
        for(int j=0;j<=m-D;++j)bmin[d][j]=std::min(bmin[d-1][j],bmin[d-1][j+h]);
    }

    std::vector<std::uint32_t> out(len);
    std::array<Z,W> best{},where{},need{};
    for(int k=0;k<len;k+=W){
        const int K=std::min(W,len-k);
        // Lane q is output k+K-1-q. Thus b0[rr+i+q] is contiguous by lane.
        const int rr=m-K-k;
        const int L=std::max(0,-rr),R=std::min(n,k+1);
        int unresolved=0;
        for(int q=0;q<K;++q){
            const auto [known,upper]=init(k+K-1-q);
            need[q]=known?Z(0):std::numeric_limits<Z>::max();
            best[q]=Z(std::min(upper,std::uint32_t(inf)));
            if(known) continue;
            ++unresolved;
            const int d=rr+q,l=std::max(0,-d),r=std::min(n,m-d);
            const auto direct=[&](int i){
                const Z v=Z(a0[i]+b0[d+i]);
                if(v<best[q]){best[q]=v;where[q]=Z(i/B);}
            };
            const int hint=std::clamp(int(where[q])*B+B/2,l,r-1);
            direct(hint);direct(std::min(r-1,hint+W));direct(l);direct(r-1);
            // Only these O(W) pairs lie outside the common feasible interval.
            for(int i=l;i<std::min(L,r);++i)direct(i);
            for(int i=std::max(R,L);i<r;++i)direct(i);
            if(K!=W)
                for(int i=std::max(L,l);i<std::min(R,r);++i)direct(i);
        }
        if(K==W && unresolved && L<R){
            unsigned expanded=0;
            Vec vv=load(best.data()),pp=load(where.data());
            const auto live=allowed(load(need.data()));
            const auto lower=[&](int d,int i){
                return add(fill(amin[d][i>>(base+d)]),load(bmin[d].data()+(rr+i)));
            };
            const auto search=[&](auto&& self,int d,int i,Vec lb)->void{
                if(!any(both(less(lb,vv),live)))return;
                ++expanded;
                if(!d){
                    Vec now=vv;
                    for(int j=i;j<i+B;++j)
                        now=minimum(now,add(fill(a0[j]),load(b0.data()+(rr+j))));
                    pp=blend(pp,fill(Z(i/B)),less(now,vv));
                    vv=now;
                }else{
                    const int h=i+(B<<(d-1));
                    const Vec x=lower(d-1,i),y=lower(d-1,h);
                    if(mid(x)<=mid(y)){self(self,d-1,i,x);self(self,d-1,h,y);}
                    else {self(self,d-1,h,y);self(self,d-1,i,x);}
                }
            };
            const auto thin=[&](int i){
                const auto t=add(fill(a0[i]),load(b0.data()+(rr+i)));
                const auto c=less(t,vv);
                vv=blend(vv,t,c);pp=blend(pp,fill(Z(i/B)),c);
            };
            int i=L;
            for(;i<R&&(i%B);++i)thin(i);
            while(R-i>=B){
                const int lg=int(std::bit_width(unsigned(R-i)))-1;
                const int align=i?int(std::countr_zero(unsigned(i))):lg;
                const int d=std::min(align,lg)-base;
                search(search,d,i,lower(d,i));
                i+=B<<d;
            }
            for(;i<R;++i)thin(i);
            store(best.data(),vv);store(where.data(),pp);
            if(budget)budget->charge(expanded);
        }
        for(int q=0;q<K;++q)out[k+K-1-q]=best[q];
    }
    return out;
}

} // namespace eez::fast::bounded_monotone_min_plus_detail::packed_search
#endif // defined(__SSE2__)
