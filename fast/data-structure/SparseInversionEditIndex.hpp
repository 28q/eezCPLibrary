#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/SparseInversionEditIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/SparseInversionEditIndex.hpp.html
#include "../../daily/data-structure/FenwickTree.hpp"
#include "../../daily/data-structure/WaveletRangeSum.hpp"
#include <algorithm>
#include <array>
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

struct WeightedInversionRecord {
    std::int64_t value;
    std::int32_t weight=1;
    friend bool operator==(const WeightedInversionRecord&,const WeightedInversionRecord&)=default;
};
struct SparseInversionEdit {
    std::size_t index;
    WeightedInversionRecord replacement;
};

class SparseInversionEditIndex {
public:
    using Record=WeightedInversionRecord;
    using Edit=SparseInversionEdit;
    using Wide=__int128_t;

private:
    using S=std::size_t;
    using Key=std::int64_t;
    using Mass=std::int64_t;
    std::vector<Record> original_;
    std::vector<Mass> prefix_;
    std::optional<eez::daily::WaveletRangeSum<Key,Mass>> sums_;
    Wide total_=0;

    static void check_size(S n) {
        if (n>static_cast<S>(std::numeric_limits<int>::max()))
            throw std::length_error("sparse inversion index size");
    }
    void check(S l,S r) const {
        if (l>r||r>size()) throw std::out_of_range("sparse inversion range");
    }
    Mass greater(S l,S r,Key x) const {
        if (x==std::numeric_limits<Key>::max()||l==r) return 0;
        return prefix_[r]-prefix_[l]-sums_->less_sum(l,r,x+1);
    }
    Wide incident(S l,S r,S i,Record a) const {
        if (!a.weight) return 0;
        return Wide(a.weight)*(greater(l,i,a.value)+sums_->less_sum(i+1,r,a.value));
    }
    Wide single(S l,S r,Edit edit) const {
        const auto old=original_[edit.index];
        if (old==edit.replacement) return 0;
        return incident(l,r,edit.index,edit.replacement)-incident(l,r,edit.index,old);
    }
    static Wide pair_score(Record a,Record b) {
        return a.value>b.value?Wide(a.weight)*b.weight:0;
    }
    Wide mutual(Edit a,Edit b) const {
        if (a.index>b.index) std::swap(a,b);
        const auto x=original_[a.index],y=original_[b.index];
        return pair_score(x,y)+pair_score(a.replacement,b.replacement)
             - pair_score(x,b.replacement)-pair_score(a.replacement,y);
    }

    Wide mutual_many(std::span<const Edit> changes) const {
        std::vector<Key> keys;
        if (changes.size()>keys.max_size()/2) throw std::length_error("sparse inversion edit key table");
        keys.reserve(2*changes.size());
        for (auto [i,replacement]:changes) {
            keys.push_back(original_[i].value);keys.push_back(replacement.value);
        }
        std::sort(keys.begin(),keys.end());
        keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
        const auto code=[&](Key x) {
            return static_cast<S>(std::lower_bound(keys.begin(),keys.end(),x)-keys.begin());
        };
        eez::daily::FenwickTree<Mass> diff(keys.size());
        Mass active=0;
        Wide answer=0;
        // A single prefix tree stores old mass minus replacement mass.
        for (const auto [i,b]:changes) {
            const auto a=original_[i];
            const auto u=code(a.value),v=code(b.value);
            answer+=Wide(a.weight)*(active-diff.prefix_sum(u+1))
                  - Wide(b.weight)*(active-diff.prefix_sum(v+1));
            diff.add(u,Mass(a.weight));
            diff.add(v,-Mass(b.weight));
            active+=Mass(a.weight)-Mass(b.weight);
        }
        return answer;
    }

    void build() {
        std::vector<Key> keys;
        std::vector<Mass> weights;
        keys.reserve(size());weights.reserve(size());
        prefix_.resize(size()+1);
        for (S i=0;i<size();++i) {
            keys.push_back(original_[i].value);weights.push_back(original_[i].weight);
            prefix_[i+1]=prefix_[i]+weights.back();
        }
        sums_.emplace(keys,weights);
        for (S i=0;i<size();++i)
            total_+=Wide(original_[i].weight)*greater(0,i,original_[i].value);
    }

public:
    explicit SparseInversionEditIndex(std::span<const Record> records) {
        check_size(records.size());
        original_.assign(records.begin(),records.end());
        build();
    }
    explicit SparseInversionEditIndex(std::span<const Key> values) {
        check_size(values.size());
        original_.reserve(values.size());
        for (Key x:values) original_.push_back({x,1});
        build();
    }

    S size() const { return original_.size(); }
    Record get(S i) const { return original_.at(i); }
    Wide score() const { return total_; }

    // All edits refer to the unchanged original. At a repeated position,
    // only the last listed replacement matters.
    Wide delta(S l,S r,std::span<const Edit> edits) const {
        check(l,r);
        for (const auto& e:edits)
            if (e.index<l||e.index>=r) throw std::out_of_range("sparse inversion edit outside range");
        if (edits.empty()) return 0;
        if (edits.size()==1) return single(l,r,edits[0]);
        if (edits.size()==2) {
            if (edits[0].index==edits[1].index) return single(l,r,edits[1]);
            return single(l,r,edits[0])+single(l,r,edits[1])+mutual(edits[0],edits[1]);
        }
        std::vector<S> order(edits.size());
        std::iota(order.begin(),order.end(),S{0});
        std::sort(order.begin(),order.end(),[&](S a,S b) {
            return edits[a].index==edits[b].index?a<b:edits[a].index<edits[b].index;
        });
        std::vector<Edit> changes;
        changes.reserve(std::min(edits.size(),r-l));
        Wide result=0;
        for (S i=0;i<order.size();) {
            auto j=i+1;
            while (j<order.size()&&edits[order[i]].index==edits[order[j]].index) ++j;
            const auto e=edits[order[j-1]];
            if (e.replacement!=original_[e.index]) {
                changes.push_back(e);
                result+=single(l,r,e);
            }
            i=j;
        }
        if (changes.size()==2) return result+mutual(changes[0],changes[1]);
        if (changes.size()>2) return result+mutual_many(changes);
        return result;
    }

    Wide score_after(std::span<const Edit> edits) const { return total_+delta(0,size(),edits); }

    Wide swap_after(S i,S j) const {
        const auto a=get(i),b=get(j);
        if (i==j||a==b) return total_;
        const std::array<Edit,2> swap{{{i,b},{j,a}}};
        return score_after(swap);
    }
};

} // namespace eez::fast
