#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneParity.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneParity.hpp.html

#include "BoundedMonotoneWork.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <utility>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::parity_band {
using I=__int128_t;
using U=std::uint64_t;
using Span=std::span<const std::int64_t>;
struct Shape { U lower_high=std::numeric_limits<U>::max(),upper_low=0; };
inline Shape phase(Span x) {
    Shape out;
    for(std::size_t i=1;i<x.size();++i){
        const U delta=U(x[i])-U(x[i-1]);
        if(i&1)out.lower_high=std::min(out.lower_high,delta);
        else out.upper_low=std::max(out.upper_low,delta);
    }
    return out;
}

inline Shape phase_sample(Span a){
    const int hi=int(a.size()/2),lo=int((a.size()-1)/2);
    Shape w;
    constexpr int probes=12;
    for(int i=0;i<probes;++i){
        const int x=2*int(std::int64_t(i)*(hi-1)/(probes-1))+1;
        w.lower_high=std::min(w.lower_high,U(a[x])-U(a[x-1]));
        if(lo){
            const int y=2*int(std::int64_t(i)*(lo-1)/(probes-1))+2;
            w.upper_low=std::max(w.upper_low,U(a[y])-U(a[y-1]));
        }
    }
    return w;
}

inline std::vector<I> product(Span a,Span b,int floor=8192,TreeBudget* budget=nullptr){
    if(std::min(a.size(),b.size())<std::size_t(std::max(floor,2)))return {};
    const auto ap=phase_sample(a),bp=phase_sample(b);
    if(ap.lower_high<bp.upper_low || bp.lower_high<ap.upper_low)return {};
    // An odd/odd pair can move the coordinate with a successor
    // forward to its next even index and the other one backward.
    // Only the double odd terminal pair has neither move available.
    const auto sa=phase(a),sb=phase(b);
    if(sa.lower_high<sb.upper_low || sb.lower_high<sa.upper_low)return {};
    const int n=int((a.size()+1)/2),m=int((b.size()+1)/2);
    if(std::min(n,m)<16)return {};
    const int original=int(a.size()+b.size()-1),odd_n=original/2;
    const I den=n+(m-2);
    const I p=(I(a[2*(n-1)])-a[0]+I(b[2*(m-1)])-b[0]+den/2)/den;
    const auto bounds=[&](Span x,int len){
        I lo=x[0],hi=lo;
        for(int i=1;i<len;++i) {
            const I value=I(x[2*i])-p*i;
            lo=std::min(lo,value);hi=std::max(hi,value);
        }
        return std::pair{lo,hi};
    };
    const auto [alo,ahi]=bounds(a,n);
    const auto [blo,bhi]=bounds(b,m);
    const U low=std::min(sa.lower_high,sb.lower_high);
    U high=low;
    for(std::size_t i=1;i<a.size();i+=2)high=std::max(high,U(a[i])-U(a[i-1]));
    for(std::size_t j=1;j<b.size();j+=2)high=std::max(high,U(b[j])-U(b[j-1]));
    using T=std::uint32_t;
    constexpr T missing=std::numeric_limits<T>::max();
    if(ahi-alo+bhi-blo+I(high-low)>=missing)return {};
    std::vector<T> a0(n),b0(m),ea(n,missing),eb(m,missing);
    for(int i=0;i<n;++i){
        a0[i]=T(I(a[2*i])-p*i-alo);
        if(2*std::size_t(i)+1<a.size())ea[i]=T(U(a[2*i+1])-U(a[2*i])-low);
    }
    for(int j=0;j<m;++j){
        b0[m-1-j]=T(I(b[2*j])-p*j-blo);
        if(2*std::size_t(j)+1<b.size())eb[m-1-j]=T(U(b[2*j+1])-U(b[2*j])-low);
    }
    constexpr int lg=4,W=1<<lg;
    const int levels=int(std::bit_width(unsigned(std::min(n,m))))-lg;
    std::vector<std::vector<T>> am(levels),bm(levels);
    am[0].resize(n/W);bm[0].resize(m-W+1);
    for(int i=0;i<n/W;++i)am[0][i]=*std::min_element(a0.begin()+i*W,a0.begin()+(i+1)*W);
    std::vector<T> tmp(m);
    T v=missing;
    for(int j=0;j<m;++j){
        if(j%W==0)v=missing;
        tmp[j]=v=std::min(v,b0[j]);
    }
    for(int j=m-1;j>=0;--j){
        if(j==m-1 || j%W==W-1)v=missing;
        v=std::min(v,b0[j]);
        if(j<=m-W)bm[0][j]=std::min(v,tmp[j+W-1]);
    }
    for(int t=1;t<levels;++t){
        const int width=W<<t,half=width/2;
        am[t].resize(n/width);bm[t].resize(m-width+1);
        for(int i=0;i<n/width;++i)am[t][i]=std::min(am[t-1][2*i],am[t-1][2*i+1]);
        for(int j=0;j<=m-width;++j)bm[t][j]=std::min(bm[t-1][j],bm[t-1][j+half]);
    }
    std::vector<I> out(original);
    if(a.size()%2==0 && b.size()%2==0)out.back()=I(a.back())+b.back();
    int prev_even=0,prev_odd=0;
    for(int k=0;k<n+(m-1);++k){
        const int offset=m-1-k,l=std::max(0,-offset),r=std::min(n,k+1);
        const bool odd=k<odd_n;
        const I base=alo+blo+p*k;
        T ev=missing,od=missing;
        int ei=std::clamp(prev_even,l,r-1),oi=std::clamp(prev_odd,l,r-1);
        const auto even_term=[&](int i){return T(a0[i]+b0[i+offset]);};
        // On any real odd diagonal, at least one odd variant exists
        // for every pair; the only double-missing pair is the final
        // even diagonal in the both-odd case, which is not visited here.
        const auto odd_term=[&](int i){return T(even_term(i)+std::min(ea[i],eb[i+offset]));};
        const auto visit=[&](int i) {
            const T x=even_term(i);
            if(x<ev){ev=x;ei=i;}
            if(odd){
                const T y=T(x+std::min(ea[i],eb[i+offset]));
                if(y<od){od=y;oi=i;}
            }
        };
        visit(ei);visit(oi);visit(l);visit(r-1);
        if(ei+1<r)visit(ei+1);
        unsigned expanded=0;
        const auto lower=[&](int t,int i){return T(am[t][i>>(lg+t)]+bm[t][i+offset]);};
        const auto search=[&](auto&& self,int t,int i,T bound)->void {
            if(bound>=ev && (!odd || bound>=od))return;
            ++expanded;
            if(t==0) {
                T ne=ev,no=od;
                if(!odd || bound>=od) {
                    for(int x=i;x<i+W;++x)ne=std::min(ne,even_term(x));
                }else if(bound>=ev){
                    for(int x=i;x<i+W;++x)no=std::min(no,odd_term(x));
                }else{
                    for(int x=i;x<i+W;++x){
                        const T v=even_term(x);
                        ne=std::min(ne,v);
                        no=std::min(no,T(v+std::min(ea[x],eb[x+offset])));
                    }
                }
                if(ne<ev){
                    ev=ne;int j=i;while(even_term(j)!=ne)++j;ei=j;
                }
                if(no<od){
                    od=no;int j=i;while(odd_term(j)!=no)++j;oi=j;
                }
                return;
            }
            const int j=i+(W<<(t-1));
            const T a_bound=lower(t-1,i),b_bound=lower(t-1,j);
            if(a_bound<=b_bound){self(self,t-1,i,a_bound);self(self,t-1,j,b_bound);}
            else{self(self,t-1,j,b_bound);self(self,t-1,i,a_bound);}
        };
        int i=l;
        for(;i<r && i%W!=0;++i)visit(i);
        while(r-i>=W){
            const int lg_width=int(std::bit_width(unsigned(r-i)))-1;
            const int align=i?int(std::countr_zero(unsigned(i))):lg_width;
            const int t=std::min(align,lg_width)-lg;
            search(search,t,i,lower(t,i));
            i+=W<<t;
        }
        for(;i<r;++i)visit(i);
        prev_even=ei;prev_odd=oi;
        if(budget)budget->charge(expanded);
        out[2*k]=base+ev;
        if(odd)out[2*k+1]=base+I(low)+od;
    }
    return out;
}
} // namespace eez::fast::bounded_monotone_min_plus_detail::parity_band
