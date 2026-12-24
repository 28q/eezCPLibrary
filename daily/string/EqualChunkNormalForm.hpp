#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EqualChunkNormalForm.hpp
// https://28q.github.io/eezCPLibrary/daily/string/EqualChunkNormalForm.hpp.html
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// Delete exactly k adjacent equal bytes until no such group remains.
inline std::string equal_chunk_normal_form(std::string_view p, std::size_t k) {
    if(!k) throw std::invalid_argument("equal chunk length must be positive");
    std::vector<std::pair<char,std::size_t>> st;
    for(auto c:p) {
        if(st.empty() || st.back().first!=c) st.emplace_back(c,0);
        if(++st.back().second==k) st.pop_back();
    }
    std::string out;
    for(auto [c,count]:st) out.append(count,c);
    return out;
}
} // namespace eez::daily
