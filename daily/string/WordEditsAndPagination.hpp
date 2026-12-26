#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordEditsAndPagination.hpp
// https://28q.github.io/eezCPLibrary/daily/string/WordEditsAndPagination.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// Remove adjacent ab or ba for their respective nonnegative rewards.
// Other bytes separate independent blocks.
inline std::uint64_t opposite_pair_erase_gain(std::string_view s, char a, char b,
                                               std::uint64_t ab, std::uint64_t ba) {
    if (a == b) throw std::invalid_argument("two different symbols required");
    if (ab < ba) { std::swap(ab, ba); std::swap(a, b); }
    std::size_t left = 0, right = 0;
    std::uint64_t ans = 0;
    auto add = [&](std::size_t n, std::uint64_t value) {
        if (value && n > (std::numeric_limits<std::uint64_t>::max() - ans) / value)
            throw std::overflow_error("pair score");
        ans += n * value;
    };
    for (char c : s) {
        if (c == a) ++left;
        else if (c == b && left) { --left; add(1,ab); }
        else if (c == b) ++right;
        else { add(std::min(left, right),ba); left = right = 0; }
    }
    add(std::min(left, right),ba);
    return ans;
}

// Lexicographically smallest index sequence spelling t with at most one mismatch.
inline std::optional<std::vector<std::size_t>> one_mismatch_subsequence_indices(
        std::string_view s, std::string_view t) {
    const auto m = t.size(), n = s.size();
    if (m > n) return std::nullopt;
    std::vector<std::size_t> latest(m + 1, n), answer;
    std::size_t j = m;
    for (std::size_t i = n; i && j;) { --i; if (s[i] == t[j-1]) latest[--j] = i; }
    j = 0;
    bool used = false;
    for (std::size_t i=0; i<n && j<m; ++i) {
        if (s[i] != t[j]) {
            if (used || (j+1 < m && (latest[j+1] == n || latest[j+1] <= i))) continue;
            used = true;
        }
        ++j; answer.push_back(i);
    }
    if (j != m) return std::nullopt;
    return answer;
}

// Split nonempty content with <index/total> suffixes. All nonfinal pieces
// have exactly width bytes; the final piece has positive payload.
inline std::optional<std::vector<std::string>> split_numbered_message(
        std::string_view s, std::size_t width) {
    if (s.empty()) return std::vector<std::string>{};
    const auto digits = [](std::size_t x) { std::size_t d=1; while (x>=10) { x/=10; ++d; } return d; };
    std::size_t prev_d = 0, remain = s.size();
    for (std::size_t k=1; k<=s.size(); ++k) {
        const auto d=digits(k);
        if (width <= 3+2*d) break;
        if (prev_d != d) {
            remain = s.size();
            for (std::size_t i=1; i<k; ++i) remain -= std::min(remain, width-3-d-digits(i));
            prev_d = d;
        }
        const auto available = width-3-2*d;
        if (remain && remain <= available) {
            std::vector<std::string> result;
            const auto denominator=std::to_string(k);
            std::size_t pos=0;
            for (std::size_t i=1; i<=k; ++i) {
                auto suffix="<"+std::to_string(i)+"/"+denominator+">";
                const auto take=std::min(s.size()-pos,width-suffix.size());
                result.push_back(std::string(s.substr(pos,take))+suffix); pos+=take;
            }
            return result;
        }
        remain -= std::min(remain,available);
    }
    return std::nullopt;
}

// Maximize number of mutually distinct nonempty factors; return exclusive ends.
// A separate resource error is never reported as "no partition".
inline std::vector<std::size_t> distinct_factor_partition(
        std::string_view s, std::size_t max_length=22) {
    if (s.size() > max_length) throw std::length_error("distinct partition cap");
    std::vector<std::size_t> ends, best;
    std::vector<std::string_view> pieces;
    auto dfs=[&](auto&& self, std::size_t i)->void {
        if (ends.size() + (s.size()-i) <= best.size()) return;
        if (i == s.size()) { if (ends.size()>best.size()) best=ends; return; }
        for (auto j=i+1; j<=s.size(); ++j) {
            auto p=s.substr(i,j-i);
            if (std::find(pieces.begin(),pieces.end(),p)!=pieces.end()) continue;
            pieces.push_back(p); ends.push_back(j); self(self,j);
            ends.pop_back(); pieces.pop_back();
        }
    };
    dfs(dfs,0);
    return best;
}

