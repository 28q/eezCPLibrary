#include "../daily/data-structure/SeparableRectangleSum.hpp"

#include <cassert>
#include <climits>
#include <random>

using C=long long;
using T=long long;
using Box=eez::daily::HalfOpenRectangle<C>;
using Update=eez::daily::WeightedRectangle<C,T>;
using eez::daily::separable_rectangle_sum;

struct Key { int x; friend bool operator<(Key a,Key b) {return a.x<b.x;} };
int main() {
    {
        const std::vector<eez::daily::WeightedRectangle<Key,T>> add{
            {{{-4},{0},{5},{8}},3}
        };
        const std::vector<eez::daily::HalfOpenRectangle<Key>> q{
            {{-1},{3},{4},{9}}, {{5},{0},{8},{8}}, {{0},{8},{5},{9}}
        };
        auto projection=[](Key x){return T(x.x);};
        auto ans=separable_rectangle_sum<Key,T>(add,q,projection,projection);
        assert((ans==std::vector<T>{75,0,0}));
    }
    std::mt19937 rng(319924);
    for(int t=0;t<1450;++t) {
        auto x_prefix=[&](C x){return t%2 ? x*x*3-x : x;};
        auto y_prefix=[&](C x){return t%3 ? x*x+4*x-7 : x;};
        auto box=[&] {
            C a=int(rng()%15)-7,b=int(rng()%15)-7,c=int(rng()%15)-7,d=int(rng()%15)-7;
            return Box{std::min(a,b),std::min(c,d),std::max(a,b),std::max(c,d)};
        };
        std::vector<Update> add;
        std::vector<Box> asks;
        for(unsigned n=rng()%35; n--;) add.push_back({box(),int(rng()%61)-30});
        for(unsigned n=rng()%55; n--;) asks.push_back(box());
        auto got=separable_rectangle_sum<C,T>(add,asks,x_prefix,y_prefix);
        assert(got.size()==asks.size());
        for(std::size_t i=0;i<asks.size();++i) {
            auto [l,d,r,u]=asks[i];
            T expect=0;
            for(C x=l;x<r;++x) for(C y=d;y<u;++y) {
                T value=0;
                for(const auto& q:add)
                    if(q.box.left<=x && x<q.box.right && q.box.bottom<=y && y<q.box.top)
                        value+=q.weight;
                expect+=value*(x_prefix(x+1)-x_prefix(x))*(y_prefix(y+1)-y_prefix(y));
            }
            assert(got[i]==expect);
        }
    }
    const std::vector<Update> extremes{
        {{LLONG_MIN,LLONG_MIN,LLONG_MAX,LLONG_MAX},-7},
        {{LLONG_MIN,0,0,LLONG_MAX},19},
        {{LLONG_MAX,LLONG_MIN,LLONG_MAX,LLONG_MAX},101},
        {{13,LLONG_MIN,LLONG_MAX,8},23}
    };
    const std::vector<Box> asks{
        {LLONG_MIN,LLONG_MIN,LLONG_MAX,LLONG_MAX},
        {LLONG_MIN,LLONG_MIN,0,0},{LLONG_MIN,8,13,LLONG_MAX},
        {0,LLONG_MIN,LLONG_MAX,LLONG_MAX},{LLONG_MAX,LLONG_MAX,LLONG_MAX,LLONG_MAX}
    };
    auto F=[](C x){return x%99-31;};
    auto G=[](C x){return (x%17)*(x%17);};
    auto got=separable_rectangle_sum<C,T>(extremes,asks,F,G);
    for(std::size_t i=0;i<asks.size();++i) {
        const auto b=asks[i];
        T expect=0;
        for(auto [a,w]:extremes) {
            auto l=std::max(a.left,b.left), d=std::max(a.bottom,b.bottom);
            auto r=std::min(a.right,b.right), u=std::min(a.top,b.top);
            if(l<r && d<u) expect+=w*(F(r)-F(l))*(G(u)-G(d));
        }
        assert(got[i]==expect);
    }
    auto ident=[](C x){return x;};
    bool rejected=false;
    try {
        const std::vector<Box> bad{{5,0,3,1}};
        separable_rectangle_sum<C,T>({},bad,ident,ident);
    } catch(const std::invalid_argument&) {rejected=true;}
    assert(rejected);
    rejected=false;
    try {
        const std::vector<Update> bad{{{0,3,0,2},1}};
        separable_rectangle_sum<C,T>(bad,{},ident,ident);
    } catch(const std::invalid_argument&) {rejected=true;}
    assert(rejected);
}
