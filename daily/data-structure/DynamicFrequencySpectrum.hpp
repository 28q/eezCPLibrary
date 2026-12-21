#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicFrequencySpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicFrequencySpectrum.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Multiset with online keys; the histogram is indexed by frequencies,
// not by key values. Zero-frequency keys are not stored.
template<class Key,class Less=std::less<Key>>
class DynamicFrequencySpectrum {
public:
    using Count=std::size_t;
    struct Mode { Count frequency; Key key; };
private:
    struct Order {
        using is_transparent=void;
        [[no_unique_address]] Less less;
        bool operator()(const Mode& a,const Mode& b) const {
            if (a.frequency!=b.frequency) return a.frequency>b.frequency;
            return less(a.key,b.key);
        }
        bool operator()(const Mode& a,Count b) const { return a.frequency>b; }
        bool operator()(Count a,const Mode& b) const { return a>b.frequency; }
    };
    using Counts=std::map<Key,Count,Less>;
    Count capacity_,size_=0;
    std::uint64_t pairs_=0;
    Counts counts_;
    std::set<Mode,Order> ranked_;
    std::vector<std::uint32_t> bit_;

    static Count check(Count limit) {
        if (limit>std::numeric_limits<std::uint32_t>::max() || limit==std::numeric_limits<Count>::max())
            throw std::length_error("frequency spectrum capacity");
        return limit;
    }
    static Count lowbit(Count p) { return p&(0-p); }
    static std::uint64_t choose_two(Count f) {
        return f?std::uint64_t(f)*(f-1)/2:0;
    }
    void change_bin(Count p,bool add) {
        // Called only for positive frequencies.
        for (;;) {
            if (add) ++bit_[p]; else --bit_[p];
            const auto step=lowbit(p);
            if (step>capacity_-p) break;
            p+=step;
        }
    }
    Count prefix(Count p) const {
        Count sum=0;
        for(;p;p-=lowbit(p)) sum+=bit_[p];
        return sum;
    }
    Count first_prefix(Count want,bool biased) const {
        Count p=0;
        std::uint64_t sum=0;
        for (auto step=std::bit_floor(capacity_);step;step/=2) {
            if (step>capacity_-p) continue;
            const auto q=p+step;
            const auto next=sum+bit_[q];
            if (next+(biased?q:0)<want) { p=q; sum=next; }
        }
        return p+1;
    }
    void replace(typename Counts::iterator it,const Key& key,Count value) {
        const auto old=it==counts_.end()?0:it->second;
        if (old==value) return;
        if (old) {
            auto node=ranked_.extract(Mode{old,it->first});
            if (value) {
                node.value().frequency=value;
                ranked_.insert(std::move(node));
            }
            change_bin(old,false);
        } else {
            it=counts_.emplace(key,value).first;
            ranked_.insert(Mode{value,it->first});
        }
        if (value) {
            it->second=value;
            change_bin(value,true);
        } else counts_.erase(it);
        size_=size_-old+value;
        pairs_=pairs_-choose_two(old)+choose_two(value);
    }
public:
    explicit DynamicFrequencySpectrum(Count capacity,Less less=Less{})
        :capacity_(check(capacity)),counts_(less),ranked_(Order{std::move(less)}),bit_(capacity_+1) {}
    Count capacity() const { return capacity_; }
    Count size() const { return size_; }
    Count distinct() const { return counts_.size(); }
    Count frequency(const Key& key) const {
        const auto it=counts_.find(key);
        return it==counts_.end()?0:it->second;
    }
    void set_frequency(const Key& key,Count value) {
        auto it=counts_.find(key);
        const auto old=it==counts_.end()?0:it->second;
        if (value>capacity_-(size_-old)) throw std::length_error("frequency spectrum capacity");
        replace(it,key,value);
    }
    void add(const Key& key,Count amount=1) {
        if (amount>capacity_-size_) throw std::length_error("frequency spectrum capacity");
        auto it=counts_.find(key);
        const auto old=it==counts_.end()?0:it->second;
        replace(it,key,old+amount);
    }
    bool erase(const Key& key,Count amount=1) {
        auto it=counts_.find(key);
        const auto old=it==counts_.end()?0:it->second;
        if (amount>old) return false;
        replace(it,key,old-amount);
        return true;
    }
    Count count_exactly(Count f) const {
        return f && f<=capacity_?prefix(f)-prefix(f-1):0;
    }
    Count count_at_least(Count f) const {
        if (!f) return distinct();
        return f<=capacity_?distinct()-prefix(f-1):0;
    }
    std::optional<Count> kth_frequency(Count k) const {
        return k<distinct()?std::optional<Count>(first_prefix(k+1,false)):std::nullopt;
    }
    std::optional<Mode> mode() const {
        if (ranked_.empty()) return std::nullopt;
        return *ranked_.begin();
    }
    template<class Emit>
    void visit_keys(Count f,Emit emit) const {
        const auto [a,b]=ranked_.equal_range(f);
        for(auto it=a;it!=b;++it) emit(it->key);
    }
    std::uint64_t equal_pairs() const { return pairs_; }
    std::uint64_t square_sum() const { return size_+2*pairs_; }
    // h is feasible iff prefix(h-1)+(h-1) < distinct().
    Count h_index() const { return distinct()?first_prefix(distinct(),true):0; }
};

} // namespace eez::daily
