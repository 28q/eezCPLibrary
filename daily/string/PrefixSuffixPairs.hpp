#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixSuffixPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PrefixSuffixPairs.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace eez::daily {

struct PrefixSuffixPairInfo {
    std::size_t count = 0;
    std::optional<std::size_t> earliest;
};

inline std::vector<PrefixSuffixPairInfo> prefix_suffix_pairs(std::span<const std::string_view> words) {
    struct Key {
        std::size_t parent;
        unsigned pair;
        bool operator==(const Key&) const = default;
    };
    struct Hash {
        std::size_t operator()(Key k) const {
            return std::hash<std::size_t>{}(k.parent) ^
                (std::hash<unsigned>{}(k.pair) + std::size_t(0x9e3779b9u) + (k.parent << 6) + (k.parent >> 2));
        }
    };
    std::unordered_map<Key, std::size_t, Hash> child;
    std::vector<PrefixSuffixPairInfo> terminal(1), results;
    results.reserve(words.size());
    for (std::size_t i = 0; i < words.size(); ++i) {
        auto one = terminal[0];
        std::size_t v = 0;
        const auto s = words[i];
        for (std::size_t j = 0; j < s.size(); ++j) {
            const auto a = static_cast<unsigned char>(s[j]), b = static_cast<unsigned char>(s[s.size() - 1 - j]);
            const auto [it, fresh] = child.try_emplace(Key{v, (unsigned(a) << 8) | b}, terminal.size());
            v = it->second;
            if (fresh) terminal.emplace_back();
            one.count += terminal[v].count;
            if (terminal[v].earliest && (!one.earliest || *terminal[v].earliest < *one.earliest))
                one.earliest = terminal[v].earliest;
        }
        results.push_back(one);
        ++terminal[v].count;
        if (!terminal[v].earliest) terminal[v].earliest = i;
    }
    return results;
}

} // namespace eez::daily
