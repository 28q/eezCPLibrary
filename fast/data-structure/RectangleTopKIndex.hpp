#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/RectangleTopKIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/RectangleTopKIndex.hpp.html
#include "../../daily/data-structure/RangeExtremumIndex.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

class RectangleTopKIndex {
public:
    using I=std::int64_t;
    struct Point { I x,y,weight; bool operator==(const Point&) const=default; };
    struct Box { I xl,xr,yl,yr; };
    struct Hit { int index; Point point; bool operator==(const Hit&) const=default; };
    enum class Preference { largest,smallest };

private:
    using Rmq=eez::daily::RangeExtremumIndex<int>;
    struct Layer {
        Rmq best;
        std::vector<int> zeros;
    };
    struct View {int xl,xr,yl,yr;};
    struct Slice {int d,l,r;};
    std::vector<Point> p_;
    std::vector<int> x_order_,y_order_,y_start_,rank_,by_rank_;
    std::vector<I> ys_;
    std::vector<Layer> layer_;
    std::uint32_t full_y_=1;
    static constexpr int direct_limit=32;

    View view(Box q) const {
        if(q.xl>q.xr||q.yl>q.yr)throw std::invalid_argument("reversed rectangle top-k bounds");
        const auto a=std::lower_bound(x_order_.begin(),x_order_.end(),q.xl,
                                      [&](int i,I x){return p_[i].x<x;});
        const auto b=std::upper_bound(x_order_.begin(),x_order_.end(),q.xr,
                                      [&](I x,int i){return x<p_[i].x;});
        const auto c=std::lower_bound(ys_.begin(),ys_.end(),q.yl);
        const auto d=std::upper_bound(ys_.begin(),ys_.end(),q.yr);
        return {static_cast<int>(a-x_order_.begin()),static_cast<int>(b-x_order_.begin()),
                static_cast<int>(c-ys_.begin()),static_cast<int>(d-ys_.begin())};
    }
    bool empty(View z) const {return z.xl==z.xr||z.yl==z.yr;}
    int direct_size(View z) const {return std::min(z.xr-z.xl,y_start_[z.yr]-y_start_[z.yl]);}
    template<class F>
    void direct(View z,Box q,F&& f) const {
        if(z.xr-z.xl<=y_start_[z.yr]-y_start_[z.yl]){
            for(int j=z.xl;j<z.xr;++j){
                const int i=x_order_[j];
                if(q.yl<=p_[i].y&&p_[i].y<=q.yr)f(rank_[i]);
            }
        }else{
            for(int j=y_start_[z.yl];j<y_start_[z.yr];++j){
                const int i=y_order_[j];
                if(q.xl<=p_[i].x&&p_[i].x<=q.xr)f(rank_[i]);
            }
        }
    }
    template<class F>
    void cover(View q,Slice s,std::uint32_t a,std::uint32_t b,F& f) const {
        if(s.l==s.r||b<=std::uint32_t(q.yl)||std::uint32_t(q.yr)<=a)return;
        if(std::uint32_t(q.yl)<=a&&(b<=std::uint32_t(q.yr)||q.yr==int(ys_.size()))){
            f(s);
            return;
        }
        const auto& z=layer_[s.d].zeros;
        const int l=z[s.l],r=z[s.r],n=z.back();
        const auto m=a+(b-a)/2;
        cover(q,{s.d+1,l,r},a,m,f);
        cover(q,{s.d+1,n+(s.l-l),n+(s.r-r)},m,b,f);
    }
    template<class F>
    void cover(View q,F&& f) const {cover(q,{0,q.xl,q.xr},0,full_y_,f);}
    Hit hit(int rank) const {
        const int i=by_rank_[rank];
        return {i,p_[i]};
    }

public:
    explicit RectangleTopKIndex(std::span<const Point> points,Preference order=Preference::largest) {
        if(points.size()>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("rectangle top-k size");
        if(order!=Preference::largest&&order!=Preference::smallest)
            throw std::invalid_argument("invalid rectangle top-k order");
        p_.assign(points.begin(),points.end());
        const int n=static_cast<int>(p_.size());
        x_order_.resize(n);
        std::iota(x_order_.begin(),x_order_.end(),0);
        y_order_=x_order_;by_rank_=x_order_;rank_.resize(n);
        std::sort(x_order_.begin(),x_order_.end(),[&](int i,int j){
            return std::pair{p_[i].x,i}<std::pair{p_[j].x,j};
        });
        std::sort(y_order_.begin(),y_order_.end(),[&](int i,int j){
            return std::pair{p_[i].y,i}<std::pair{p_[j].y,j};
        });
        std::sort(by_rank_.begin(),by_rank_.end(),[&](int i,int j){
            if(p_[i].weight==p_[j].weight)return i<j;
            return order==Preference::largest?p_[i].weight>p_[j].weight:p_[i].weight<p_[j].weight;
        });
        for(int i=0;i<n;++i)rank_[by_rank_[i]]=i;
        std::vector<std::uint32_t> y_rank(n);
        for(int j=0;j<n;++j){
            const int i=y_order_[j];
            if(ys_.empty()||ys_.back()!=p_[i].y){ys_.push_back(p_[i].y);y_start_.push_back(j);}
            y_rank[i]=static_cast<std::uint32_t>(ys_.size()-1);
        }
        y_start_.push_back(n);
        if(!n)return;
        full_y_=std::bit_ceil(static_cast<std::uint32_t>(ys_.size()));
        const int bits=std::bit_width(full_y_)-1;
        layer_.reserve(bits+1);
        auto a=x_order_;
        std::vector<int> next(n);
        for(int depth=0;depth<=bits;++depth){
            std::vector<int> score(n);
            for(int i=0;i<n;++i)score[i]=rank_[a[i]];
            layer_.push_back({Rmq(std::move(score)),{}});
            if(depth==bits)break;
            const auto mask=std::uint32_t(1)<<(bits-1-depth);
            auto& z=layer_.back().zeros;
            z.resize(std::size_t(n)+1);
            for(int i=0;i<n;++i)z[i+1]=z[i]+((y_rank[a[i]]&mask)==0);
            int l=0,r=z.back();
            for(int i:a){
                if(y_rank[i]&mask)next[r++]=i;
                else next[l++]=i;
            }
            a.swap(next);
        }
    }

    std::size_t count(Box box) const {
        const auto q=view(box);
        if(empty(q))return 0;
        std::size_t out=0;
        if(direct_size(q)<=direct_limit)direct(q,box,[&](int){++out;});
        else cover(q,[&](Slice z){out+=z.r-z.l;});
        return out;
    }
    std::optional<Hit> best(Box box) const {
        const auto q=view(box);
        if(empty(q))return std::nullopt;
        int rank=std::numeric_limits<int>::max();
        if(direct_size(q)<=direct_limit)direct(q,box,[&](int z){rank=std::min(rank,z);});
        else cover(q,[&](Slice z){rank=std::min(rank,*layer_[z.d].best.extremum(z.l,z.r));});
        return rank==std::numeric_limits<int>::max()?std::nullopt:std::optional{hit(rank)};
    }
    // Emit receives a Hit; returning false stops after that already-emitted point.
    template<class Emit>
    std::size_t top_each(Box box,std::size_t k,Emit&& emit) const {
        const auto q=view(box);
        if(!k||empty(q))return 0;
        std::size_t done=0;
        if(direct_size(q)<=direct_limit){
            std::array<int,direct_limit> ranks;
            int used=0;
            direct(q,box,[&](int z){ranks[used++]=z;});
            std::sort(ranks.begin(),ranks.begin()+used);
            for(int i=0;i<used;++i){
                ++done;
                if(!emit(hit(ranks[i]))||done==k)break;
            }
            return done;
        }
        struct Item {Slice s;int mid,rank;};
        const auto worse=[](Item a,Item b){return a.rank>b.rank;};
        const auto entry=[&](Slice z){
            const auto& rmq=layer_[z.d].best;
            const int m=*rmq.arg_extremum(z.l,z.r);
            return Item{z,m,rmq.values()[m]};
        };
        std::vector<Item> heap;
        heap.reserve(2*layer_.size());
        cover(q,[&](Slice z){heap.push_back(entry(z));});
        std::make_heap(heap.begin(),heap.end(),worse);
        const auto push=[&](Slice z){
            if(z.l==z.r)return;
            heap.push_back(entry(z));std::push_heap(heap.begin(),heap.end(),worse);
        };
        while(!heap.empty()){
            std::pop_heap(heap.begin(),heap.end(),worse);
            const auto z=heap.back();heap.pop_back();
            ++done;
            if(!emit(hit(z.rank))||done==k)break;
            push({z.s.d,z.s.l,z.mid});
            push({z.s.d,z.mid+1,z.s.r});
        }
        return done;
    }
    std::vector<Hit> top_k(Box box,std::size_t k) const {
        std::vector<Hit> out;
        top_each(box,k,[&](Hit x){out.push_back(x);return true;});
        return out;
    }
};

} // namespace eez::fast
