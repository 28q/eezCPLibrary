#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleStrokePalette.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleStrokePalette.hpp.html
#include <algorithm>
#include <cstddef>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
struct SinglePaletteStroke {std::size_t left,right;int color;};
// Starting from background 0, paint every positive final color at most once,
// using one contiguous interval per color. Background cannot be painted.
inline std::optional<std::vector<SinglePaletteStroke>> single_stroke_palette(std::span<const int> q){
    std::map<int,std::size_t> last;for(std::size_t i=0;i<q.size();++i){if(q[i]<0)return std::nullopt;last[q[i]]=i;}
    std::vector<int> stack;std::map<int,bool> used;std::vector<SinglePaletteStroke> result;
    for(std::size_t i=0;i<q.size();++i){
        const int c=q[i];
        if(!c){if(!stack.empty())return std::nullopt;continue;}
        if(!used[c]){used[c]=true;stack.push_back(c);result.push_back({i,last[c]+1,c});}
        if(stack.back()!=c)return std::nullopt;
        if(i==last[c])stack.pop_back();
    }
    return result;
}
}  // namespace eez::daily
