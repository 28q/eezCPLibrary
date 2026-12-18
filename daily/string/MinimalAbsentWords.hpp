#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct MinimalAbsentWord {
    std::size_t begin, prefix_length;
    unsigned char last;
};

// Each word is represented by text.substr(begin,prefix_length) + last.
// The callback must not mutate or invalidate the input strings.
template<class Emit>
void for_each_minimal_absent_word(std::string_view text, std::string_view alphabet, Emit&& emit) {
    std::array<bool,256> allowed{},present{};
    for(unsigned char c:alphabet) allowed[c]=true;
    for(unsigned char c:text) {
        if(!allowed[c]) throw std::invalid_argument("minimal absent words text outside alphabet");
        present[c]=true;
    }
    if(text.size()>(std::size_t(std::numeric_limits<int>::max())-1)/2)
        throw std::length_error("minimal absent words text too long");
    for(unsigned c=0;c<256;++c)
        if(allowed[c]&&!present[c]) emit(MinimalAbsentWord{0,0,static_cast<unsigned char>(c)});
    if(text.empty()) return;

    using Edge=std::pair<unsigned char,int>;
    struct State { int len, link, end; std::vector<Edge> next; };
    std::vector<State> states;
    states.reserve(2*text.size());
    states.push_back({0,-1,0,{}});
    const auto at=[](auto& edges,unsigned char c) {
        return std::lower_bound(edges.begin(),edges.end(),c,
            [](const Edge& e,unsigned char x) {return e.first<x;});
    };
    int last=0;
    for(unsigned char c:text) {
        const int cur=int(states.size()), len=states[last].len+1;
        states.push_back({len,0,len,{}});
        int p=last;
        for(;p>=0;p=states[p].link) {
            auto& edges=states[p].next;
            const auto it=at(edges,c);
            if(it!=edges.end()&&it->first==c) break;
            edges.insert(it,{c,cur});
        }
        if(p>=0) {
            const int q=at(states[p].next,c)->second;
            if(states[p].len+1==states[q].len) states[cur].link=q;
            else {
                const int clone=int(states.size());
                states.push_back(states[q]);
                states[clone].len=states[p].len+1;
                states[q].link=states[cur].link=clone;
                for(;p>=0;p=states[p].link) {
                    auto& edges=states[p].next;
                    const auto it=at(edges,c);
                    if(it==edges.end()||it->first!=c||it->second!=q) break;
                    it->second=clone;
                }
            }
        }
        last=cur;
    }

    for(std::size_t v=1;v<states.size();++v) {
        const auto& node=states[v];
        const auto& suffix=states[node.link];
        const int len=suffix.len+1;
        // Only the shortest word in a state changes its right extension set
        // when its first byte is removed. Its suffix is longest in the link.
        auto i=node.next.begin();
        for(const auto& e:suffix.next) {
            while(i!=node.next.end()&&i->first<e.first) ++i;
            if(i==node.next.end()||i->first!=e.first)
                emit(MinimalAbsentWord{std::size_t(node.end-len),std::size_t(len),e.first});
        }
    }
}

inline std::vector<MinimalAbsentWord> minimal_absent_words(std::string_view text,
                                                           std::string_view alphabet) {
    std::vector<MinimalAbsentWord> out;
    for_each_minimal_absent_word(text,alphabet,[&](MinimalAbsentWord x) {out.push_back(x);});
    return out;
}

} // namespace eez::daily
