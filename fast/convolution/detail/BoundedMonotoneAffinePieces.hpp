#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp.html

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace eez::fast::bounded_monotone_min_plus_detail::affine_pieces {
using I=__int128_t;
using Span=std::span<const std::int64_t>;
inline constexpr I inf=I(1)<<115;
struct Piece {int l,r; I slope;};
struct Line {I slope,intercept;};

inline std::vector<Piece> pieces(Span a,int cap){
    const int n=int(a.size());
    std::vector<Piece> out;
    for(int at=0;at<n;){
        const int l=at;
        if(at+1==n){
            out.push_back({at,at,0});
            break;
        }
        const I d=I(a[at+1])-a[at];
        at+=2;
        while(at<n && I(a[at])-a[at-1]==d)++at;
        out.push_back({l,at-1,d});
        if(int(out.size())>cap)return {};
    }
    if(int(out.size())>cap)return {};
    return out;
}

inline bool plausible(Span a){
    if(a.size()<3)return true;
    int ok=0;
    for(int t=1;t<=64;++t){
        const int i=1+int(std::int64_t(t)*(a.size()-3)/64);
        ok+=I(a[i])-a[i-1]==I(a[i+1])-a[i];
    }
    return ok>=48;
}

// Minimum affine segments on the implicit integer output coordinates.
struct Envelope {
    std::vector<int> slots;
    std::vector<Line> lines{{0,0}};
    explicit Envelope(int n):slots(4*std::size_t(n)){}
    I at(int id,int x)const{return lines[id].slope*x+lines[id].intercept;}
    void insert(int u,int l,int r,int id){
        if(!slots[u]){slots[u]=id;return;}
        const int m=l+(r-l)/2;
        if(at(id,m)<at(slots[u],m))std::swap(id,slots[u]);
        if(r-l<=1)return;
        if(at(id,l)<at(slots[u],l))insert(2*u,l,m,id);
        else if(at(id,r-1)<at(slots[u],r-1))insert(2*u+1,m,r,id);
    }
    void segment(int u,int l,int r,int ql,int qr,int id){
        if(ql<=l && r<=qr){insert(u,l,r,id);return;}
        const int m=l+(r-l)/2;
        if(ql<m)segment(2*u,l,m,ql,qr,id);
        if(m<qr)segment(2*u+1,m,r,ql,qr,id);
    }
    void add(int len,int l,int r,I slope,int anchor,I exact){
        if(l>=r)return;
        const int id=int(lines.size());
        lines.push_back({slope,exact-slope*anchor});
        segment(1,0,len,l,r,id);
    }
    void emit(int u,int l,int r,std::vector<I>& out)const{
        if(slots[u]){
            const I d=lines[slots[u]].slope;
            I v=at(slots[u],l);
            for(int i=l;i<r;++i,v+=d)out[i]=std::min(out[i],v);
        }
        if(r-l>1){
            const int m=l+(r-l)/2;
            emit(2*u,l,m,out);emit(2*u+1,m,r,out);
        }
    }
};

struct Statistics {int a=0,b=0,segments=0;};

inline std::vector<I> product(Span a,Span b,int cap=60000,int floor=1024,bool sample=true,Statistics* stat=nullptr){
    if(a.empty()||b.empty()||std::min(a.size(),b.size())<std::size_t(floor))return {};
    const int len=int(a.size()+b.size()-1);
    if(len>2'000'000 || (sample && (!plausible(a)||!plausible(b))))return {};
    const int budget=std::min(cap,std::max(64,len/3));
    auto p=pieces(a,budget);
    if(p.empty())return {};
    auto q=pieces(b,budget/int(p.size()));
    if(q.empty())return {};
    Envelope env(len);
    env.lines.reserve(1+2*p.size()*q.size());
    for(const auto& x:p)for(const auto& y:q){
        const int l=x.l+y.l,r=x.r+y.r+1;
        const I v=I(a[x.l])+b[y.l];
        const bool a_first=x.slope<=y.slope;
        const I lo=a_first?x.slope:y.slope,hi=a_first?y.slope:x.slope;
        // Allocate index increments to the cheaper slope first.
        const int t=l+(a_first?x.r-x.l:y.r-y.l);
        if(lo==hi)env.add(len,l,r,lo,l,v);
        else{
            env.add(len,l,t+1,lo,l,v);
            env.add(len,t+1,r,hi,t,v+lo*(t-l));
        }
    }
    std::vector<I> out(len,inf);
    env.emit(1,0,len,out);
    if(stat)*stat={int(p.size()),int(q.size()),int(env.lines.size())-1};
    return out;
}
} // namespace eez::fast::bounded_monotone_min_plus_detail::affine_pieces
