#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LexicographicConcatenationView.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LexicographicConcatenationView.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class LexicographicConcatenationView {
    std::vector<std::string_view> words_;
    std::vector<std::size_t> order_, offsets_;
    std::vector<std::pair<std::size_t, std::size_t>> groups_;

    static int compare(std::string_view a, std::string_view b) {
        if (a.empty() || b.empty()) return (!a.empty()) - (!b.empty());
        for (std::size_t i = 0; i < a.size() + b.size(); ++i) {
            const auto x = static_cast<unsigned char>(i < a.size() ? a[i] : b[i - a.size()]);
            const auto y = static_cast<unsigned char>(i < b.size() ? b[i] : a[i - b.size()]);
            if (x != y) return x < y ? -1 : 1;
        }
        return 0;
    }
    std::size_t word_at(std::size_t pos) const {
        return std::size_t(std::upper_bound(offsets_.begin(), offsets_.end(), pos) - offsets_.begin() - 1);
    }
public:
    explicit LexicographicConcatenationView(std::span<const std::string_view> words, bool descending = false)
        : words_(words.begin(), words.end()), order_(words.size()) {
        std::size_t sum = 0;
        for (auto s : words_) {
            if (s.size() > std::numeric_limits<std::size_t>::max() - sum)
                throw std::length_error("concatenation length overflow");
            sum += s.size();
        }
        std::iota(order_.begin(), order_.end(), std::size_t{0});
        std::sort(order_.begin(), order_.end(), [&](auto i, auto j) {
            if (i == j) return false;
            const auto a = words_[i], b = words_[j];
            const int cmp = compare(a, b);
            if (!cmp) return i < j;
            return descending && !a.empty() && !b.empty() ? cmp > 0 : cmp < 0;
        });
        offsets_.push_back(0);
        for (auto i : order_) offsets_.push_back(offsets_.back() + words_[i].size());
        for (std::size_t l = 0; l < order_.size();) {
            auto r = l + 1;
            while (r < order_.size() && compare(words_[order_[l]], words_[order_[r]]) == 0) ++r;
            groups_.emplace_back(l, r);
            l = r;
        }
    }
    std::size_t size() const { return offsets_.back(); }
    std::span<const std::size_t> order() const { return order_; }
    std::span<const std::pair<std::size_t, std::size_t>> groups() const { return groups_; }
    unsigned char at(std::size_t pos) const {
        if (pos >= size()) throw std::out_of_range("concatenation position");
        const auto i = word_at(pos);
        return static_cast<unsigned char>(words_[order_[i]][pos - offsets_[i]]);
    }
    std::string slice(std::size_t l, std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("concatenation range");
        std::string s;
        if (l == r) return s;
        s.reserve(r - l);
        for (std::size_t i = word_at(l); l < r; ++i) {
            const auto end = std::min(r, offsets_[i + 1]);
            s.append(words_[order_[i]].substr(l - offsets_[i], end - l));
            l = end;
        }
        return s;
    }
};

} // namespace eez::daily
