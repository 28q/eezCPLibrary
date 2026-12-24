#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelDescentErosion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelDescentErosion.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <vector>

namespace eez::daily {
// In each synchronous round erase every non-first entry below its current predecessor.
struct DescentErosion{std::size_t rounds;std::vector<std::size_t> death;};
inline DescentErosion parallel_descent_erosion(std::span<const int> p){
    DescentErosion out{0,std::vector<std::size_t>(p.size())};std::vector<std::size_t> st;
    for(std::size_t i=0;i<p.size();++i){
        std::size_t wait=0;
        while(!st.empty() && p[st.back()]<=p[i]){
            wait=std::max(wait,out.death[st.back()]);st.pop_back();
        }
        if(!st.empty())out.death[i]=wait+1;
        out.rounds=std::max(out.rounds,out.death[i]);st.push_back(i);
    }return out;
}
}  // namespace eez::daily
