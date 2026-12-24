#include "../daily/algorithm/RowColumnSwapDistance.hpp"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

using D=eez::daily::RowColumnSwapDistance;
using Grid=std::vector<std::string>;
static std::size_t pairs=0;
static Grid word(int h,int w,int base,int x){
    Grid g(h,std::string(w,'a'));
    for(auto& row:g) for(auto& c:row){c=static_cast<char>('a'+x%base);x/=base;}
    return g;
}
static std::map<Grid,int> bfs(const Grid& start){
    std::map<Grid,int> d{{start,0}};std::queue<Grid> queue;queue.push(start);
    const int h=static_cast<int>(start.size()),w=static_cast<int>(start[0].size());
    while(!queue.empty()){
        auto g=queue.front();queue.pop();
        const int v=d.find(g)->second;
        auto add=[&](const Grid& a){if(d.emplace(a,v+1).second)queue.push(a);};
        for(int i=1;i<h;++i){std::swap(g[i-1],g[i]);add(g);std::swap(g[i-1],g[i]);}
        for(int j=1;j<w;++j){
            for(auto& row:g)std::swap(row[j-1],row[j]);
            add(g);for(auto& row:g)std::swap(row[j-1],row[j]);
        }
    }
    return d;
}
static void replay(const Grid& p,const Grid& q,const D::Plan& plan){
    auto grid=p;std::size_t steps=0;
    plan.for_each_swap([&](D::Axis a,int i){
        if(a==D::Axis::row)std::swap(grid.at(i),grid.at(i+1));
        else for(auto& s:grid)std::swap(s.at(i),s.at(i+1));
        ++steps;
    });
    assert(grid==q && steps==plan.count);
}
static void check(int h,int w,int base){
    int total=1;for(int i=0;i<h*w;++i)total*=base;
    for(int id=0;id<total;++id){
        const auto p=word(h,w,base,id);const auto d=bfs(p);
        for(int j=0;j<total;++j){
            const auto q=word(h,w,base,j);
            const auto r=D::solve(p,q); const auto it=d.find(q);
            if(it==d.end())assert(r.state==D::State::impossible && !r.best);
            else{
                assert(r.state==D::State::optimal && r.best && r.best->count==static_cast<unsigned>(it->second));
                replay(p,q,*r.best);
            }
            ++pairs;
        }
    }
}

int main(){
    check(1,4,2);check(4,1,2);check(2,2,3);check(2,3,2);check(3,2,2);check(3,3,2);
    Grid p{"abc","cba"},q{"cba","abc"};
    const auto cap=D::solve(p,q,1);
    assert(cap.state==D::State::unknown && cap.examined==1 && cap.best->count==3);
    assert(D::solve(p,q).best->count==1);replay(p,q,*cap.best);
    using Clock=std::chrono::steady_clock;
    const auto past=Clock::time_point::min(),future=Clock::time_point::max();
    auto expired=D::solve_until(p,q,past);
    assert(expired.state==D::State::unknown && !expired.best && expired.examined==0);
    auto match=D::solve_until(p,p,past);
    assert(match.state==D::State::optimal && match.best->count==0 && match.examined==0);
    auto later=D::solve_until(p,q,future);
    assert(later.state==D::State::optimal && later.best->count==1 && later.examined==2);
    auto capped=D::solve_until(p,q,future,1);
    assert(capped.state==cap.state && capped.examined==cap.examined && capped.best->count==cap.best->count);
    auto zero=D::solve(p,q,0);assert(zero.state==D::State::unknown && !zero.best);
    Grid x{"aaaa","bbbb","aaaa"},y{"aaaa","aaaa","bbbb"}; // initial labels not sorted
    auto dupe=D::solve(x,y,3);
    assert(dupe.state==D::State::optimal && dupe.examined==3 && dupe.best->count==1);
    assert(D::solve(x,y,2).state==D::State::unknown);
    assert(D::solve(Grid{},Grid{}).best->count==0);
    assert(D::solve(Grid{"",""},Grid{"",""}).best->count==0);
    assert(D::solve(Grid{""},Grid{}).state==D::State::impossible);
    bool bad=false;
    try{(void)D::solve(Grid{"a","bb"},Grid{"a","bb"});}
    catch(const std::invalid_argument&){bad=true;}
    assert(bad);
    Grid large(9,std::string(9,'a')), other=large;other[4][0]='b';
    assert(D::solve(large,other).state==D::State::unknown);
    assert(D::solve(large,large,0).best->count==0);
    // A long axis is not enumerated; row swap plus a reverse order of distinct columns.
    const int n=20000;
    std::vector<std::vector<int>> a(2,std::vector<int>(n)), b=a;
    for(int i=0;i<2;++i) for(int j=0;j<n;++j)a[i][j]=i*n+j;
    for(int i=0;i<2;++i) for(int j=0;j<n;++j)b[i][j]=a[1-i][n-1-j];
    auto r=D::solve(a,b);
    assert(r.state==D::State::optimal && r.examined==2 &&
           r.best->count==1+std::uint64_t(n)*(n-1)/2);
    for(int i=0;i<2;++i) for(int j=0;j<n;++j)
        assert(a[r.best->row_order[i]][r.best->column_order[j]]==b[i][j]);
    std::cout<<pairs<<" exhaustive source/target pairs, independent grid BFS\n";
}
