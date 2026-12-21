#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineClosestEqualPair.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineClosestEqualPair.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Online point replacement and closest pair of equal keys in a range.
// Only edges between consecutive occurrences of a key are needed.
template<class Key,class Less=std::less<Key>>
class OnlineClosestEqualPair {
    struct Block { std::vector<int> order,best; };
    std::vector<Key> values_;
    std::map<Key,std::set<int>,Less> positions_;
    int width_;
    std::vector<int> prev_,next_;
    std::vector<Block> blocks_;

    static std::vector<Key> input(std::span<const Key> a) {
        if (a.size()>static_cast<std::size_t>(std::numeric_limits<int>::max())) throw std::length_error("closest equal length");
        return {a.begin(),a.end()};
    }
    static int block_width(int n,int b) {
        if (b<0) throw std::invalid_argument("closest equal block width");
        return b?b:std::max(1,static_cast<int>(std::sqrt(n)));
    }
    void check(int i) const {
        if (i<0 || i>=size()) throw std::out_of_range("closest equal position");
    }
    bool order(int i,int j) const { return std::pair{next_[i],i}<std::pair{next_[j],j}; }
    int better(int i,int j) const {
        if (i<0) return j;
        if (j<0) return i;
        const auto a=next_[i]-i,b=next_[j]-j;
        return a<b || (a==b && i<j)?i:j;
    }
    void rebuild(Block& b) const {
        b.best.resize(b.order.size());
        int p=-1;
        for (std::size_t i=0;i<b.order.size();++i) b.best[i]=p=better(p,b.order[i]);
    }
    void change_next(int i,int j) {
        if (i<0 || next_[i]==j) return;
        auto& b=blocks_[i/width_];
        auto less=[&](int a,int c){return order(a,c);};
        if (next_[i]>=0) b.order.erase(std::lower_bound(b.order.begin(),b.order.end(),i,less));
        next_[i]=j;
        if (j>=0) b.order.insert(std::lower_bound(b.order.begin(),b.order.end(),i,less),i);
        rebuild(b);
    }
public:
    struct Hit {
        int distance,first,second;
        bool operator==(const Hit&) const=default;
    };
    explicit OnlineClosestEqualPair(std::span<const Key> a,int width=0,Less less=Less{})
        :values_(input(a)),positions_(std::move(less)),width_(block_width(size(),width)),
         prev_(a.size(),-1),next_(a.size(),-1),blocks_(size()/width_+(size()%width_!=0)) {
        for(int i=0;i<size();++i) {
            auto& p=positions_[values_[i]];
            if(!p.empty()) { const int j=*p.rbegin(); prev_[i]=j; next_[j]=i; }
            p.emplace_hint(p.end(),i);
        }
        for (std::size_t k=0;k<blocks_.size();++k) {
            auto& b=blocks_[k];
            const int l=static_cast<int>(k)*width_,len=std::min(width_,size()-l);
            b.order.reserve(len);
            b.best.reserve(len);
            for(int i=l;i<l+len;++i) if(next_[i]>=0) b.order.push_back(i);
            std::sort(b.order.begin(),b.order.end(),[&](int a,int c){return order(a,c);});
            rebuild(b);
        }
    }
    int size() const { return static_cast<int>(values_.size()); }
    Key get(int i) const { check(i); return values_[i]; }
    std::optional<int> previous_equal(int i) const {
        check(i);
        return prev_[i]>=0?std::optional<int>(prev_[i]):std::nullopt;
    }
    std::optional<int> next_equal(int i) const {
        check(i);
        return next_[i]>=0?std::optional<int>(next_[i]):std::nullopt;
    }
    bool set(int i,const Key& x) {
        check(i);
        auto old=positions_.find(values_[i]),added=positions_.try_emplace(x).first;
        if (old==added) return false;

        const int p=prev_[i],q=next_[i];
        auto& dst=added->second;
        const auto it=dst.insert(i).first,after=std::next(it);
        const int a=it==dst.begin()?-1:*std::prev(it),b=after==dst.end()?-1:*after;
        auto& src=old->second;
        src.erase(i);
        if(src.empty()) positions_.erase(old);

        change_next(p,q);
        change_next(a,i);
        change_next(i,b);
        if(q>=0) prev_[q]=p;
        if(b>=0) prev_[b]=i;
        prev_[i]=a;
        values_[i]=x;
        return true;
    }
    std::optional<Hit> query(int l,int r) const {
        if(l<0 || l>r || r>size()) throw std::out_of_range("closest equal range");
        int i=l,best=-1;
        auto one=[&](int p) {
            if(next_[p]>=0 && next_[p]<r) best=better(best,p);
        };
        auto hit=[&]() -> Hit { return {next_[best]-best,best,next_[best]}; };
        auto optimal=[&]() { return best>=0 && next_[best]-best==1; };
        while(i<r && i%width_) { one(i++); if(optimal()) return hit(); }
        while(r-i>=width_) {
            const auto& block=blocks_[i/width_];
            const auto a=std::lower_bound(block.order.begin(),block.order.end(),r,
                                          [&](int p,int x){return next_[p]<x;});
            if(a!=block.order.begin()) best=better(best,block.best[a-block.order.begin()-1]);
            if(optimal()) return hit();
            i+=width_;
        }
        while(i<r) { one(i++); if(optimal()) return hit(); }
        return best<0?std::nullopt:std::optional<Hit>(hit());
    }
};

} // namespace eez::daily
