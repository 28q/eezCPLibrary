// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularCardRankProcesses.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularCardRankProcesses.hpp
#pragma once
#include "../data-structure/FenwickTree.hpp"
#include <cstdint>
#include <numeric>

namespace eez::daily::arrangement {
enum class RevealRule { count_top, rotate_then_reveal };
// Values are 1..n. Other public functions use zero-based positions and players.
inline std::vector<int> ranked_circular_reveal_deck(int n,RevealRule rule=RevealRule::count_top) {
    if(n<0||n>100000000) throw std::invalid_argument("invalid deck size");
    FenwickTree<int> live(std::vector<int>(n,1)); std::vector<int> a(n); int pos=0;
    for(int v=1;v<=n;++v){
        pos=(pos+v-(rule==RevealRule::count_top))%(n-v+1);
        auto i=live.lower_bound(pos+1); a[i]=v; live.add(i,-1);
    }
    return a;
}
inline std::vector<std::pair<int,int>> two_cursor_ring_selection(int n,std::uint64_t k,std::uint64_t m) {
    if(n<0||n>100000000||!k||!m) throw std::invalid_argument("invalid circular selection");
    FenwickTree<int> live(std::vector<int>(n,1)); std::vector<std::pair<int,int>> result;
    int start=0,end=n;
    for(int size=n;size>0;){
        int i=(live.prefix_sum(start)+int((k-1)%size))%size;
        int j=(live.prefix_sum(end)+size-1-int((m-1)%size))%size;
        int x=int(live.lower_bound(i+1)),y=int(live.lower_bound(j+1));
        result.emplace_back(x,y);live.add(x,-1);--size;
        if(x!=y){live.add(y,-1);--size;}
        start=x+1;end=y;
    }
    return result;
}
inline int start_for_ring_replacement_survivor(int n,std::uint64_t step,int desired=0){
    if(n<1||n>100000000||!step||desired<0||desired>=n) throw std::invalid_argument("invalid replacement circle");
    FenwickTree<int> live(std::vector<int>(n,1)); std::vector<int> label(n);std::iota(label.begin(),label.end(),0);
    int start=0;
    for(int size=n;size>1;--size){
        int v=(live.prefix_sum(start)+int((step-1)%size))%size;
        int seat=int(live.lower_bound(v+1));live.add(seat,-1);
        int w=(live.prefix_sum(seat)+int((step-1)%(size-1)))%(size-1);
        int other=int(live.lower_bound(w+1));label[seat]=label[other];
        live.add(other,-1);live.add(seat,1);start=seat+1;
    }
    return (desired-label[live.lower_bound(1)]+n)%n;
}
inline int split_hand_circle_winner(int n,std::uint64_t syllables){
    if(n<1||n>10000000||!syllables) throw std::invalid_argument("invalid hand circle");
    std::vector<int> initial(2*n);for(int i=0;i<n;++i)initial[2*i]=1;
    FenwickTree<int> live(std::move(initial));std::vector<unsigned char> phase(2*n),hands(n,1);
    int count=n,players=n,start=0;
    while(players>1){
        int rank=(live.prefix_sum(start)+int((syllables-1)%count))%count;
        int i=int(live.lower_bound(rank+1));start=i+1;
        if(phase[i]==0){phase[i]=phase[i+1]=1;live.add(i+1,1);++count;++hands[i/2];start=i;}
        else if(phase[i]==1)phase[i]=2;
        else{live.add(i,-1);--count;if(!--hands[i/2])--players;}
    }
    return int(live.lower_bound(1))/2;
}
} // namespace eez::daily::arrangement
