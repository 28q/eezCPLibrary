#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubsequenceIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SubsequenceIndex.hpp.html
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Less = std::less<T>>
class SubsequenceIndex {
    using Size = std::size_t;
    Size n_;
    std::map<T, std::vector<Size>, Less> positions_;

public:
    template<class Seq>
    explicit SubsequenceIndex(const Seq& text, Less less = {})
        : n_(text.size()), positions_(std::move(less)) {
        for (Size i = 0; i < n_; ++i) positions_[text[i]].push_back(i);
    }

    Size size() const { return n_; }

    std::optional<Size> next(Size from, const T& x) const {
        assert(from <= n_);
        const auto it = positions_.find(x);
        if (it == positions_.end()) return std::nullopt;
        const auto& v = it->second;
        const auto p = std::lower_bound(v.begin(), v.end(), from);
        if (p == v.end()) return std::nullopt;
        return *p;
    }

    std::optional<Size> prev(Size before, const T& x) const {
        assert(before <= n_);
        const auto it = positions_.find(x);
        if (it == positions_.end()) return std::nullopt;
        const auto& v = it->second;
        const auto p = std::lower_bound(v.begin(), v.end(), before);
        if (p == v.begin()) return std::nullopt;
        return *(p - 1);
    }

    template<class Seq>
    std::optional<std::vector<Size>> earliest(const Seq& pattern, Size l, Size r) const {
        assert(l <= r && r <= n_);
        if (pattern.size() > r - l) return std::nullopt;
        std::vector<Size> out;
        out.reserve(pattern.size());
        for (const auto& x : pattern) {
            const auto p = next(l, x);
            if (!p || *p >= r) return std::nullopt;
            out.push_back(*p);
            l = *p + 1;
        }
        return out;
    }

    template<class Seq>
    std::optional<std::vector<Size>> latest(const Seq& pattern, Size l, Size r) const {
        assert(l <= r && r <= n_);
        if (pattern.size() > r - l) return std::nullopt;
        std::vector<Size> out(pattern.size());
        for (Size i = out.size(); i > 0; --i) {
            const auto p = prev(r, pattern[i - 1]);
            if (!p || *p < l) return std::nullopt;
            out[i - 1] = r = *p;
        }
        return out;
    }
};

template<class Seq, class Less = std::less<std::remove_cvref_t<decltype(std::declval<const Seq&>()[0])>>>
SubsequenceIndex(const Seq&, Less = {}) -> SubsequenceIndex<std::remove_cvref_t<decltype(std::declval<const Seq&>()[0])>, Less>;

} // namespace eez::daily
