#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicIntervalScheduling.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicIntervalScheduling.hpp.html

#include <algorithm>
#include <cassert>
#include <cmath>
#include <numeric>
#include <utility>
#include <vector>

namespace eez::daily {

// Maximum number of disjoint active intervals contained in [l, r).
// IDs are input positions. Touching endpoints are compatible.
class DynamicIntervalScheduling {
    using Time = long long;
    struct Entry {
        Time start, end;
        int id, next, length;
        Time finish;
    };
    std::vector<std::pair<Time, Time>> jobs;
    std::vector<int> order, block;
    std::vector<char> active;
    int width;
    std::vector<std::vector<Entry>> blocks;

    void rebuild(int b) {
        auto& a = blocks[b];
        a.clear();
        const int first = b * width;
        const int size = std::min(width, int(order.size()) - first);
        for (int k = first; k < first + size; ++k) {
            int id = order[k];
            auto [s, e] = jobs[id];
            // An earlier finish with a later/equal start dominates this job.
            if (active[id] && (a.empty() || a.back().start < s))
                a.push_back({s, e, id, 0, 1, e});
        }
        // Both starts and ends are monotone, and start < end ensures next > i.
        int n = int(a.size()), j = 0;
        for (auto& x : a) {
            while (j < n && a[j].start < x.end) ++j;
            x.next = j;
        }
        for (int i = n - 1; i >= 0; --i) {
            if (a[i].next == n) continue;
            const auto& y = a[a[i].next];
            a[i].length += y.length;
            a[i].finish = y.finish;
        }
    }

    int query(Time l, Time r, std::vector<int>* ids) const {
        int ans = 0;
        for (const auto& a : blocks) {
            if (l >= r) break;
            if (a.empty() || a.back().start < l) continue;
            auto it = l <= a.front().start ? a.begin() : std::lower_bound(a.begin(), a.end(), l,
                [](const Entry& x, Time t) { return x.start < t; });
            if (!ids && it->finish <= r) {
                ans += it->length;
                l = it->finish;
                continue;
            }
            // Only the final, truncated chain needs traversal for count().
            for (; it != a.end(); it = a.begin() + it->next) {
                if (it->end > r) return ans;
                if (ids) ids->push_back(it->id);
                ++ans;
                l = it->end;
            }
        }
        return ans;
    }

public:
    explicit DynamicIntervalScheduling(std::vector<std::pair<Time, Time>> intervals,
                                       bool initially_active = true)
        : jobs(std::move(intervals)), order(jobs.size()), block(jobs.size()),
          active(jobs.size(), initially_active), width(1 + int(std::sqrt(jobs.size()))),
          blocks((jobs.size() + width - 1) / width) {
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int i, int j) {
            auto [s, e] = jobs[i];
            auto [t, f] = jobs[j];
            return e != f ? e < f : s != t ? s > t : i < j;
        });
        for (int k = 0; k < int(order.size()); ++k) {
            int id = order[k];
            assert(jobs[id].first < jobs[id].second);
            block[id] = k / width;
        }
        for (int b = 0; b < int(blocks.size()); ++b) rebuild(b);
    }

    void set(int id, bool enabled) {
        assert(0 <= id && id < int(jobs.size()));
        if (active[id] == enabled) return;
        active[id] = enabled;
        rebuild(block[id]);
    }

    int count(Time l, Time r) const { return query(l, r, nullptr); }

    std::vector<int> select(Time l, Time r) const {
        std::vector<int> ids;
        query(l, r, &ids);
        return ids;
    }
};

}  // namespace eez::daily
