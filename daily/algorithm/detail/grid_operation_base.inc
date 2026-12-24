// Shared representation for fixed 2D contest operations. No generic solver.
#pragma once
#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
namespace eez::daily::board {
using Bits = std::vector<std::string>; // characters '0' and '1' only
using Matrix = std::vector<std::vector<std::int32_t>>;
struct Cell { int r,c; friend bool operator==(Cell,Cell) = default; };
namespace detail {
struct Shape { int h,w; friend bool operator==(Shape,Shape) = default; };
template<class G> inline Shape shape(const G& g){
    const auto h=g.size(), w=g.empty()?0:g.front().size();
    const auto lim=static_cast<std::size_t>(std::numeric_limits<int>::max()-1);
    if(h>lim || w>lim || (h && w>lim/h)) throw std::length_error("board index limit");
    for(auto const& row:g) if(row.size()!=w) throw std::invalid_argument("ragged board");
    return {static_cast<int>(h),static_cast<int>(w)};
}
inline Shape bits(const Bits& b){
    auto s=shape(b);
    for(auto const& row:b) for(char x:row) if(x!='0'&&x!='1') throw std::invalid_argument("nonbinary cell");
    return s;
}
inline void positive(int a,int b){if(a<=0||b<=0) throw std::invalid_argument("nonpositive brush");}
inline constexpr int dr[]={-1,0,1,0}, dc[]={0,1,0,-1};
}
}
