#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LeftmostWordCancellation.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LeftmostWordCancellation.hpp.html
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include "PrefixFunction.hpp"

namespace eez::daily {

struct LeftmostWordResult { std::string remaining; std::size_t deletions=0; };
// Always erase the LEFTMOST occurrence of a single nonempty literal word.
inline LeftmostWordResult leftmost_word_cancellation(std::string_view p,std::string_view word) {
    if(word.empty()) throw std::invalid_argument("empty removal word");
    const auto pi=prefix_function(word);
    std::vector<std::size_t> lens;
    LeftmostWordResult ans;
    for(auto c:p) {
        auto j=lens.empty()? 0 : lens.back();
        while(j && word[j]!=c) j=pi[j-1];
        if(word[j]==c) ++j;
        lens.push_back(j);
        ans.remaining.push_back(c);
        if(j==word.size()) {
            lens.resize(lens.size()-word.size());
            ans.remaining.resize(ans.remaining.size()-word.size());
            ++ans.deletions;
        }
    }
    return ans;
}
} // namespace eez::daily
