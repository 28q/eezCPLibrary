#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FractionalCascade.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/FractionalCascade.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Key, class Less = std::less<Key>>
class FractionalCascade {
    using S = std::size_t;
    struct Entry { Key key; S rank, down; };
    std::vector<std::vector<Entry>> levels_;
    std::vector<S> sizes_;
    [[no_unique_address]] Less less_;

    bool before(const Key& a, const Key& key, bool upper) const {
        return upper ? !less_(key, a) : less_(a, key);
    }
    std::vector<S> query(S l, S r, const Key& key, bool upper) const {
        if (l > r || r > levels_.size()) throw std::out_of_range("FractionalCascade catalogs");
        std::vector<S> result;
        if (l == r) return result;
        result.reserve(r - l);
        const auto& start = levels_[l];
        S p = static_cast<S>(std::partition_point(start.begin(), start.end(),
            [&](const Entry& e) { return before(e.key, key, upper); }) - start.begin());
        for (S i = l; i < r; ++i) {
            const auto& here = levels_[i];
            result.push_back(p == here.size() ? sizes_[i] : here[p].rank);
            if (i == r - 1) break;
            const auto& next = levels_[i+1];
            p = p == here.size() ? next.size() : here[p].down;
            // Every second entry of next is in here, so at most one is missed.
            if (p && !before(next[p-1].key, key, upper)) --p;
        }
        return result;
    }

public:
    explicit FractionalCascade(const std::vector<std::vector<Key>>& catalogs, Less less = {})
        : levels_(catalogs.size()), sizes_(catalogs.size()), less_(std::move(less)) {
        const std::vector<Entry> empty;
        for (S i = catalogs.size(); i-- > 0;) {
            const auto& own = catalogs[i];
            if (!std::is_sorted(own.begin(), own.end(), less_))
                throw std::invalid_argument("FractionalCascade unsorted catalogs");
            const auto& next = i + 1 == catalogs.size() ? empty : levels_[i+1];
            auto& a = levels_[i];
            sizes_[i] = own.size();
            if (next.size()/2 > a.max_size() || own.size() > a.max_size() - next.size()/2)
                throw std::length_error("FractionalCascade size");
            a.reserve(own.size() + next.size()/2);
            S j = 0, k = 0, rank = 0, down = 0;
            while (j < own.size() || k < next.size()/2) {
                const bool use_own = j < own.size() &&
                    (k == next.size()/2 || !less_(next[k*2+1].key, own[j]));
                const auto& key = use_own ? own[j++] : next[k++*2+1].key;
                while (rank < own.size() && less_(own[rank], key)) ++rank;
                while (down < next.size() && less_(next[down].key, key)) ++down;
                a.push_back({key, rank, down});
            }
        }
    }
    S catalogs() const { return levels_.size(); }
    std::vector<S> lower_bounds(S l, S r, const Key& key) const { return query(l,r,key,false); }
    std::vector<S> upper_bounds(S l, S r, const Key& key) const { return query(l,r,key,true); }
};

} // namespace eez::daily
