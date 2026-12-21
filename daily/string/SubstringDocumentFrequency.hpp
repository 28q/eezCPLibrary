#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SubstringDocumentFrequency.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SubstringDocumentFrequency.hpp.html
#include "../data-structure/WaveletMatrix.hpp"
#include "SuffixIndex.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class SubstringDocumentFrequency {
    std::size_t documents_,longest_=0;
    std::vector<std::uint16_t> text_;
    std::vector<int> sa_;
    std::optional<WaveletMatrix<int>> previous_;

    int compare(std::size_t start,std::string_view p) const {
        for (unsigned char c:p) {
            if (start==text_.size()) return -1;
            const auto x=text_[start++];
            const auto y=unsigned(c)+1;
            if (x!=y) return x<y?-1:1;
        }
        return 0;
    }

public:
    struct Counts { std::size_t documents,occurrences; };

    explicit SubstringDocumentFrequency(std::span<const std::string_view> documents)
        : documents_(documents.size()) {
        constexpr auto bound=std::size_t(std::numeric_limits<int>::max());
        std::size_t n=0;
        for (auto s:documents) {
            if (s.size()>=bound-1-n) throw std::length_error("document corpus too large");
            n+=s.size()+1;
            longest_=std::max(longest_,s.size());
        }
        std::vector<int> owner;
        text_.reserve(n); owner.reserve(n);
        for (std::size_t i=0;i<documents.size();++i) {
            for (unsigned char c:documents[i]) {
                text_.push_back(unsigned(c)+1);
                owner.push_back(int(i));
            }
            text_.push_back(0); owner.push_back(-1);
        }
        {
            const SuffixIndex index{std::span(text_)};
            sa_.assign(index.suffix_array().begin(),index.suffix_array().end());
        }
        std::vector<int> prev(n,int(n));
        std::vector<int> last(documents_,0);
        for (std::size_t j=0;j<n;++j) {
            const auto id=owner[sa_[j]];
            if (id<0) continue;
            prev[j]=last[id];
            last[id]=int(j+1);
        }
        previous_.emplace(prev);
    }
    Counts query(std::string_view pattern) const {
        if (pattern.empty()) return {documents_,text_.size()};
        if (pattern.size()>longest_) return {0,0};
        const auto low=std::partition_point(sa_.begin(),sa_.end(),[&](int i) {
            return compare(i,pattern)<0;
        });
        const auto high=std::partition_point(low,sa_.end(),[&](int i) {
            return compare(i,pattern)<=0;
        });
        const auto l=std::size_t(low-sa_.begin()),r=std::size_t(high-sa_.begin());
        return {previous_->count_less(l,r,int(l+1)),r-l};
    }
};

} // namespace eez::daily
