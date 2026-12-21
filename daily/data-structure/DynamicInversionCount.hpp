#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicInversionCount.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicInversionCount.hpp.html
#include "RegisteredFenwick2D.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Key,class Less = std::less<Key>>
class DynamicInversionCount {
    using S=std::size_t;
    using I=long long;
    using Table=RegisteredFenwick2D<I>;
    std::vector<Key> keys_;
    std::vector<I> current_;
    std::vector<std::vector<I>> allowed_;
    std::optional<Table> table_;
    I total_=0;
    [[no_unique_address]] Less less_;

    I rank(const Key& x) const {
        return static_cast<I>(std::lower_bound(keys_.begin(),keys_.end(),x,less_)-keys_.begin());
    }
    void index(S i) const { if(i>=current_.size())throw std::out_of_range("DynamicInversionCount index"); }
    // Earlier keys strictly greater, and later keys strictly less.
    I contribution(S i,I key) const {
        const auto x=static_cast<I>(i), n=static_cast<I>(current_.size()), k=static_cast<I>(keys_.size());
        return (table_->prefix(x,k)-table_->prefix(x,key+1))
              +(table_->prefix(n,key)-table_->prefix(x+1,key));
    }

public:
    using Candidate=std::pair<S,Key>;
    DynamicInversionCount(const std::vector<Key>& initial,const std::vector<Candidate>& candidates,
                          Less less={})
        : keys_(initial), current_(initial.size()), allowed_(initial.size()), less_(std::move(less)) {
        if (initial.size()>static_cast<S>(std::numeric_limits<int>::max()) ||
            candidates.size()>static_cast<S>(std::numeric_limits<int>::max())-initial.size())
            throw std::length_error("DynamicInversionCount size");
        for(const auto& [i,key]:candidates){index(i);keys_.push_back(key);}
        std::stable_sort(keys_.begin(),keys_.end(),less_);
        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const Key& a,const Key& b){
            return !less_(a,b)&&!less_(b,a);
        }),keys_.end());
        for(S i=0;i<initial.size();++i) allowed_[i].push_back(current_[i]=rank(initial[i]));
        for(const auto& [i,key]:candidates)allowed_[i].push_back(rank(key));
        std::vector<typename Table::Point> points;
        points.reserve(initial.size()+candidates.size());
        for(S i=0;i<allowed_.size();++i){
            auto& row=allowed_[i];
            std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());
            for(auto x:row)points.emplace_back(static_cast<I>(i),x);
        }
        table_.emplace(points);
        for(S i=0;i<current_.size();++i){
            total_+=contribution(i,current_[i]);
            table_->add(static_cast<I>(i),current_[i],1);
        }
    }
    S size() const { return current_.size(); }
    std::int64_t count() const { return total_; }
    std::int64_t incident(S i) const { index(i);return contribution(i,current_[i]); }
    typename std::vector<Key>::const_reference get(S i) const { index(i);return keys_[current_[i]]; }
    bool set(S i,const Key& value) {
        index(i);
        const auto k=rank(value);
        if (static_cast<S>(k)==keys_.size() || less_(value,keys_[k]) ||
            !std::binary_search(allowed_[i].begin(),allowed_[i].end(),k)) return false;
        const I old=current_[i],x=static_cast<I>(i);
        if(old==k)return true;
        total_-=contribution(i,old);
        table_->add(x,old,-1);
        total_+=contribution(i,k);
        table_->add(x,k,1);
        current_[i]=k;
        return true;
    }
};

} // namespace eez::daily
