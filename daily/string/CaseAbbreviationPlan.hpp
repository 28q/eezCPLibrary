#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/CaseAbbreviationPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/string/CaseAbbreviationPlan.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {

// Lowercase ASCII letters can be deleted or capitalized; uppercase are immutable.
// One character per original byte: '=' kept uppercase, '^' capitalized, '-' deleted.
inline std::optional<std::string> case_abbreviation_plan(
        std::string_view p, std::string_view q, std::size_t cell_limit = 20'000'000) {
    auto upper=[](char c){return 'A'<=c && c<='Z';};
    auto lower=[](char c){return 'a'<=c && c<='z';};
    for (auto c:p) if (!upper(c) && !lower(c)) return std::nullopt;
    for (auto c:q) if (!upper(c)) return std::nullopt;
    if (q.size()>p.size()) return std::nullopt;
    if (p.size()==std::numeric_limits<std::size_t>::max()) throw std::length_error("input length");
    const auto cols=q.size()+1;
    if ((p.size()+1)>cell_limit/cols) throw std::length_error("abbreviation cell limit");
    std::vector<char> from((p.size()+1)*cols);
    from[0]='.';
    for(std::size_t i=0;i<p.size();++i) {
        char c=p[i]; bool lo=lower(c);
        for(std::size_t j=0;j<cols;++j) if(from[i*cols+j]) {
            if(lo) from[(i+1)*cols+j]='-';
            if(j<q.size() && (lo? static_cast<char>(c-'a'+'A'):c)==q[j])
                from[(i+1)*cols+j+1]=lo?'^':'=';
        }
    }
    if(!from.back()) return std::nullopt;
    std::string ops(p.size(),'=');
    auto j=q.size();
    for(auto i=p.size();i;--i){
        ops[i-1]=from[i*cols+j];
        j-=ops[i-1]!='-';
    }
    return ops;
}
} // namespace eez::daily