// Decode a digit sequence as a list of positive integers in [1,bound].
inline std::uint64_t bounded_decimal_partitions(std::string_view s, std::uint64_t bound,
                                               std::uint64_t mod=1000000007) {
    if (!mod) throw std::invalid_argument("positive modulus required");
    for (char c:s) if(c<'0'||c>'9') throw std::invalid_argument("decimal digits required");
    std::vector<std::uint64_t> count(s.size()+1);
    count[0]=1%mod;
    for (std::size_t i=0;i<s.size();++i) if(s[i]!='0' && count[i]) {
        std::uint64_t x=0;
        for(std::size_t j=i;j<s.size();++j) {
            const auto d=std::uint64_t(s[j]-'0');
            if(d>bound || x>(bound-d)/10) break;
            x=10*x+d;
            auto& dst=count[j+1];
            dst=dst>=mod-count[i] ? dst-(mod-count[i]) : dst+count[i];
        }
    }
    return count.back();
}

// Greedily pack maximal word prefixes; spread extra spaces leftmost first.
// Last and single-word lines are left aligned and padded to width bytes.
inline std::vector<std::string> justify_packed_words(std::span<const std::string> words, std::size_t width) {
    for (const auto& w:words)
        if(w.empty() || w.size()>width || w.find(' ')!=std::string::npos)
            throw std::invalid_argument("expected nonempty fitting words without spaces");
    std::vector<std::string> lines;
    for(std::size_t i=0; i<words.size();) {
        std::size_t j=i+1, used=words[i].size();
        while(j<words.size() && used<width && words[j].size() <= width-used-1) {
            used+=words[j].size()+1; ++j;
        }
        const auto gaps=j-i-1, extra=width-used;
        std::string line;
        line.reserve(width);
        for(std::size_t k=i;k<j;++k) {
            if(k>i) line.append(1+(j<words.size()?extra/gaps+(k-i<=extra%gaps):0),' ');
            line+=words[k];
        }
        line.append(width-line.size(),' '); lines.push_back(std::move(line)); i=j;
    }
    return lines;
}

// Push the next input byte or pop the stack to output; minimize unsigned byte order.
inline std::string lexicographic_stack_print(std::string_view s) {
    std::vector<unsigned> suffix(s.size()+1,256);
    for(std::size_t i=s.size();i--;) suffix[i]=std::min(suffix[i+1],unsigned(static_cast<unsigned char>(s[i])));
    std::string buffer, out;
    for(std::size_t i=0;i<s.size();++i) {
        buffer.push_back(s[i]);
        while(!buffer.empty() && static_cast<unsigned char>(buffer.back())<=suffix[i+1]) {
            out.push_back(buffer.back()); buffer.pop_back();
        }
    }
    return out;
}

// One simultaneous operation promotes any chosen lowercase ASCII letters by one
// (z -> a). Return lexicographically earliest indices and promoted positions.
struct CyclicPromotionSubsequence { std::vector<std::size_t> indices, promoted; };
inline std::optional<CyclicPromotionSubsequence> cyclic_promotion_subsequence(std::string_view s,std::string_view t) {
    for(auto word:{s,t}) for(char c:word) if(c<'a'||c>'z') throw std::invalid_argument("lowercase required");
    CyclicPromotionSubsequence plan;
    std::size_t j=0;
    for(std::size_t i=0; i<s.size() && j<t.size(); ++i) {
        if(s[i]!=t[j]) {
            if(char('a'+(s[i]-'a'+1)%26)!=t[j]) continue;
            plan.promoted.push_back(i);
        }
        plan.indices.push_back(i); ++j;
    }
    if(j!=t.size()) return std::nullopt;
    return plan;
}
} // namespace eez::daily
