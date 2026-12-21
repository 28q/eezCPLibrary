#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DocumentUniqueSubstrings.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DocumentUniqueSubstrings.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

class DocumentUniqueSubstrings {
public:
    using Interval=std::pair<std::size_t,std::size_t>;
private:
    std::vector<std::vector<int>> lengths_;
    std::vector<std::optional<Interval>> shortest_;

public:
    explicit DocumentUniqueSubstrings(std::span<const std::string_view> documents)
        : lengths_(documents.size()),shortest_(documents.size()) {
        constexpr auto limit=std::size_t(std::numeric_limits<int>::max())-1;
        std::size_t n=0;
        for (auto d:documents) {
            if (d.size()>=limit-n) throw std::length_error("unique document corpus too large");
            n+=d.size()+1;
        }
        std::vector<std::uint16_t> text;
        std::vector<int> owner,begin;
        text.reserve(n); owner.reserve(n); begin.reserve(documents.size());
        for (std::size_t i=0;i<documents.size();++i) {
            begin.push_back(int(text.size()));
            lengths_[i].resize(documents[i].size(),0);
            for (unsigned char c:documents[i]) {
                text.push_back(unsigned(c)+1);
                owner.push_back(int(i));
            }
            text.push_back(0); owner.push_back(-1);
        }
        const SuffixIndex index{std::span(text)};
        const auto sa=index.suffix_array(),lcp=index.adjacent_lcp();
        // Separator suffixes precede every nonempty in-document suffix.
        const auto head=documents.size();
        std::vector<int> common(n,0);
        for (std::size_t l=head;l<n;) {
            const auto id=owner[sa[l]];
            auto r=l+1;
            while (r<n && owner[sa[r]]==id) ++r;
            if (l>head) {
                int shared=lcp[l-1];
                for (auto i=l;i<r;++i) {
                    shared=std::min(shared,lcp[i-1]);
                    common[i]=shared;
                }
            }
            if (r<n) {
                int shared=lcp[r-1];
                for (auto i=r;i>l;) {
                    --i;
                    shared=std::min(shared,lcp[i]);
                    common[i]=std::max(common[i],shared);
                }
            }
            l=r;
        }
        for (std::size_t i=head;i<n;++i) {
            const auto p=sa[i],id=owner[p],local=p-begin[id];
            const auto candidate=common[i]+1;
            const auto start=std::size_t(local),len=std::size_t(candidate);
            if (len>lengths_[id].size()-start) continue;
            lengths_[id][start]=candidate;
            auto& best=shortest_[id];
            // Scan in byte-lexicographic order; only equal contents may replace a length tie.
            if (!best || len<best->second-best->first ||
                (len==best->second-best->first && start<best->first &&
                 index.lce(p,begin[id]+int(best->first))>=candidate)) best=Interval{start,start+len};
        }
    }

    std::optional<Interval> shortest(std::size_t document) const { return shortest_.at(document); }
    std::optional<Interval> shortest_at(std::size_t document,std::size_t begin) const {
        const auto d=lengths_.at(document).at(begin);
        if (!d) return std::nullopt;
        return Interval{begin,begin+std::size_t(d)};
    }
};

} // namespace eez::daily
