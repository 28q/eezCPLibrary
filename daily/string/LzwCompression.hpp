#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LzwCompression.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LzwCompression.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace eez::daily {

// Codes are integers, not a GIF/TIFF bitstream. The dictionary stops growing at limit.
inline std::vector<std::uint32_t> lzw_encode(std::string_view text, std::uint32_t limit = 65536) {
    if (limit < 256) throw std::invalid_argument("LZW limit is below byte alphabet");
    std::vector<std::uint32_t> out;
    if (text.empty()) return out;
    std::unordered_map<std::uint64_t, std::uint32_t> transitions;
    std::uint32_t code = static_cast<unsigned char>(text.front()), next = 256;
    for (std::size_t i = 1; i < text.size(); ++i) {
        const auto c = static_cast<unsigned char>(text[i]);
        const auto key = (std::uint64_t(code) << 8) | c;
        if (const auto it = transitions.find(key); it != transitions.end()) code = it->second;
        else {
            out.push_back(code);
            if (next < limit) transitions.emplace(key, next++);
            code = c;
        }
    }
    out.push_back(code);
    return out;
}

inline std::optional<std::string> lzw_decode(std::span<const std::uint32_t> codes,
    std::uint32_t limit = 65536, std::size_t max_output = std::numeric_limits<std::size_t>::max()) {
    if (limit < 256) throw std::invalid_argument("LZW limit is below byte alphabet");
    if (codes.empty()) return std::string{};
    if (codes.front() >= 256) return std::nullopt;
    struct Entry { std::uint32_t parent; unsigned char tail, first; std::size_t length; };
    std::vector<Entry> dict;
    std::string out;
    const auto emit = [&](std::uint32_t code) {
        const auto len = code < 256 ? 1 : dict[code - 256].length;
        if (len > max_output - out.size() || len > out.max_size() - out.size()) return false;
        const auto start = out.size();
        out.resize(start + len);
        auto at = out.size();
        while (code >= 256) {
            const auto& node = dict[code - 256];
            out[--at] = static_cast<char>(node.tail);
            code = node.parent;
        }
        out[--at] = static_cast<char>(code);
        return true;
    };
    auto prev = codes.front();
    if (!emit(prev)) return std::nullopt;
    for (const auto code : codes.subspan(1)) {
        const auto next = 256 + dict.size();
        if (code > next || (code == next && next == limit)) return std::nullopt;
        const auto first = [&](std::uint32_t k) {
            return k < 256 ? static_cast<unsigned char>(k) : dict[k - 256].first;
        };
        if (next < limit) {
            const auto size = prev < 256 ? 1 : dict[prev - 256].length;
            dict.push_back({prev, first(code == next ? prev : code), first(prev), size + 1});
        }
        if (!emit(code)) return std::nullopt;
        prev = code;
    }
    return out;
}

} // namespace eez::daily
