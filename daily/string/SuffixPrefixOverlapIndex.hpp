#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SuffixPrefixOverlapIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SuffixPrefixOverlapIndex.hpp.html
#include "../data-structure/UnionFind.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class SuffixPrefixOverlapIndex {
public:
    explicit SuffixPrefixOverlapIndex(std::span<const std::string_view> words) {
        if (words.size() >= std::size_t(std::numeric_limits<std::int32_t>::max()))
            throw std::length_error("too many words for suffix-prefix overlap index");
        terminal_.reserve(words.size());
        for (const auto word : words) {
            Id v = 0;
            for (unsigned char c : word) {
                auto [it, insert] = nodes_[v].edge.try_emplace(c, nodes_.size());
                const auto next = it->second;
                if (insert) {
                    const auto depth = nodes_[v].depth + 1;
                    nodes_.emplace_back().depth = depth;
                }
                v = next;
            }
            nodes_[v].word_ids.push_back(terminal_.size());
            terminal_.push_back(v);
        }
        std::vector<Id> bfs{0};
        for (Id i = 0; i < bfs.size(); ++i) {
            const Id v = bfs[i];
            for (const auto& [c, u] : nodes_[v].edge) {
                nodes_[u].fail = v == 0 ? 0 : step(nodes_[v].fail, c);
                bfs.push_back(u);
            }
        }

        std::vector<std::pair<Id, bool>> dfs{ {0, false} };
        order_.reserve(words.size());
        while (!dfs.empty()) {
            const auto [v, exit] = dfs.back();
            dfs.pop_back();
            if (exit) {
                nodes_[v].end = order_.size();
                continue;
            }
            nodes_[v].begin = order_.size();
            order_.insert(order_.end(), nodes_[v].word_ids.begin(), nodes_[v].word_ids.end());
            dfs.emplace_back(v, true);
            for (const auto& [c, u] : nodes_[v].edge) {
                (void)c;
                dfs.emplace_back(u, false);
            }
        }
    }

    // Source is a dictionary word by original ID, or an arbitrary byte string.
    std::vector<std::size_t> overlaps(std::size_t source) const {
        if (source >= terminal_.size()) throw std::out_of_range("suffix-prefix source ID");
        return row(terminal_[source]);
    }
    std::vector<std::size_t> overlaps(std::string_view source) const {
        Id v = 0;
        for (unsigned char c : source) v = step(v, c);
        return row(v);
    }

    std::size_t size() const { return terminal_.size(); }

private:
    using Id = std::size_t;
    struct Node {
        std::map<unsigned char, Id> edge;
        std::vector<Id> word_ids;
        Id fail = 0, begin = 0, end = 0, depth = 0;
    };
    std::vector<Node> nodes_{1};
    std::vector<Id> terminal_, order_;

    Id step(Id v, unsigned char c) const {
        while (true) {
            auto it = nodes_[v].edge.find(c);
            if (it != nodes_[v].edge.end()) return it->second;
            if (!v) return 0;
            v = nodes_[v].fail;
        }
    }

    std::vector<Id> row(Id v) const {
        std::vector<Id> out(size());
        if (!v || out.empty()) return out;
        // Each component's largest order position is the first still-unassigned target.
        UnionFind groups(static_cast<std::uint32_t>(size() + 1));
        std::vector<std::int32_t> next(size() + 1);
        std::iota(next.begin(), next.end(), std::int32_t(0));
        for (; v; v = nodes_[v].fail) {
            const auto& node = nodes_[v];
            auto l = next[groups.leader(static_cast<std::int32_t>(node.begin))];
            while (std::size_t(l) < node.end) {
                out[order_[l]] = node.depth;
                const auto after = next[groups.leader(l + 1)];
                groups.merge(l, l + 1);
                next[groups.leader(l)] = after;
                l = after;
            }
        }
        return out;
    }
};

} // namespace eez::daily
