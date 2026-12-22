#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp.html

#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::sparse_curvature {
using I=__int128_t;
using U64=std::uint64_t;
using Span=std::span<const std::int64_t>;

struct Work { U64 rows=0,cols=0,cells=0; bool capped=false; };

inline I second(Span a,int i){return I(a[i-1])+a[i+1]-2*I(a[i]);}

inline I sampled_upper(Span a){
    constexpr int samples=24;
    const int range=int(a.size())-2;
    constexpr I none=-(I(1)<<100);
    I high=none,next=none;
    for(int i=0;i<samples;++i){
        const I v=second(a,1+int(U64(2*i+1)*unsigned(range)/(2*samples)));
        if(v>=high){next=high;high=v;}
        else if(v>next)next=v;
    }
    return next;
}

template<class Out,class Data>
std::vector<Out> relax(std::span<const Data> a,std::span<const Data> b,
                       const std::vector<int>& rows,const std::vector<int>& cols){
    const int n=int(a.size()),m=int(b.size());
    std::vector<Out> z(n+(m-1));
    for(int j=0;j<m;++j)z[j]=Out(a[0])+Out(b[j]);
    for(int i=1;i<n;++i)z[m-1+i]=Out(a[i])+Out(b[m-1]);
    for(int i=0;i<n;++i)z[i]=std::min(z[i],Out(a[i])+Out(b[0]));
    for(int j=1;j<m;++j)z[n-1+j]=std::min(z[n-1+j],Out(a[n-1])+Out(b[j]));
    for(int i:rows){
        Out* const q=z.data()+i;
        const Out x=a[i];
        for(int j=0;j<m;++j)q[j]=std::min(q[j],Out(x+Out(b[j])));
    }
    for(int j:cols){
        Out* const q=z.data()+j;
        const Out y=b[j];
        for(int i=0;i<n;++i)q[i]=std::min(q[i],Out(Out(a[i])+y));
    }
    return z;
}

// An interior leftmost minimum on a diagonal has strictly positive
// second difference: its predecessor is larger, its successor no
// smaller. If both marked tests fail, the sum of second differences
// is nonpositive. Endpoints and all marked rows/columns therefore
// contain a true minimizer; the choice of tau cannot affect validity.
inline std::vector<I> with_threshold(Span a,Span b,I tau,U64 cap,Work* work=nullptr){
    if(a.empty()||b.empty())return {};
    const int n=int(a.size()),m=int(b.size());
    std::vector<int> rows,cols;
    U64 cells=0;
    const auto refuse=[&](){
        if(work)*work={rows.size(),cols.size(),cells,true};
        return std::vector<I>{};
    };
    for(int i=1;i+1<n;++i)if(second(a,i)>tau){
        if(U64(m)>cap-cells)return refuse();
        cells+=m;rows.push_back(i);
    }
    for(int j=1;j+1<m;++j)if(-second(b,j)<tau){
        if(U64(n)>cap-cells)return refuse();
        cells+=n;cols.push_back(j);
    }
    if(work)*work={rows.size(),cols.size(),cells,false};
    if(cells==0)return relax<I>(a,b,rows,cols);
    // The actual inputs are nondecreasing; a full-width score is
    // reduced to uint32 only after checking the combined value range.
    const I wa=I(a.back())-a[0],wb=I(b.back())-b[0],total=wa+wb;
    if(total>std::numeric_limits<std::uint32_t>::max())return relax<I>(a,b,rows,cols);
    using Z=std::uint32_t;
    std::vector<Z> x(n),y(m);
    for(int i=0;i<n;++i)x[i]=Z(I(a[i])-a[0]);
    for(int j=0;j<m;++j)y[j]=Z(I(b[j])-b[0]);
    const auto z=relax<Z,Z>(x,y,rows,cols);
    const I base=I(a[0])+b[0];
    std::vector<I> out(z.size());
    for(std::size_t k=0;k<z.size();++k)out[k]=base+z[k];
    return out;
}

inline std::vector<I> product(Span a,Span b,Work* work=nullptr,U64 max_work=24'000'000){
    if(work)*work={};
    if(a.size()<512||b.size()<512)return {};
    const I x=sampled_upper(a),y=sampled_upper(b);
    if(x+y>0)return {};
    const I tau=x+(-y-x)/2;
    return with_threshold(a,b,tau,std::min(max_work,32*U64(a.size()+b.size())),work);
}
} // namespace eez::fast::bounded_monotone_min_plus_detail::sparse_curvature
