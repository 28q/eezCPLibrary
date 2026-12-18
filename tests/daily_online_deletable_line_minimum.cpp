#include "../daily/data-structure/OnlineDeletableLineMinimum.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <vector>

using D=eez::daily::OnlineDeletableLineMinimum;
using S=D::Int;
using U=std::uint64_t;
constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();
std::mt19937_64 rng(56710);
int pick(int n) { return static_cast<int>(rng()%n); }

// Independent signed-magnitude 128-bit evaluation in four 32-bit limbs.
// The implementation under test never evaluates an overflowing product.
struct Exact {
    bool negative=false;
    std::array<std::uint32_t,4> limbs{};
    static U mag(S x) { return x<0?U(-(x+1))+1:U(x); }
    static Exact from(S x) {
        auto m=mag(x);
        return {x<0,{std::uint32_t(m),std::uint32_t(m>>32),0,0}};
    }
    static Exact multiply(S a,S b) {
        auto x=from(a),y=from(b);
        Exact result;
        result.negative=(a<0)!=(b<0);
        for(int i=0;i<2;++i) {
            U carry=0;
            for(int j=0;j<2;++j) {
                const U v=U(x.limbs[i])*y.limbs[j]+result.limbs[i+j]+carry;
                result.limbs[i+j]=static_cast<std::uint32_t>(v);
                carry=v>>32;
            }
            result.limbs[i+2]=static_cast<std::uint32_t>(carry);
        }
        result.normalize();
        return result;
    }
    void normalize() {
        if(std::all_of(limbs.begin(),limbs.end(),[](auto x){return x==0;})) negative=false;
    }
    bool mag_less(const Exact& b) const {
        return std::lexicographical_compare(limbs.rbegin(),limbs.rend(),b.limbs.rbegin(),b.limbs.rend());
    }
    bool operator<(const Exact& b) const {
        if (negative!=b.negative) return negative;
        return negative?b.mag_less(*this):mag_less(b);
    }
    Exact plus(Exact b) const {
        Exact a=*this;
        if(a.negative==b.negative) {
            U carry=0;
            for(int i=0;i<4;++i) {
                const U v=U(a.limbs[i])+b.limbs[i]+carry;
                a.limbs[i]=static_cast<std::uint32_t>(v);
                carry=v>>32;
            }
        } else {
            if(a.mag_less(b)) std::swap(a,b);
            U borrow=0;
            for(int i=0;i<4;++i) {
                const U v=U(b.limbs[i])+borrow;
                const auto old=U(a.limbs[i]);
                a.limbs[i]=static_cast<std::uint32_t>(old-v);
                borrow=(old<v);
            }
        }
        a.normalize();
        return a;
    }
    std::optional<S> narrow() const {
        if(limbs[3] || limbs[2]) return std::nullopt;
        const auto v=(U(limbs[1])<<32)|limbs[0];
        constexpr U sign=U{1}<<63;
        if(negative && v==sign) return lo;
        if(v>=sign) return std::nullopt;
        return negative?-static_cast<S>(v):static_cast<S>(v);
    }
};
void check(const D& ds,const std::vector<std::optional<D::Line>>& a,std::size_t l,std::size_t r,S x) {
    std::optional<std::size_t> best;
    Exact val;
    for(auto i=l;i<r;++i) if(a[i]) {
        auto v=Exact::multiply(a[i]->slope,x).plus(Exact::from(a[i]->intercept));
        if(!best || v<val) { best=i; val=v; }
    }
    auto hit=ds.minimum(l,r,x);
    if(!best) { assert(!hit); return; }
    assert(hit && hit->id==*best && hit->line==*a[*best] && hit->value==val.narrow());
}
void exhaustive() {
    const std::array<S,9> wide{lo,lo+1,-2,-1,0,1,2,hi-1,hi};
    for(S a:wide) for(S b:wide) for(S c:wide) for(S d:wide) {
        std::vector<std::optional<D::Line>> lines{D::Line{a,b},D::Line{c,d}};
        for(int width:{1,2}) {
            D ds(2,width);
            ds.set(0,*lines[0]); ds.set(1,*lines[1]);
            for(S x:wide) check(ds,lines,0,2,x);
        }
    }
}
void randomized(){
    for(int t=0;t<360;++t) {
        int n=pick(160);
        const std::array<std::size_t,7> widths{0,1,2,8,45,500,std::numeric_limits<std::size_t>::max()};
        D ds(n,widths[t%widths.size()]);
        std::vector<std::optional<D::Line>> a(n);
        auto value=[&]() -> S {
            const int x=pick(19);
            if(x==0)return lo;
            if(x==1)return lo+1;
            if(x==2)return hi;
            if(x==3)return hi-1;
            if(x<=7)return static_cast<S>(rng());
            return x-13;
        };
        std::size_t live=0;
        for(int q=0;q<1100;++q) {
            if(n && q%3<2) {
                int i=pick(n);
                if(q%5==0) {
                    assert(ds.erase(i)==bool(a[i]));
                    live-=bool(a[i]);
                    a[i].reset();
                } else {
                    live+=!a[i];
                    a[i]=D::Line{value(),value()};
                    ds.set(i,*a[i]);
                }
                assert(ds.get(i)==a[i] && ds.size()==live);
            }
            int l=pick(n+1),r=pick(n+1);
            if(l>r)std::swap(l,r);
            check(ds,a,l,r,value());
        }
    }
}
void edges(){
    D ds(3,1);
    ds.set(0,{lo,lo});ds.set(1,{hi,hi});
    auto x=ds.minimum(1);
    assert(x && x->id==0 && !x->value);
    ds.erase(0);
    x=ds.minimum(-1);
    assert(x && x->id==1 && x->value==0);
    ds.set(2,{lo,lo});
    x=ds.minimum(-1);
    assert(x && x->id==1 && x->value==0); // tie; earlier id wins
    ds.erase(1);
    x=ds.minimum(0);
    assert(x && x->id==2 && x->value==lo);
    const std::vector<std::optional<D::Line>> initial{D::Line{7,9},std::nullopt,D::Line{0,-1},D::Line{0,-1}};
    D bulk(initial,2);
    assert(bulk.size()==3 && !bulk.get(1));
    for(S b=-20;b<=20;++b) check(bulk,initial,0,4,b);
    constexpr int n=60000;
    D many(n);
    for(int i=0;i<n;++i) many.set(i,{i,i%2});
    assert(many.minimum(-2)->id==n-1 && many.minimum(2)->id==0);
    for(int i=0;i<n;i+=2) assert(many.erase(i));
    assert(many.minimum(-2)->id==n-1 && many.minimum(2)->id==1);
    assert(many.minimum(2345,12345,-2)->id==12343);
}
int main(){ exhaustive(); randomized(); edges(); }
