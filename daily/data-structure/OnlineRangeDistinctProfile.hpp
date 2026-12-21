#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OnlineRangeDistinctProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeDistinctProfile.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Fully online point assignments and range counts of distinct/singleton
// keys. Blocks sort the first and second previous occurrence positions.
template<class Key,class Less=std::less<Key>>
class OnlineRangeDistinctProfile {
public:
    struct Stats {
        int distinct=0,singletons=0,repeated=0;
        bool operator==(const Stats&) const=default;
    };
private:
    using Positions=std::set<int>;
    struct Block { std::vector<int> first,second; };
    std::vector<Key> values_;
    std::map<Key,Positions,Less> sets_;
    int width_;
    std::vector<int> before_,before2_;
    std::vector<Block> blocks_;

    static std::vector<Key> input(std::span<const Key> a) {
        if (a.size()>static_cast<std::size_t>(std::numeric_limits<int>::max())) throw std::length_error("distinct profile length");
        return {a.begin(),a.end()};
    }
    static int block_width(int n,int width) {
        if (width<0) throw std::invalid_argument("distinct profile block length");
        return width?width:std::max(1,static_cast<int>(std::sqrt(n)));
    }
    static std::pair<int,int> previous(const Positions& a,Positions::const_iterator i) {
        if (i==a.begin()) return {-1,-1};
        const auto j=std::prev(i);
        return {*j,j==a.begin()?-1:*std::prev(j)};
    }
    static void edit(std::vector<int>& sorted,int old,int value) {
        if (old==value) return;
        sorted.erase(std::lower_bound(sorted.begin(),sorted.end(),old));
        sorted.insert(std::lower_bound(sorted.begin(),sorted.end(),value),value);
    }
    void refresh(const Positions& a,Positions::const_iterator it) {
        if (it==a.end()) return;
        const auto i=*it;
        const auto [x,y]=previous(a,it);
        auto& b=blocks_[i/width_];
        edit(b.first,before_[i],x);
        edit(b.second,before2_[i],y);
        before_[i]=x;
        before2_[i]=y;
    }
    void refresh_two(const Positions& a,Positions::const_iterator it) {
        if (it==a.end()) return;
        refresh(a,it);
        refresh(a,std::next(it));
    }
    template<bool Both>
    std::pair<int,int> scan(int l,int r) const {
        if (l<0 || l>r || r>size()) throw std::out_of_range("distinct profile range");
        int first=0,second=0,i=l;
        auto one=[&](int p) {
            first+=before_[p]<l;
            if constexpr (Both) second+=before2_[p]<l;
        };
        while (i<r && i%width_) one(i++);
        while (r-i>=width_) {
            const auto& b=blocks_[i/width_];
            first+=static_cast<int>(std::lower_bound(b.first.begin(),b.first.end(),l)-b.first.begin());
            if constexpr (Both)
                second+=static_cast<int>(std::lower_bound(b.second.begin(),b.second.end(),l)-b.second.begin());
            i+=width_;
        }
        while (i<r) one(i++);
        return {first,second};
    }
public:
    explicit OnlineRangeDistinctProfile(std::span<const Key> a,int width=0,Less less=Less{})
        :values_(input(a)),sets_(std::move(less)),width_(block_width(size(),width)),
         before_(a.size()),before2_(a.size()),blocks_(size()/width_+(size()%width_!=0)) {
        for (int i=0;i<size();++i) {
            auto& p=sets_[values_[i]];
            const auto it=p.emplace_hint(p.end(),i);
            const auto [x,y]=previous(p,it);
            before_[i]=x; before2_[i]=y;
            auto& b=blocks_[i/width_];
            b.first.push_back(x);
            b.second.push_back(y);
        }
        for (auto& b:blocks_) {
            std::sort(b.first.begin(),b.first.end());
            std::sort(b.second.begin(),b.second.end());
        }
    }
    int size() const { return static_cast<int>(values_.size()); }
    Key get(int i) const { return values_.at(i); }
    bool set(int i,const Key& x) {
        auto& old=values_.at(i);
        auto a=sets_.find(old);
        auto b=sets_.try_emplace(x).first;
        if (a==b) return false;
        auto& previous_group=a->second;
        const auto after=previous_group.erase(previous_group.find(i));
        refresh_two(previous_group,after);
        if (previous_group.empty()) sets_.erase(a);

        auto& new_group=b->second;
        const auto it=new_group.insert(i).first;
        refresh(new_group,it);
        refresh_two(new_group,std::next(it));
        old=x;
        return true;
    }
    int distinct(int l,int r) const { return scan<false>(l,r).first; }
    Stats query(int l,int r) const {
        const auto [first,second]=scan<true>(l,r);
        const auto repeat=second-first;
        return {first,first-repeat,repeat};
    }
};

} // namespace eez::daily
