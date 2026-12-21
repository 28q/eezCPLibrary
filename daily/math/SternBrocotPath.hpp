#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SternBrocotPath.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SternBrocotPath.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct SternBrocotFraction {
    std::uint64_t numerator,denominator;
    friend bool operator==(const SternBrocotFraction&,const SternBrocotFraction&)=default;
};
struct SternBrocotRun {
    bool right;
    std::uint64_t count;
    friend bool operator==(const SternBrocotRun&,const SternBrocotRun&)=default;
};

inline std::vector<SternBrocotRun> stern_brocot_encode(std::uint64_t a,std::uint64_t b) {
    if(!a||!b)throw std::invalid_argument("Stern-Brocot needs positive numerator and denominator");
    std::vector<SternBrocotRun> path;
    while(a!=b){
        if(a>b){const auto t=(a-1)/b;path.push_back({true,t});a-=t*b;}
        else {const auto t=(b-1)/a;path.push_back({false,t});b-=t*a;}
    }
    return path;
}

namespace stern_brocot_detail {
inline void validate(std::span<const SternBrocotRun> path) {
    for(std::size_t i=0;i<path.size();++i)
        if(!path[i].count||(i&&path[i-1].right==path[i].right))
            throw std::invalid_argument("noncanonical Stern-Brocot path");
}
inline std::uint64_t mul_add(std::uint64_t into,std::uint64_t src,std::uint64_t count) {
    if(src&&count>(std::numeric_limits<std::uint64_t>::max()-into)/src)
        throw std::overflow_error("Stern-Brocot fraction exceeds uint64_t");
    return into+src*count;
}
}

inline std::pair<SternBrocotFraction,SternBrocotFraction> stern_brocot_bounds(
    std::span<const SternBrocotRun> path) {
    stern_brocot_detail::validate(path);
    SternBrocotFraction low{0,1},high{1,0};
    for(const auto [right,k]:path){
        auto& into=right?low:high;
        const auto src=right?high:low;
        into.numerator=stern_brocot_detail::mul_add(into.numerator,src.numerator,k);
        into.denominator=stern_brocot_detail::mul_add(into.denominator,src.denominator,k);
    }
    return {low,high};
}
inline SternBrocotFraction stern_brocot_decode(std::span<const SternBrocotRun> path) {
    const auto [low,high]=stern_brocot_bounds(path);
    return {stern_brocot_detail::mul_add(low.numerator,high.numerator,1),
            stern_brocot_detail::mul_add(low.denominator,high.denominator,1)};
}
inline std::vector<SternBrocotRun> stern_brocot_common_prefix(
    std::span<const SternBrocotRun> a,std::span<const SternBrocotRun> b) {
    stern_brocot_detail::validate(a);stern_brocot_detail::validate(b);
    std::vector<SternBrocotRun> out;
    for(std::size_t i=0;i<std::min(a.size(),b.size())&&a[i].right==b[i].right;++i){
        out.push_back({a[i].right,std::min(a[i].count,b[i].count)});
        if(a[i].count!=b[i].count)break;
    }
    return out;
}
inline std::optional<std::vector<SternBrocotRun>> stern_brocot_ancestor_path(
    std::span<const SternBrocotRun> path,std::uint64_t depth) {
    stern_brocot_detail::validate(path);
    std::vector<SternBrocotRun> out;
    for(const auto [right,k]:path){
        if(!depth)break;
        const auto used=std::min(depth,k);
        out.push_back({right,used});
        depth-=used;
    }
    if(depth)return std::nullopt;
    return out;
}

} // namespace eez::daily
