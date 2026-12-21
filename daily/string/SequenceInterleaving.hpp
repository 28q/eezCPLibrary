#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/SequenceInterleaving.hpp
// https://28q.github.io/eezCPLibrary/daily/string/SequenceInterleaving.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct SequenceInterleaving {
    std::uint64_t embeddings=0;
    bool overflow=false;
    std::optional<std::size_t> min_switches;
    std::vector<unsigned char> source;
};

namespace sequence_interleaving_detail {
using Z=std::size_t;
using U=std::uint64_t;
inline constexpr auto inf=std::numeric_limits<Z>::max();
inline constexpr auto max_count=std::numeric_limits<U>::max();

struct Cell {
    U count=0;
    bool overflow=false;
    std::array<Z,2> switches{inf,inf};
};

template<class A,class B,class T>
SequenceInterleaving solve(const A& a,const B& b,const T& target,bool reconstruct) {
    const Z n=a.size(),m=b.size();
    using Parent=std::array<unsigned char,2>;
    std::vector<Parent> prev;
    if (m==inf) throw std::length_error("interleaving row too large");
    if (reconstruct) {
        if (n==inf || n+1>prev.max_size()/(m+1))
            throw std::length_error("interleaving traceback table too large");
        prev.resize((n+1)*(m+1));
    }
    std::vector<Cell> row(m+1);
    for (Z i=0;;++i) {
        for (Z j=0;j<=m;++j) {
            if (!i && !j) {row[0].count=1;continue;}
            Cell now;
            auto append=[&](const Cell& old,unsigned lane,bool first) {
                if (old.overflow || old.count>max_count-now.count) {
                    now.count=max_count; now.overflow=true;
                } else now.count+=old.count;
                if (first) {now.switches[lane]=0;return;}
                for (unsigned char p=0;p<2;++p) if (old.switches[p]!=inf) {
                    const auto candidate=old.switches[p]+(p!=lane);
                    if (candidate<now.switches[lane]) {
                        now.switches[lane]=candidate;
                        if (reconstruct) prev[i*(m+1)+j][lane]=p;
                    }
                }
            };
            if (i && a[i-1]==target[i+j-1]) append(row[j],0,i==1 && !j);
            if (j && b[j-1]==target[i+j-1]) append(row[j-1],1,j==1 && !i);
            row[j]=now;
        }
        if (i==n) break;
    }
    const auto end=row[m];
    SequenceInterleaving result;
    result.embeddings=end.count; result.overflow=end.overflow;
    if (!end.count) return result;
    if (!n && !m) {result.min_switches=0;return result;}
    unsigned char lane=end.switches[0]<=end.switches[1]?0:1;
    result.min_switches=end.switches[lane];
    if (reconstruct) {
        result.source.reserve(n+m);
        for (Z i=n,j=m;i||j;) {
            result.source.push_back(lane);
            const auto p=prev[i*(m+1)+j][lane];
            if (lane==0) --i; else --j;
            lane=p;
        }
        std::reverse(result.source.begin(),result.source.end());
    }
    return result;
}
} // namespace sequence_interleaving_detail

template<class A,class B,class T>
SequenceInterleaving sequence_interleaving(const A& a,const B& b,const T& target,
                                           bool reconstruct=true) {
    const std::size_t n=a.size(),m=b.size(),total=target.size();
    if (n>total || m!=total-n) return {};
    if (n>=m) return sequence_interleaving_detail::solve(a,b,target,reconstruct);
    auto out=sequence_interleaving_detail::solve(b,a,target,reconstruct);
    for (auto& v:out.source) v^=1;
    return out;
}

} // namespace eez::daily
