#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/FixedWordBuildAndRewrite.hpp
// https://28q.github.io/eezCPLibrary/daily/string/FixedWordBuildAndRewrite.hpp.html
#include <algorithm>
#include <array>
#include <bitset>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "MultiStringCommonSubstring.hpp"
#include "PrefixFunction.hpp"
#include "ZAlgorithm.hpp"

namespace eez::daily {

struct AlphabetRaise { unsigned char from,to; };
// Each listed move raises precisely the eligible positions that still need a greater byte.
inline std::optional<std::vector<AlphabetRaise>> subset_raises(std::string_view p,std::string_view q) {
    if(p.size()!=q.size()) return std::nullopt;
    std::array<std::bitset<256>,256> wants{};
    for(std::size_t i=0;i<p.size();i++){
        unsigned char a=p[i],b=q[i];
        if(a>b) return std::nullopt;
        if(a<b) wants[a].set(b);
    }
    std::vector<AlphabetRaise> out;
    for(unsigned a=0;a<255;++a) {
        if(wants[a].none()) continue;
        unsigned b=a+1;while(!wants[a].test(b))++b;
        out.push_back({static_cast<unsigned char>(a),static_cast<unsigned char>(b)});
        wants[a].reset(b);
        wants[b]|=wants[a];
    }
    return out;
}
// Lowercase 26-letter alphabet. At tick t (1-based), shift one never-used
// position forward by t letters, wrapping; ticks may remain unused.
inline std::optional<std::vector<std::size_t>> scheduled_letter_shifts(std::string_view p,std::string_view q) {
    if(p.size()!=q.size())return std::nullopt;
    std::array<std::size_t,26> count{};
    std::vector<std::size_t> ticks(p.size());
    for(std::size_t i=0;i<p.size();i++) {
        if(p[i]<'a'||p[i]>'z'||q[i]<'a'||q[i]>'z')return std::nullopt;
        const unsigned d=(q[i]-p[i]+26)%26;
        if(d) {
           if(count[d]>(std::numeric_limits<std::size_t>::max()-d)/26)
               throw std::overflow_error("required shift tick exceeds size_t");
           ticks[i]=26*(count[d]++)+d;
        }
    }
    return ticks;
}
struct EchoBuild {char op; char byte;}; // '+' : append byte; '*' : duplicate the whole word.
inline std::optional<std::vector<EchoBuild>> whole_echo_build(std::string_view p,std::string_view q) {
    if(!q.starts_with(p))return std::nullopt;
    const auto n=q.size(),start=p.size();
    if(n==std::numeric_limits<std::size_t>::max())throw std::length_error("word length");
    const auto z=z_algorithm(q);
    const auto inf=std::numeric_limits<std::size_t>::max();
    std::vector<std::size_t> cost(n+1,inf);
    std::vector<char> move(n+1,'+');
    cost[start]=0;
    for(std::size_t i=start;i<n;++i) {
       if(cost[i]+1<cost[i+1]){cost[i+1]=cost[i]+1;move[i+1]='+';}
       if(i && i<=n-i && z[i]>=i && cost[i]+1<cost[2*i]){cost[2*i]=cost[i]+1;move[2*i]='*';}
    }
    std::vector<EchoBuild> out;
    for(auto i=n;i>start;) {
        const char m=move[i];
        if(m=='*'){out.push_back({'*',0});i/=2;}
        else {out.push_back({'+',q[i-1]});--i;}
    }
    std::reverse(out.begin(),out.end()); return out;
}
struct EliminationLog {std::string initial,order;};
// Record the current word, erase all occurrences of the next byte, repeat until empty.
// Each distinct byte of the initial word occurs exactly once in the unknown order.
inline std::optional<EliminationLog> reconstruct_elimination_log(std::string_view log) {
    std::array<std::size_t,256> count{};
    std::string order;
    for(auto i=log.size();i--;) {
        unsigned char c=log[i];
        if(count[c]++==0)order.push_back(log[i]);
    }
    std::reverse(order.begin(),order.end());
    std::size_t n=0;
    for(std::size_t i=0;i<order.size();++i) {
       const auto f=count[static_cast<unsigned char>(order[i])];
       if(f%(i+1)) return std::nullopt;
       n+=f/(i+1);
    }
    std::string initial(log.substr(0,n)),s=initial;
    std::size_t at=0;
    for(char c:order){
        if(!log.substr(at).starts_with(s))return std::nullopt;
        at+=s.size();
        s.erase(std::remove(s.begin(),s.end(),c),s.end());
    }
    if(at!=log.size()||!s.empty())return std::nullopt;
    return EliminationLog{std::move(initial),std::move(order)};
}
struct DequeEdits {
    std::size_t drop_front,drop_back,prepend,append;
    std::size_t moves()const{return drop_front+drop_back+prepend+append;}
};
// Keep one longest common contiguous piece; insert the indicated prefix/suffix of Q.
inline DequeEdits deque_letter_edits(std::string_view p,std::string_view q) {
    const std::array<std::string_view,2> docs{p,q};
    const auto h=longest_shared_substring(docs,2);
    const auto n=static_cast<std::size_t>(h.length);
    const auto i=static_cast<std::size_t>(h.start);
    auto at=[&](std::string_view s,std::string_view part) {
        const auto hits=kmp_occurrences(s,part);
        return hits.front();
    };
    if(!n)return {p.size(),0,q.size(),0};
    const auto part=docs[h.word].substr(i,n);
    const auto a=h.word==0 ? i : at(p,part), b=h.word==1 ? i : at(q,part);
    return {a,p.size()-a-n,b,q.size()-b-n};
}
} // namespace eez::daily
