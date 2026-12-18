#pragma once
#include "SuffixIndex.hpp"
#include <cstddef>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {

struct LexicographicShuffleResult {
    std::string text;
    // source[i] identifies the input contributing text[i], if requested.
    std::vector<std::size_t> source;
};

inline LexicographicShuffleResult lexicographic_shuffle(std::span<const std::string_view> words,
                                                        bool trace=false) {
    // The suffix index uses int positions. Also reserve room for separator values.
    constexpr std::size_t limit=std::numeric_limits<int>::max()-256;
    std::size_t size=0, packed_size=0;
    for(auto w:words) if(!w.empty()) {
        if(w.size()>=limit-packed_size) throw std::length_error("lexicographic shuffle too long");
        size+=w.size();
        packed_size+=w.size()+1;
    }
    LexicographicShuffleResult out;
    if(!size) return out;
    struct Cursor { int pos, end; std::size_t source; };
    std::vector<Cursor> cursors;
    std::vector<int> packed;
    packed.reserve(packed_size);
    for(std::size_t i=0;i<words.size();++i) if(!words[i].empty()) {
        const int start=int(packed.size());
        for(unsigned char c:words[i]) packed.push_back(c);
        const int end=int(packed.size());
        // One distinct high separator per active source prevents comparisons
        // leaking into the next word, breaking identical suffix ties by source.
        packed.push_back(256+int(cursors.size()));
        cursors.push_back({start,end,i});
    }
    const SuffixIndex index{std::span<const int>(packed)};
    const auto ranks=index.inverse_ranks();
    const auto cmp=[=](const Cursor& a,const Cursor& b) { return ranks[a.pos]>ranks[b.pos]; };
    std::priority_queue heap(cmp,std::move(cursors));
    out.text.reserve(size);
    if(trace) out.source.reserve(size);
    while(!heap.empty()) {
        auto c=heap.top();
        heap.pop();
        out.text.push_back(words[c.source][words[c.source].size()-std::size_t(c.end-c.pos)]);
        if(trace) out.source.push_back(c.source);
        if(++c.pos<c.end) heap.push(c);
    }
    return out;
}

} // namespace eez::daily
