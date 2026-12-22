#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneMarginal.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneMarginal.hpp.html

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::marginal_band {

using I=__int128_t;
using U=std::uint64_t;
using Span=std::span<const std::int64_t>;

struct Work {
    U rows=0,columns=0,cells=0;
    bool reversed=false;
    int stride=1;
};

// Input is a nondecreasing signed sequence. The true difference is in
// [0,2^64-1], including the pair {INT64_MIN,INT64_MAX}.
inline U delta(Span a,int i,int stride){
    return U(a[i+stride])-U(a[i]);
}

struct Extremes { U low,high; };
inline Extremes sampled(Span a,int stride){
    constexpr int size=24;
    const int d=int(a.size())-stride, count=std::min(d,size);
    std::array<U,size> values{};
    for(int k=0;k<count;++k){
        const U center=U(2*k+1)*unsigned(d)/unsigned(2*count);
        // A small stagger prevents short alternating phases from always
        // projecting to the same sampled residue. Dispatch hint only.
        const int i=int(std::min(U(d-1),center+unsigned(stride==1?0:k%5)));
        values[k]=delta(a,i,stride);
    }
    std::sort(values.begin(),values.begin()+count);
    const int inset=count>=12?1:0;
    return {values[inset],values[count-1-inset]};
}

// Given a candidate threshold, all possible decreases when i increases
// on a diagonal must land on a marked row or column. Sampled thresholds
// have no role in this certificate; every step is verified here.
inline std::vector<I> oriented_hop(Span a,Span b,U split,int stride,U cap,Work* work=nullptr){
    if(stride<1||a.size()<unsigned(stride)||b.size()<unsigned(stride))return {};
    const int n=int(a.size()),m=int(b.size()),length=n+(m-1);
    std::vector<int> rows,columns;
    U visited=U(stride-1)*(U(n)+m);
    if(visited>cap)return {};
    // The first admissible point of each stride residue is in the first
    // stride rows or last stride columns. The endpoint loop supplies row
    // zero and the last column; ordinary relaxations supply the rest.
    for(int i=1;i<stride;++i)rows.push_back(i);
    for(int j=m-stride;j<m-1;++j)columns.push_back(j);
    for(int i=0;i<n-stride;++i)if(delta(a,i,stride)<split){
        if(U(m)>cap-visited)return {};
        visited+=m;rows.push_back(i+stride);
    }
    for(int j=0;j<m-stride;++j)if(delta(b,j,stride)>split){
        if(U(n)>cap-visited)return {};
        visited+=n;columns.push_back(j);
    }
    if(work){
        work->rows=rows.size()-unsigned(stride-1);
        work->columns=columns.size()-unsigned(stride-1);
        work->cells=visited;work->stride=stride;
    }
    std::vector<I> result(length);
    if(rows.empty()&&columns.empty()){
        std::transform(b.begin(),b.end(),result.begin(),[&](auto y){return I(a.front())+y;});
        std::transform(a.begin()+1,a.end(),result.begin()+m,[&](auto x){return I(x)+b.back();});
        return result;
    }
    const I wa=I(a.back())-a.front(),wb=I(b.back())-b.front();
    if(wa+wb<=std::numeric_limits<std::uint32_t>::max()){
        using Z=std::uint32_t;
        std::vector<Z> x(n),y(m),z(length);
        for(int i=0;i<n;++i)x[i]=Z(I(a[i])-a.front());
        for(int j=0;j<m;++j)y[j]=Z(I(b[j])-b.front());
        std::copy(y.begin(),y.end(),z.begin());
        for(int i=1;i<n;++i)z[(m-1)+i]=x[i]+y.back();
        for(int i:rows){
            Z* const dst=z.data()+i;
            const Z v=x[i];
            for(int j=0;j<m;++j)dst[j]=std::min(dst[j],Z(v+y[j]));
        }
        for(int j:columns){
            Z* const dst=z.data()+j;
            const Z v=y[j];
            for(int i=0;i<n;++i)dst[i]=std::min(dst[i],Z(x[i]+v));
        }
        const I base=I(a.front())+b.front();
        for(int k=0;k<length;++k)result[k]=base+z[k];
    } else {
        std::transform(b.begin(),b.end(),result.begin(),[&](auto y){return I(a.front())+y;});
        std::transform(a.begin()+1,a.end(),result.begin()+m,[&](auto x){return I(x)+b.back();});
        for(int i:rows){
            I* const dst=result.data()+i;
            const I v=a[i];
            for(int j=0;j<m;++j)dst[j]=std::min(dst[j],v+b[j]);
        }
        for(int j:columns){
            I* const dst=result.data()+j;
            const I v=b[j];
            for(int i=0;i<n;++i)dst[i]=std::min(dst[i],I(a[i])+v);
        }
    }
    return result;
}

inline std::vector<I> oriented(Span a,Span b,U split,U cap,Work* work=nullptr){
    return oriented_hop(a,b,split,1,cap,work);
}

inline std::vector<I> product(Span a,Span b,Work* work=nullptr,U max_work=24'000'000,int max_stride=4){
    if(a.size()<512||b.size()<512)return {};
    // Skip the sampler on nearly equal mean slopes. This is only a
    // dispatch hint; oriented_hop still checks every marginal it uses.
    const I pa=(I(a.back())-a.front())*I(b.size()-1);
    const I pb=(I(b.back())-b.front())*I(a.size()-1);
    const I gap=pa>=pb?pa-pb:pb-pa;
    if(64*gap<std::max(pa,pb))return {};
    if(work)*work={};
    const U cap=std::min(max_work,32*U(a.size()+b.size()));
    for(int stride:{1,2,4}){
        if(stride>max_stride)break;
        const auto x=sampled(a,stride),y=sampled(b,stride);
        if(x.low>=y.high){
            const U t=y.high+(x.low-y.high)/2;
            if(auto ans=oriented_hop(a,b,t,stride,cap,work);!ans.empty())return ans;
        }
        if(y.low>=x.high){
            const U t=x.high+(y.low-x.high)/2;
            if(auto ans=oriented_hop(b,a,t,stride,cap,work);!ans.empty()){
                if(work)work->reversed=true;
                return ans;
            }
        }
    }
    return {};
}

} // namespace eez::fast::bounded_monotone_min_plus_detail::marginal_band
