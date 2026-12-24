#include "../daily/algorithm/DominoTilingFlips.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using Board=std::vector<std::string>;
using namespace eez::daily;

static bool turn(Board& a, std::size_t r, std::size_t c) {
    assert(r+1<a.size() && c+1<a[r].size());
    char &x=a[r][c], &y=a[r][c+1], &z=a[r+1][c], &w=a[r+1][c+1];
    if(x=='L'&&y=='R'&&z=='L'&&w=='R') {x=y='U';z=w='D';return true;}
    if(x=='U'&&y=='U'&&z=='D'&&w=='D') {x=z='L';y=w='R';return true;}
    return false;
}

static void enumerate(Board& a,std::vector<Board>& all) {
    const int h=static_cast<int>(a.size()),w=static_cast<int>(a[0].size());
    int i=0;
    while(i<h*w && a[i/w][i%w]!='?') ++i;
    if(i==h*w) {all.push_back(a);return;}
    const int r=i/w,c=i%w;
    if(c+1<w && a[r][c+1]=='?') {
        a[r][c]='L'; a[r][c+1]='R'; enumerate(a,all); a[r][c]=a[r][c+1]='?';
    }
    if(r+1<h && a[r+1][c]=='?') {
        a[r][c]='U'; a[r+1][c]='D'; enumerate(a,all); a[r][c]=a[r+1][c]='?';
    }
}

static std::size_t small(int h,int w) {
    Board blank(h,std::string(w,'?')); std::vector<Board> states;
    enumerate(blank,states);
    std::map<Board,int> ids;
    for(int i=0;i<static_cast<int>(states.size());++i) {
        assert(is_domino_tiling(states[i]));
        assert(ids.emplace(states[i],i).second);
    }
    std::vector<std::vector<int>> adj(states.size());
    for(int i=0;i<static_cast<int>(states.size());++i) {
        for(int r=0;r+1<h;++r) for(int c=0;c+1<w;++c) {
            auto nxt=states[i]; if(turn(nxt,r,c)) adj[i].push_back(ids.at(nxt));
        }
    }
    for(int i=0;i<static_cast<int>(states.size());++i) {
        std::queue<int> qu; qu.push(i);
        std::vector<int> dist(states.size(),-1); dist[i]=0;
        while(!qu.empty()) {
            const int x=qu.front(); qu.pop();
            for(int y:adj[x]) if(dist[y]==-1) {dist[y]=dist[x]+1; qu.push(y);}
        }
        for(int j=0;j<static_cast<int>(states.size());++j) {
            assert(dist[j]>=0);
            const auto d=static_cast<std::uint64_t>(dist[j]);
            assert(domino_tiling_flip_distance(states[i],states[j])==d);
            auto cur=states[i]; std::uint64_t calls=0;
            auto full=for_each_domino_tiling_flip(states[i],states[j],[&](DominoTilingFlip f) {
                ++calls; assert(turn(cur,f.row,f.col));
            });
            assert(full && full->minimum==d && full->emitted==d && calls==d && cur==states[j]);
            if((i*41+j)%31==0) {
                const auto cap=d/2; calls=0; cur=states[i];
                auto part=for_each_domino_tiling_flip(states[i],states[j],[&](DominoTilingFlip f) {
                    ++calls; assert(turn(cur,f.row,f.col));
                },cap);
                assert(part && part->minimum==d && part->emitted==cap && calls==cap);
                // Independent BFS from start gives this distance only for a genuine shortest prefix.
                assert(dist[ids.at(cur)]==static_cast<int>(cap));
            }
        }
    }
    return states.size()*states.size();
}

// Concentric alternating matchings of each even perimeter. Their heights differ
// by one unit of flip distance at every point strictly inside each ring.
static Board rings(int n, int phase) {
    Board a(n,std::string(n,'?'));
    for(int l=0;l<n/2;++l) {
        int hi=n-l-1;
        std::vector<std::pair<int,int>> path;
        for(int c=l;c<=hi;++c) path.emplace_back(l,c);
        for(int r=l+1;r<=hi;++r) path.emplace_back(r,hi);
        for(int c=hi-1;c>=l;--c) path.emplace_back(hi,c);
        for(int r=hi-1;r>l;--r) path.emplace_back(r,l);
        for(std::size_t k=phase;k<path.size();k+=2) {
            auto [r,c]=path[k]; auto [u,v]=path[(k+1)%path.size()];
            if(r==u) {a[r][std::min(c,v)]='L';a[r][std::max(c,v)]='R';}
            else {a[std::min(r,u)][c]='U';a[std::max(r,u)][c]='D';}
        }
    }
    return a;
}
static std::uint64_t expected(int n) {
    std::uint64_t d=0;
    for(std::uint64_t side=n-1; side>0; side-=2) {
        d+=side*side; if(side==1) break;
    }
    return d;
}

int main() {
    auto reject=[](const Board& a,const Board& b) {
        bool called=false; assert(!domino_tiling_flip_distance(a,b));
        assert(!for_each_domino_tiling_flip(a,b,[&](auto){called=true;})); assert(!called);
    };
    for(const Board& bad: std::vector<Board>{{"L"},{"RL"},{"UD"},{"U","U"},{"DD","UU"},
            {"LR","L"},{"L#"},{"."},{"UR","DL"},{"LUR","DDD"},{"lr"}}) {
        assert(!is_domino_tiling(bad)); reject(bad,bad);
    }
    reject({},Board(1)); reject({"LR"},{"U","D"}); reject({"LR"},{"LRLR"});
    assert(is_domino_tiling({}) && is_domino_tiling(Board(3)));
    assert(domino_tiling_flip_distance({}, {})==0);
    assert(domino_tiling_flip_distance(Board(3),Board(3))==0);

    // Exhaust even malformed inputs: all labellings over LRUD# on a 2x3 rectangle.
    Board g(2,std::string(3,'?'));
    std::vector<Board> all; enumerate(g,all);
    constexpr char letters[]="LRUD#";
    for(int word=0;word<15625;++word) {
        int x=word;
        for(auto& row:g) for(auto& ch:row) {ch=letters[x%5]; x/=5;}
        const bool truth=std::find(all.begin(),all.end(),g)!=all.end();
        assert(is_domino_tiling(g)==truth);
        if(!truth) reject(g,g);
    }
    std::size_t pairs=0;
    for(int h=1;h<=4;++h) for(int w=1;w<=4;++w) pairs+=small(h,w);
    for(auto [h,w]:std::array<std::pair<int,int>,4>{{{4,5},{5,4},{2,9},{3,6}}}) pairs+=small(h,w);
    for(int n:{2,4,6,18,46,120,400,4096}) {
        auto a=rings(n,0), b=rings(n,1);
        const auto d=expected(n);
        assert(domino_tiling_flip_distance(a,b)==d && domino_tiling_flip_distance(b,a)==d);
        const std::uint64_t cap=n<=46?d:n<=400?37:0;
        if(n==4096) assert(d>std::numeric_limits<std::uint32_t>::max());
        auto c=a; std::uint64_t calls=0;
        const auto plan=for_each_domino_tiling_flip(a,b,[&](DominoTilingFlip f) {
            ++calls; assert(turn(c,f.row,f.col));
        },cap);
        assert(plan && plan->minimum==d && plan->emitted==cap && calls==cap);
        assert(domino_tiling_flip_distance(c,b)==d-cap);
        if(cap==d) assert(c==b);
    }
    std::cout<<pairs<<" independent BFS pairs; large diameter "<<expected(4096)<<"\n";
}
