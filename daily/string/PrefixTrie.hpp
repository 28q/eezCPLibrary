#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixTrie.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PrefixTrie.hpp.html
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T = char, class Less = std::less<T>>
class PrefixTrie {
    using Size = std::size_t;
    struct Node {
        std::map<T, Size, Less> child;
        Size total = 0, ends = 0;
        explicit Node(const Less& less) : child(less) {}
    };
    Less less_;
    std::vector<Node> nodes_;
    std::vector<Size> free_;

    Size allocate() {
        if (free_.empty()) {
            nodes_.emplace_back(less_);
            return nodes_.size() - 1;
        }
        // Pruned nodes have no children and both counters are zero.
        const auto v = free_.back();
        free_.pop_back();
        return v;
    }

    template<class Seq>
    std::optional<Size> find(const Seq& word) const {
        Size v = 0;
        for (const auto& x : word) {
            const auto it = nodes_[v].child.find(x);
            if (it == nodes_[v].child.end()) return std::nullopt;
            v = it->second;
        }
        return v;
    }

public:
    explicit PrefixTrie(Less less = {}) : less_(std::move(less)) { nodes_.emplace_back(less_); }
    Size size() const { return nodes_[0].total; }

    template<class Seq>
    void insert(const Seq& word) {
        Size v = 0;
        ++nodes_[v].total;
        for (const auto& x : word) {
            auto it = nodes_[v].child.find(x);
            if (it == nodes_[v].child.end()) {
                const auto u = allocate();
                nodes_[v].child.emplace(x, u);
                v = u;
            } else v = it->second;
            ++nodes_[v].total;
        }
        ++nodes_[v].ends;
    }

    template<class Seq>
    bool erase(const Seq& word) {
        std::vector<Size> path{0};
        for (const auto& x : word) {
            const auto& child = nodes_[path.back()].child;
            const auto it = child.find(x);
            if (it == child.end()) return false;
            path.push_back(it->second);
        }
        auto& ends = nodes_[path.back()].ends;
        if (!ends) return false;
        --ends;
        for (auto v : path) --nodes_[v].total;
        for (Size i = path.size() - 1; i && !nodes_[path[i]].total; --i) {
            nodes_[path[i - 1]].child.erase(word[i - 1]);
            free_.push_back(path[i]);
        }
        return true;
    }

    template<class Seq>
    Size count(const Seq& word) const {
        const auto v = find(word);
        return v ? nodes_[*v].ends : 0;
    }

    template<class Seq>
    Size count_prefix(const Seq& prefix) const {
        const auto v = find(prefix);
        return v ? nodes_[*v].total : 0;
    }

    template<class Seq>
    std::optional<Size> longest_prefix_length(const Seq& text) const {
        std::optional<Size> ans;
        if (nodes_[0].ends) ans = 0;
        Size v = 0, len = 0;
        for (const auto& x : text) {
            const auto it = nodes_[v].child.find(x);
            if (it == nodes_[v].child.end()) break;
            v = it->second;
            ++len;
            if (nodes_[v].ends) ans = len;
        }
        return ans;
    }

    template<class Seq>
    Size order_of_key(const Seq& word) const {
        Size v = 0, ans = 0;
        for (const auto& x : word) {
            ans += nodes_[v].ends;
            const auto& child = nodes_[v].child;
            const auto stop = child.lower_bound(x);
            for (auto it = child.begin(); it != stop; ++it) ans += nodes_[it->second].total;
            if (stop == child.end() || less_(x, stop->first)) return ans;
            v = stop->second;
        }
        return ans;
    }

    std::optional<std::vector<T>> kth(Size k) const {
        if (k >= size()) return std::nullopt;
        std::vector<T> out;
        Size v = 0;
        while (k >= nodes_[v].ends) {
            k -= nodes_[v].ends;
            for (const auto& [x, u] : nodes_[v].child) {
                if (k < nodes_[u].total) {
                    out.push_back(x);
                    v = u;
                    break;
                }
                k -= nodes_[u].total;
            }
        }
        return out;
    }
};

} // namespace eez::daily
