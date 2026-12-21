#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AnagramMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/string/AnagramMatching.hpp.html
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class AnagramMatching {
    std::array<std::size_t, 256> want_{};
    std::size_t len_;
    template<class Visit>
    void scan(std::string_view text, Visit visit) const {
        if (text.size() < len_) return;
        if (!len_) {
            if (text.size() == std::numeric_limits<std::size_t>::max())
                throw std::length_error("too many empty windows");
            for (std::size_t l = 0; l <= text.size(); ++l) visit(l, std::size_t{0});
            return;
        }
        std::array<std::size_t, 256> have{};
        std::size_t need = len_;
        const auto add = [&](unsigned char c) { if (have[c]++ < want_[c]) --need; };
        const auto sub = [&](unsigned char c) { if (--have[c] < want_[c]) ++need; };
        for (std::size_t i = 0; i < len_; ++i) add(static_cast<unsigned char>(text[i]));
        visit(0, need);
        for (std::size_t i = len_; i < text.size(); ++i) {
            sub(static_cast<unsigned char>(text[i - len_]));
            add(static_cast<unsigned char>(text[i]));
            visit(i - len_ + 1, need);
        }
    }
public:
    explicit AnagramMatching(std::string_view pattern) : len_(pattern.size()) {
        for (unsigned char c : pattern) ++want_[c];
    }
    std::vector<std::size_t> replacement_costs(std::string_view text) const {
        std::vector<std::size_t> result;
        scan(text, [&](std::size_t, std::size_t d) { result.push_back(d); });
        return result;
    }
    std::vector<std::size_t> occurrences(std::string_view text, std::size_t max_replacements = 0) const {
        std::vector<std::size_t> result;
        scan(text, [&](std::size_t i, std::size_t d) { if (d <= max_replacements) result.push_back(i); });
        return result;
    }
};

} // namespace eez::daily
