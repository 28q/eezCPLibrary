---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DominoTilingFlips.hpp
    title: "\u9577\u65B9\u5F62\u306E\u30C9\u30DF\u30CE\u6577\u304D\u8A70\u3081\u3092\
      \u6700\u77ED\u306E 2\xD72 \u56DE\u8EE2\u3067\u4E00\u81F4\u3055\u305B\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/DominoTilingFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DominoTilingFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Each row uses LR for a horizontal\
    \ domino; U directly above D is a vertical one.\nusing DominoTilingView = std::span<const\
    \ std::string>;\n\ninline bool is_domino_tiling(DominoTilingView board) {\n  \
    \  const std::size_t h = board.size(), w = h ? board.front().size() : 0;\n   \
    \ constexpr auto limit = static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max());\n\
    \    if (h > limit || w > limit) throw std::length_error(\"domino tiling dimensions\"\
    );\n    for (const auto& row : board) if (row.size() != w) return false;\n   \
    \ for (std::size_t i = 0; i < h; ++i)\n        for (std::size_t j = 0; j < w;\
    \ ++j) {\n            switch (board[i][j]) {\n                case 'L': if (j\
    \ + 1 == w || board[i][j+1] != 'R') return false; break;\n                case\
    \ 'R': if (!j || board[i][j-1] != 'L') return false; break;\n                case\
    \ 'U': if (i + 1 == h || board[i+1][j] != 'D') return false; break;\n        \
    \        case 'D': if (!i || board[i-1][j] != 'U') return false; break;\n    \
    \            default: return false;\n            }\n        }\n    return true;\n\
    }\n\nnamespace domino_flips_detail {\ntemplate<class Visit>\nvoid scan(DominoTilingView\
    \ p, DominoTilingView q, Visit visit) {\n    const std::size_t h = p.size(), w\
    \ = h ? p.front().size() : 0;\n    for (std::size_t r = 0; r <= h; ++r) {\n  \
    \      std::int64_t a = (r & 1) ? -1 : 0, b = a; // left edge has no crossed dominoes\n\
    \        visit(r, 0, a, b);\n        for (std::size_t c = 0; c < w; ++c) {\n \
    \           const int sign = ((r+c)&1) ? -1 : 1;\n            const bool crossed_p\
    \ = r < h && p[r][c] == 'D';\n            const bool crossed_q = r < h && q[r][c]\
    \ == 'D';\n            a += sign * (crossed_p ? -3 : 1);\n            b += sign\
    \ * (crossed_q ? -3 : 1);\n            visit(r,c+1,a,b);\n        }\n    }\n}\n\
    } // namespace domino_flips_detail\n\n// Invalid boards or different shapes: nullopt.\
    \ Otherwise all tilings are connected.\ninline std::optional<std::uint64_t> domino_tiling_flip_distance(DominoTilingView\
    \ p, DominoTilingView q) {\n    if (p.size() != q.size() || !is_domino_tiling(p)\
    \ || !is_domino_tiling(q) ||\n        (!p.empty() && p.front().size() != q.front().size()))\
    \ return std::nullopt;\n    std::uint64_t d = 0;\n    domino_flips_detail::scan(p,q,[&](std::size_t,\
    \ std::size_t, std::int64_t a, std::int64_t b) {\n        const auto step = static_cast<std::uint64_t>((a\
    \ > b ? a-b : b-a) / 4);\n        if (step > std::numeric_limits<std::uint64_t>::max()\
    \ - d)\n            throw std::overflow_error(\"domino tiling flip distance\"\
    );\n        d += step;\n    });\n    return d;\n}\n\nstruct DominoTilingFlip {\
    \ std::size_t row, col; }; // top-left cell of a 2 x 2 block, zero-based\nstruct\
    \ DominoTilingFlipRun { std::uint64_t minimum, emitted; };\n\n// Calls emit(move)\
    \ successively on a shortest path, without storing the output.\n// limit=0 still\
    \ returns the exact full distance; inputs are never mutated.\ntemplate<class Emit>\n\
    std::optional<DominoTilingFlipRun> for_each_domino_tiling_flip(\n        DominoTilingView\
    \ p, DominoTilingView q, Emit&& emit,\n        std::uint64_t limit = std::numeric_limits<std::uint64_t>::max())\
    \ {\n    const auto d = domino_tiling_flip_distance(p,q);\n    if (!d) return\
    \ std::nullopt;\n    DominoTilingFlipRun result{*d,0};\n    const auto goal =\
    \ std::min(*d,limit);\n    if (!goal) return result;\n    const std::size_t h\
    \ = p.size(), stride = p.front().size()+1;\n    if ((h+1) > std::numeric_limits<std::size_t>::max()\
    \ / stride)\n        throw std::length_error(\"domino tiling height grid\");\n\
    \    const std::size_t n = (h+1)*stride;\n    std::vector<std::int64_t> a(n),\
    \ b(n);\n    domino_flips_detail::scan(p,q,[&](std::size_t r, std::size_t c, std::int64_t\
    \ x, std::int64_t y) {\n        a[r*stride+c]=x; b[r*stride+c]=y;\n    });\n\n\
    \    // Boundary heights always match, so boundary vertices return before neighbor\
    \ accesses.\n    auto change = [&](std::size_t v) {\n        const auto x = a[v];\n\
    \        if (x > b[v] && x > a[v-1] && x > a[v+1] && x > a[v-stride] && x > a[v+stride])\
    \ return -4;\n        if (x < b[v] && x < a[v-1] && x < a[v+1] && x < a[v-stride]\
    \ && x < a[v+stride]) return 4;\n        return 0;\n    };\n    std::vector<unsigned\
    \ char> queued(n,0);\n    std::vector<std::size_t> todo;\n    auto offer = [&](std::size_t\
    \ v) {\n        if (!queued[v] && change(v)) { todo.push_back(v); queued[v]=1;\
    \ }\n    };\n    for (std::size_t r=1; r<h; ++r)\n        for (std::size_t c=1;\
    \ c+1<stride; ++c) offer(r*stride+c);\n    while (result.emitted < goal) {\n \
    \       if (todo.empty()) throw std::logic_error(\"domino tiling descent invariant\"\
    );\n        const auto v=todo.back(); todo.pop_back(); queued[v]=0;\n        const\
    \ int dx=change(v);\n        if (!dx) continue;  // a neighbor may already have\
    \ flipped\n        a[v] += dx;\n        emit(DominoTilingFlip{v/stride-1,v%stride-1});\n\
    \        ++result.emitted;\n        offer(v-1); offer(v+1); offer(v-stride); offer(v+stride);\n\
    \        // After moving by 4 a strict maximum becomes a strict minimum (or vice\
    \ versa).\n        // v itself cannot continue in the same direction until a neighbor\
    \ changes.\n    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 3\
    \ \"tests/daily_domino_tiling_flips.cpp\"\n#include <array>\n#include <cassert>\n\
    #line 6 \"tests/daily_domino_tiling_flips.cpp\"\n#include <iostream>\n#include\
    \ <map>\n#include <queue>\n#line 10 \"tests/daily_domino_tiling_flips.cpp\"\n\
    #include <utility>\n#line 12 \"tests/daily_domino_tiling_flips.cpp\"\n\nusing\
    \ Board=std::vector<std::string>;\nusing namespace eez::daily;\n\nstatic bool\
    \ turn(Board& a, std::size_t r, std::size_t c) {\n    assert(r+1<a.size() && c+1<a[r].size());\n\
    \    char &x=a[r][c], &y=a[r][c+1], &z=a[r+1][c], &w=a[r+1][c+1];\n    if(x=='L'&&y=='R'&&z=='L'&&w=='R')\
    \ {x=y='U';z=w='D';return true;}\n    if(x=='U'&&y=='U'&&z=='D'&&w=='D') {x=z='L';y=w='R';return\
    \ true;}\n    return false;\n}\n\nstatic void enumerate(Board& a,std::vector<Board>&\
    \ all) {\n    const int h=static_cast<int>(a.size()),w=static_cast<int>(a[0].size());\n\
    \    int i=0;\n    while(i<h*w && a[i/w][i%w]!='?') ++i;\n    if(i==h*w) {all.push_back(a);return;}\n\
    \    const int r=i/w,c=i%w;\n    if(c+1<w && a[r][c+1]=='?') {\n        a[r][c]='L';\
    \ a[r][c+1]='R'; enumerate(a,all); a[r][c]=a[r][c+1]='?';\n    }\n    if(r+1<h\
    \ && a[r+1][c]=='?') {\n        a[r][c]='U'; a[r+1][c]='D'; enumerate(a,all);\
    \ a[r][c]=a[r+1][c]='?';\n    }\n}\n\nstatic std::size_t small(int h,int w) {\n\
    \    Board blank(h,std::string(w,'?')); std::vector<Board> states;\n    enumerate(blank,states);\n\
    \    std::map<Board,int> ids;\n    for(int i=0;i<static_cast<int>(states.size());++i)\
    \ {\n        assert(is_domino_tiling(states[i]));\n        assert(ids.emplace(states[i],i).second);\n\
    \    }\n    std::vector<std::vector<int>> adj(states.size());\n    for(int i=0;i<static_cast<int>(states.size());++i)\
    \ {\n        for(int r=0;r+1<h;++r) for(int c=0;c+1<w;++c) {\n            auto\
    \ nxt=states[i]; if(turn(nxt,r,c)) adj[i].push_back(ids.at(nxt));\n        }\n\
    \    }\n    for(int i=0;i<static_cast<int>(states.size());++i) {\n        std::queue<int>\
    \ qu; qu.push(i);\n        std::vector<int> dist(states.size(),-1); dist[i]=0;\n\
    \        while(!qu.empty()) {\n            const int x=qu.front(); qu.pop();\n\
    \            for(int y:adj[x]) if(dist[y]==-1) {dist[y]=dist[x]+1; qu.push(y);}\n\
    \        }\n        for(int j=0;j<static_cast<int>(states.size());++j) {\n   \
    \         assert(dist[j]>=0);\n            const auto d=static_cast<std::uint64_t>(dist[j]);\n\
    \            assert(domino_tiling_flip_distance(states[i],states[j])==d);\n  \
    \          auto cur=states[i]; std::uint64_t calls=0;\n            auto full=for_each_domino_tiling_flip(states[i],states[j],[&](DominoTilingFlip\
    \ f) {\n                ++calls; assert(turn(cur,f.row,f.col));\n            });\n\
    \            assert(full && full->minimum==d && full->emitted==d && calls==d &&\
    \ cur==states[j]);\n            if((i*41+j)%31==0) {\n                const auto\
    \ cap=d/2; calls=0; cur=states[i];\n                auto part=for_each_domino_tiling_flip(states[i],states[j],[&](DominoTilingFlip\
    \ f) {\n                    ++calls; assert(turn(cur,f.row,f.col));\n        \
    \        },cap);\n                assert(part && part->minimum==d && part->emitted==cap\
    \ && calls==cap);\n                // Independent BFS from start gives this distance\
    \ only for a genuine shortest prefix.\n                assert(dist[ids.at(cur)]==static_cast<int>(cap));\n\
    \            }\n        }\n    }\n    return states.size()*states.size();\n}\n\
    \n// Concentric alternating matchings of each even perimeter. Their heights differ\n\
    // by one unit of flip distance at every point strictly inside each ring.\nstatic\
    \ Board rings(int n, int phase) {\n    Board a(n,std::string(n,'?'));\n    for(int\
    \ l=0;l<n/2;++l) {\n        int hi=n-l-1;\n        std::vector<std::pair<int,int>>\
    \ path;\n        for(int c=l;c<=hi;++c) path.emplace_back(l,c);\n        for(int\
    \ r=l+1;r<=hi;++r) path.emplace_back(r,hi);\n        for(int c=hi-1;c>=l;--c)\
    \ path.emplace_back(hi,c);\n        for(int r=hi-1;r>l;--r) path.emplace_back(r,l);\n\
    \        for(std::size_t k=phase;k<path.size();k+=2) {\n            auto [r,c]=path[k];\
    \ auto [u,v]=path[(k+1)%path.size()];\n            if(r==u) {a[r][std::min(c,v)]='L';a[r][std::max(c,v)]='R';}\n\
    \            else {a[std::min(r,u)][c]='U';a[std::max(r,u)][c]='D';}\n       \
    \ }\n    }\n    return a;\n}\nstatic std::uint64_t expected(int n) {\n    std::uint64_t\
    \ d=0;\n    for(std::uint64_t side=n-1; side>0; side-=2) {\n        d+=side*side;\
    \ if(side==1) break;\n    }\n    return d;\n}\n\nint main() {\n    auto reject=[](const\
    \ Board& a,const Board& b) {\n        bool called=false; assert(!domino_tiling_flip_distance(a,b));\n\
    \        assert(!for_each_domino_tiling_flip(a,b,[&](auto){called=true;})); assert(!called);\n\
    \    };\n    for(const Board& bad: std::vector<Board>{{\"L\"},{\"RL\"},{\"UD\"\
    },{\"U\",\"U\"},{\"DD\",\"UU\"},\n            {\"LR\",\"L\"},{\"L#\"},{\".\"},{\"\
    UR\",\"DL\"},{\"LUR\",\"DDD\"},{\"lr\"}}) {\n        assert(!is_domino_tiling(bad));\
    \ reject(bad,bad);\n    }\n    reject({},Board(1)); reject({\"LR\"},{\"U\",\"\
    D\"}); reject({\"LR\"},{\"LRLR\"});\n    assert(is_domino_tiling({}) && is_domino_tiling(Board(3)));\n\
    \    assert(domino_tiling_flip_distance({}, {})==0);\n    assert(domino_tiling_flip_distance(Board(3),Board(3))==0);\n\
    \n    // Exhaust even malformed inputs: all labellings over LRUD# on a 2x3 rectangle.\n\
    \    Board g(2,std::string(3,'?'));\n    std::vector<Board> all; enumerate(g,all);\n\
    \    constexpr char letters[]=\"LRUD#\";\n    for(int word=0;word<15625;++word)\
    \ {\n        int x=word;\n        for(auto& row:g) for(auto& ch:row) {ch=letters[x%5];\
    \ x/=5;}\n        const bool truth=std::find(all.begin(),all.end(),g)!=all.end();\n\
    \        assert(is_domino_tiling(g)==truth);\n        if(!truth) reject(g,g);\n\
    \    }\n    std::size_t pairs=0;\n    for(int h=1;h<=4;++h) for(int w=1;w<=4;++w)\
    \ pairs+=small(h,w);\n    for(auto [h,w]:std::array<std::pair<int,int>,4>{{{4,5},{5,4},{2,9},{3,6}}})\
    \ pairs+=small(h,w);\n    for(int n:{2,4,6,18,46,120,400,4096}) {\n        auto\
    \ a=rings(n,0), b=rings(n,1);\n        const auto d=expected(n);\n        assert(domino_tiling_flip_distance(a,b)==d\
    \ && domino_tiling_flip_distance(b,a)==d);\n        const std::uint64_t cap=n<=46?d:n<=400?37:0;\n\
    \        if(n==4096) assert(d>std::numeric_limits<std::uint32_t>::max());\n  \
    \      auto c=a; std::uint64_t calls=0;\n        const auto plan=for_each_domino_tiling_flip(a,b,[&](DominoTilingFlip\
    \ f) {\n            ++calls; assert(turn(c,f.row,f.col));\n        },cap);\n \
    \       assert(plan && plan->minimum==d && plan->emitted==cap && calls==cap);\n\
    \        assert(domino_tiling_flip_distance(c,b)==d-cap);\n        if(cap==d)\
    \ assert(c==b);\n    }\n    std::cout<<pairs<<\" independent BFS pairs; large\
    \ diameter \"<<expected(4096)<<\"\\n\";\n}\n"
  code: "#include \"../daily/algorithm/DominoTilingFlips.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <map>\n#include <queue>\n#include <string>\n#include <utility>\n#include\
    \ <vector>\n\nusing Board=std::vector<std::string>;\nusing namespace eez::daily;\n\
    \nstatic bool turn(Board& a, std::size_t r, std::size_t c) {\n    assert(r+1<a.size()\
    \ && c+1<a[r].size());\n    char &x=a[r][c], &y=a[r][c+1], &z=a[r+1][c], &w=a[r+1][c+1];\n\
    \    if(x=='L'&&y=='R'&&z=='L'&&w=='R') {x=y='U';z=w='D';return true;}\n    if(x=='U'&&y=='U'&&z=='D'&&w=='D')\
    \ {x=z='L';y=w='R';return true;}\n    return false;\n}\n\nstatic void enumerate(Board&\
    \ a,std::vector<Board>& all) {\n    const int h=static_cast<int>(a.size()),w=static_cast<int>(a[0].size());\n\
    \    int i=0;\n    while(i<h*w && a[i/w][i%w]!='?') ++i;\n    if(i==h*w) {all.push_back(a);return;}\n\
    \    const int r=i/w,c=i%w;\n    if(c+1<w && a[r][c+1]=='?') {\n        a[r][c]='L';\
    \ a[r][c+1]='R'; enumerate(a,all); a[r][c]=a[r][c+1]='?';\n    }\n    if(r+1<h\
    \ && a[r+1][c]=='?') {\n        a[r][c]='U'; a[r+1][c]='D'; enumerate(a,all);\
    \ a[r][c]=a[r+1][c]='?';\n    }\n}\n\nstatic std::size_t small(int h,int w) {\n\
    \    Board blank(h,std::string(w,'?')); std::vector<Board> states;\n    enumerate(blank,states);\n\
    \    std::map<Board,int> ids;\n    for(int i=0;i<static_cast<int>(states.size());++i)\
    \ {\n        assert(is_domino_tiling(states[i]));\n        assert(ids.emplace(states[i],i).second);\n\
    \    }\n    std::vector<std::vector<int>> adj(states.size());\n    for(int i=0;i<static_cast<int>(states.size());++i)\
    \ {\n        for(int r=0;r+1<h;++r) for(int c=0;c+1<w;++c) {\n            auto\
    \ nxt=states[i]; if(turn(nxt,r,c)) adj[i].push_back(ids.at(nxt));\n        }\n\
    \    }\n    for(int i=0;i<static_cast<int>(states.size());++i) {\n        std::queue<int>\
    \ qu; qu.push(i);\n        std::vector<int> dist(states.size(),-1); dist[i]=0;\n\
    \        while(!qu.empty()) {\n            const int x=qu.front(); qu.pop();\n\
    \            for(int y:adj[x]) if(dist[y]==-1) {dist[y]=dist[x]+1; qu.push(y);}\n\
    \        }\n        for(int j=0;j<static_cast<int>(states.size());++j) {\n   \
    \         assert(dist[j]>=0);\n            const auto d=static_cast<std::uint64_t>(dist[j]);\n\
    \            assert(domino_tiling_flip_distance(states[i],states[j])==d);\n  \
    \          auto cur=states[i]; std::uint64_t calls=0;\n            auto full=for_each_domino_tiling_flip(states[i],states[j],[&](DominoTilingFlip\
    \ f) {\n                ++calls; assert(turn(cur,f.row,f.col));\n            });\n\
    \            assert(full && full->minimum==d && full->emitted==d && calls==d &&\
    \ cur==states[j]);\n            if((i*41+j)%31==0) {\n                const auto\
    \ cap=d/2; calls=0; cur=states[i];\n                auto part=for_each_domino_tiling_flip(states[i],states[j],[&](DominoTilingFlip\
    \ f) {\n                    ++calls; assert(turn(cur,f.row,f.col));\n        \
    \        },cap);\n                assert(part && part->minimum==d && part->emitted==cap\
    \ && calls==cap);\n                // Independent BFS from start gives this distance\
    \ only for a genuine shortest prefix.\n                assert(dist[ids.at(cur)]==static_cast<int>(cap));\n\
    \            }\n        }\n    }\n    return states.size()*states.size();\n}\n\
    \n// Concentric alternating matchings of each even perimeter. Their heights differ\n\
    // by one unit of flip distance at every point strictly inside each ring.\nstatic\
    \ Board rings(int n, int phase) {\n    Board a(n,std::string(n,'?'));\n    for(int\
    \ l=0;l<n/2;++l) {\n        int hi=n-l-1;\n        std::vector<std::pair<int,int>>\
    \ path;\n        for(int c=l;c<=hi;++c) path.emplace_back(l,c);\n        for(int\
    \ r=l+1;r<=hi;++r) path.emplace_back(r,hi);\n        for(int c=hi-1;c>=l;--c)\
    \ path.emplace_back(hi,c);\n        for(int r=hi-1;r>l;--r) path.emplace_back(r,l);\n\
    \        for(std::size_t k=phase;k<path.size();k+=2) {\n            auto [r,c]=path[k];\
    \ auto [u,v]=path[(k+1)%path.size()];\n            if(r==u) {a[r][std::min(c,v)]='L';a[r][std::max(c,v)]='R';}\n\
    \            else {a[std::min(r,u)][c]='U';a[std::max(r,u)][c]='D';}\n       \
    \ }\n    }\n    return a;\n}\nstatic std::uint64_t expected(int n) {\n    std::uint64_t\
    \ d=0;\n    for(std::uint64_t side=n-1; side>0; side-=2) {\n        d+=side*side;\
    \ if(side==1) break;\n    }\n    return d;\n}\n\nint main() {\n    auto reject=[](const\
    \ Board& a,const Board& b) {\n        bool called=false; assert(!domino_tiling_flip_distance(a,b));\n\
    \        assert(!for_each_domino_tiling_flip(a,b,[&](auto){called=true;})); assert(!called);\n\
    \    };\n    for(const Board& bad: std::vector<Board>{{\"L\"},{\"RL\"},{\"UD\"\
    },{\"U\",\"U\"},{\"DD\",\"UU\"},\n            {\"LR\",\"L\"},{\"L#\"},{\".\"},{\"\
    UR\",\"DL\"},{\"LUR\",\"DDD\"},{\"lr\"}}) {\n        assert(!is_domino_tiling(bad));\
    \ reject(bad,bad);\n    }\n    reject({},Board(1)); reject({\"LR\"},{\"U\",\"\
    D\"}); reject({\"LR\"},{\"LRLR\"});\n    assert(is_domino_tiling({}) && is_domino_tiling(Board(3)));\n\
    \    assert(domino_tiling_flip_distance({}, {})==0);\n    assert(domino_tiling_flip_distance(Board(3),Board(3))==0);\n\
    \n    // Exhaust even malformed inputs: all labellings over LRUD# on a 2x3 rectangle.\n\
    \    Board g(2,std::string(3,'?'));\n    std::vector<Board> all; enumerate(g,all);\n\
    \    constexpr char letters[]=\"LRUD#\";\n    for(int word=0;word<15625;++word)\
    \ {\n        int x=word;\n        for(auto& row:g) for(auto& ch:row) {ch=letters[x%5];\
    \ x/=5;}\n        const bool truth=std::find(all.begin(),all.end(),g)!=all.end();\n\
    \        assert(is_domino_tiling(g)==truth);\n        if(!truth) reject(g,g);\n\
    \    }\n    std::size_t pairs=0;\n    for(int h=1;h<=4;++h) for(int w=1;w<=4;++w)\
    \ pairs+=small(h,w);\n    for(auto [h,w]:std::array<std::pair<int,int>,4>{{{4,5},{5,4},{2,9},{3,6}}})\
    \ pairs+=small(h,w);\n    for(int n:{2,4,6,18,46,120,400,4096}) {\n        auto\
    \ a=rings(n,0), b=rings(n,1);\n        const auto d=expected(n);\n        assert(domino_tiling_flip_distance(a,b)==d\
    \ && domino_tiling_flip_distance(b,a)==d);\n        const std::uint64_t cap=n<=46?d:n<=400?37:0;\n\
    \        if(n==4096) assert(d>std::numeric_limits<std::uint32_t>::max());\n  \
    \      auto c=a; std::uint64_t calls=0;\n        const auto plan=for_each_domino_tiling_flip(a,b,[&](DominoTilingFlip\
    \ f) {\n            ++calls; assert(turn(c,f.row,f.col));\n        },cap);\n \
    \       assert(plan && plan->minimum==d && plan->emitted==cap && calls==cap);\n\
    \        assert(domino_tiling_flip_distance(c,b)==d-cap);\n        if(cap==d)\
    \ assert(c==b);\n    }\n    std::cout<<pairs<<\" independent BFS pairs; large\
    \ diameter \"<<expected(4096)<<\"\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DominoTilingFlips.hpp
  isVerificationFile: false
  path: tests/daily_domino_tiling_flips.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:23:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_domino_tiling_flips.cpp
layout: document
redirect_from:
- /library/tests/daily_domino_tiling_flips.cpp
- /library/tests/daily_domino_tiling_flips.cpp.html
title: tests/daily_domino_tiling_flips.cpp
---
