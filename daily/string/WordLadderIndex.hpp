#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordLadderIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordLadderIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace eez::daily {

class WordLadderIndex {
    struct Key {
        std::size_t a, b;
        bool operator==(const Key&) const = default;
    };
    struct Hash {
        std::size_t operator()(Key k) const {
            return std::hash<std::size_t>{}(k.a) ^
                (std::hash<std::size_t>{}(k.b) + std::size_t(0x9e3779b9u) + (k.a << 6) + (k.a >> 2));
        }
    };
    std::vector<std::size_t> vertex_, id_;
    std::vector<std::vector<std::size_t>> edges_, buckets_;
public:
    explicit WordLadderIndex(std::span<const std::string_view> words) {
        if (words.empty()) return;
        const auto len = words.front().size();
        if (len == std::numeric_limits<std::size_t>::max()) throw std::length_error("word length overflow");
        std::unordered_map<Key, std::size_t, Hash> trie, bucket_id;
        std::unordered_map<std::size_t, std::size_t> unique;
        std::vector<std::size_t> pre(len + 1), suf(len + 1);
        const auto append = [&](std::size_t v, unsigned char c) {
            return trie.try_emplace(Key{v, c}, trie.size() + 2).first->second;
        };
        vertex_.reserve(words.size());
        for (std::size_t i = 0; i < words.size(); ++i) {
            const auto word = words[i];
            if (word.size() != len) throw std::invalid_argument("word ladder lengths differ");
            pre[0] = 0;
            for (std::size_t j = 0; j < len; ++j)
                pre[j + 1] = append(pre[j], static_cast<unsigned char>(word[j]));
            const auto [it, fresh] = unique.try_emplace(pre[len], id_.size());
            const auto v = it->second;
            vertex_.push_back(v);
            if (!fresh) continue;
            id_.push_back(i);
            edges_.emplace_back();
            edges_.back().reserve(len);
            suf[len] = 1;
            for (std::size_t j = len; j > 0; --j)
                suf[j - 1] = append(suf[j], static_cast<unsigned char>(word[j - 1]));
            for (std::size_t j = 0; j < len; ++j) {
                const auto [itb, new_bucket] = bucket_id.try_emplace(Key{pre[j], suf[j + 1]}, buckets_.size());
                const auto b = itb->second;
                if (new_bucket) buckets_.emplace_back();
                buckets_[b].push_back(v);
                edges_.back().push_back(b);
            }
        }
    }
    std::optional<std::vector<std::size_t>> shortest_path(std::size_t start, std::size_t target) const {
        const auto s = vertex_.at(start), t = vertex_.at(target), n = id_.size();
        if (s == t) return std::vector<std::size_t>{start};
        std::vector<std::size_t> parent(n, n), q{s};
        std::vector<bool> used(buckets_.size());
        parent[s] = s;
        for (std::size_t i = 0; i < q.size() && parent[t] == n; ++i) {
            const auto v = q[i];
            for (auto b : edges_[v]) if (!used[b]) {
                used[b] = true;
                for (auto w : buckets_[b]) if (parent[w] == n) {
                    parent[w] = v;
                    q.push_back(w);
                }
            }
        }
        if (parent[t] == n) return std::nullopt;
        std::vector<std::size_t> result{target};
        for (auto v = parent[t]; v != s; v = parent[v]) result.push_back(id_[v]);
        result.push_back(start);
        std::reverse(result.begin(), result.end());
        return result;
    }
};

} // namespace eez::daily
