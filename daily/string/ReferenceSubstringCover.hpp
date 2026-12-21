#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ReferenceSubstringCover.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ReferenceSubstringCover.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <iterator>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class ReferenceSubstringCover {
    struct Run { std::size_t base,length,document; bool reversed; };
    std::vector<std::uint16_t> corpus_;
    std::vector<Run> runs_;
    std::vector<int> sa_;

public:
    struct Piece { std::size_t document,begin,end; bool reversed; };

    explicit ReferenceSubstringCover(std::span<const std::string_view> documents,
                                     bool allow_reverse=false) {
        constexpr auto cap=std::size_t(std::numeric_limits<int>::max())-1;
        const std::size_t copies=allow_reverse?2:1;
        std::size_t n=0;
        for (auto s:documents) {
            if (s.size()>=(cap-n)/copies) throw std::length_error("reference corpus too large");
            n+=copies*(s.size()+1);
        }
        corpus_.reserve(n);
        runs_.reserve(copies*documents.size());
        auto append=[&](std::string_view s,std::size_t doc,bool rev) {
            runs_.push_back({corpus_.size(),s.size(),doc,rev});
            for (std::size_t i=0;i<s.size();++i) {
                const auto c=static_cast<unsigned char>(s[rev?s.size()-1-i:i]);
                corpus_.push_back(unsigned(c)+1);
            }
            corpus_.push_back(0);
        };
        for (std::size_t i=0;i<documents.size();++i) {
            append(documents[i],i,false);
            if (allow_reverse) append(documents[i],i,true);
        }
        const SuffixIndex index{std::span(corpus_)};
        sa_.assign(index.suffix_array().begin(),index.suffix_array().end());
    }
    std::optional<Piece> longest_prefix(std::string_view pattern) const {
        auto lo=sa_.begin(),hi=sa_.end();
        std::size_t length=0;
        if (lo==hi) return std::nullopt;
        for (unsigned char c:pattern) {
            auto value=[&](int pos) {
                const auto i=std::size_t(pos)+length;
                return i<corpus_.size()?unsigned(corpus_[i]):0U;
            };
            const unsigned symbol=unsigned(c)+1;
            const auto l=std::partition_point(lo,hi,[&](int i){return value(i)<symbol;});
            const auto r=std::partition_point(l,hi,[&](int i){return value(i)<=symbol;});
            if (l==r) break;
            lo=l; hi=r; ++length;
        }
        if (!length) return std::nullopt;
        const auto pos=std::size_t(*lo);
        const auto& run=*std::prev(std::upper_bound(runs_.begin(),runs_.end(),pos,
            [](std::size_t p,Run x){return p<x.base;}));
        const auto i=pos-run.base;
        if (run.reversed) return Piece{run.document,run.length-i-length,run.length-i,true};
        return Piece{run.document,i,i+length,false};
    }
    std::optional<std::vector<Piece>> decompose(std::string_view target) const {
        std::vector<Piece> out;
        while (!target.empty()) {
            const auto p=longest_prefix(target);
            if (!p) return std::nullopt;
            target.remove_prefix(p->end-p->begin);
            out.push_back(*p);
        }
        return out;
    }
};

} // namespace eez::daily
