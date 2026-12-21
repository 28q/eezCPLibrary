#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LocalAffineAlignment.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LocalAffineAlignment.hpp.html
#include "AffineGapAlignment.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct LocalAffineScore {
    std::int64_t match=2,mismatch=-1;
    std::int64_t operator()(unsigned char a,unsigned char b) const {
        return a==b ? match : mismatch;
    }
};
struct LocalAffineGaps {
    std::int64_t first_open=2,first_extend=1,second_open=2,second_extend=1;
};
struct LocalAffineAlignment {
    std::int64_t score=0;
    std::pair<std::size_t,std::size_t> first_range{},second_range{};
    std::vector<AlignmentColumn> columns;
};

template<class PairScore=LocalAffineScore>
LocalAffineAlignment local_affine_alignment(std::string_view a,std::string_view b,
                                           PairScore pair_score={},LocalAffineGaps gap={},
                                           bool traceback=true) {
    using Id=std::size_t;
    using I=std::int64_t;
    constexpr I max_value=1000000000000LL;
    const Id n=a.size(),m=b.size();
    if (n>9000000 || m>9000000-n)
        throw std::length_error("local affine alignment length limit");
    for (I x:{gap.first_open,gap.first_extend,gap.second_open,gap.second_extend})
        if (x<0 || x>max_value) throw std::invalid_argument("local affine gap cost outside [0,1e12]");
    LocalAffineAlignment out;
    if (n==0 || m==0) return out;

    struct Entry { I score=0; std::uint32_t first=0,second=0; };
    using Row=std::array<Entry,3>;
    std::vector<Row> previous(m+1),current(m+1);
    std::vector<unsigned char> trace;
    if (traceback) {
        if (n+1>trace.max_size()/(m+1)) throw std::length_error("local affine alignment trace too large");
        trace.resize((n+1)*(m+1));
    }
    unsigned end=3;
    for (Id i=1;i<=n;++i) {
        current[0]={};
        for (Id j=1;j<=m;++j) {
            const auto raw=pair_score(static_cast<unsigned char>(a[i-1]),static_cast<unsigned char>(b[j-1]));
            if (!std::in_range<I>(raw))
                throw std::invalid_argument("local affine pair score outside [-1e12,1e12]");
            const I gain=raw;
            if (gain < -max_value || gain > max_value)
                throw std::invalid_argument("local affine pair score outside [-1e12,1e12]");
            unsigned code=0;
            for (unsigned type=0;type<3;++type) {
                const auto& from=type==0 ? previous[j-1] : type==1 ? previous[j] : current[j-1];
                Entry best{};
                unsigned pred=3;
                if (!type && gain>0)
                    best={gain,static_cast<std::uint32_t>(i-1),static_cast<std::uint32_t>(j-1)};
                for (unsigned k=0;k<3;++k) if (from[k].score>0) {
                    const I change=type==0 ? gain :
                        type==1 ? -(k==type ? gap.first_extend : gap.first_open)
                                : -(k==type ? gap.second_extend : gap.second_open);
                    const I value=from[k].score+change;
                    if (value>best.score) {
                        best={value,from[k].first,from[k].second};
                        pred=k;
                    }
                }
                current[j][type]=best;
                code|=pred<<(2*type);
                if (best.score>out.score) {
                    out.score=best.score;
                    out.first_range={best.first,i};
                    out.second_range={best.second,j};
                    end=type;
                }
            }
            if (traceback) trace[i*(m+1)+j]=static_cast<unsigned char>(code);
        }
        current.swap(previous);
    }

    if (traceback && end!=3) {
        Id i=out.first_range.second,j=out.second_range.second;
        for (unsigned type=end;type!=3;) {
            out.columns.push_back(static_cast<AlignmentColumn>(type));
            const unsigned pred=(trace[i*(m+1)+j]>>(2*type))&3u;
            if (type!=2) --i;
            if (type!=1) --j;
            type=pred;
        }
        std::reverse(out.columns.begin(),out.columns.end());
    }
    return out;
}

} // namespace eez::daily
