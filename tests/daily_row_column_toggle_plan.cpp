#include "../daily/algorithm/RowColumnTogglePlan.hpp"
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>

using RC = eez::daily::RowColumnTogglePlan;
using I = std::size_t;
using U = std::uint64_t;
using Key = std::pair<U,I>;

static int mask_at(int p, int i) { return (p >> i) & 1; }
static RC::Board board(int h, int w, int bits) {
    RC::Board b(h, std::string(w,'0'));
    for (int i=0; i<h; ++i) for (int j=0; j<w; ++j)
        b[i][j] += static_cast<char>(mask_at(bits,i*w+j));
    return b;
}
static std::vector<Key> shortest(int h,int w,const std::vector<U>& price) {
    // Independent Dijkstra on entire boards, not row/column assignments.
    std::vector<int> move(h+w);
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        move[y] |= 1<<(y*w+x); move[h+x] |= 1<<(y*w+x);
    }
    const int n=1<<(h*w);
    const Key inf={~U{},0};
    std::vector<Key> d(n,inf); d[0]={0,0};
    using Item=std::pair<Key,int>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
    q.push({d[0],0});
    while(!q.empty()){
        auto [a,v]=q.top();q.pop(); if(a!=d[v])continue;
        for(int t=0;t<h+w;++t){
            int u=v^move[t];
            Key b{a.first+price[t],a.second+1};
            if(b<d[u]){d[u]=b;q.push({b,u});}
        }
    }
    return d;
}
static void actual(const RC::Plan& plan,const std::vector<U>& rc,const std::vector<U>& cc){
    U cost=0; I count=0;
    for(I i=0;i<rc.size();++i) if(plan.rows[i]) {cost+=rc[i];++count;}
    for(I j=0;j<cc.size();++j) if(plan.cols[j]) {cost+=cc[j];++count;}
    assert(cost==plan.cost&&count==plan.moves);
}
static void exhaustive_dense(std::uint64_t& pairs){
    for(auto [h,w]: std::vector<std::pair<int,int>>{{1,1},{1,3},{2,2},{2,3},{3,3}}){
        const int n=1<<(h*w);
        for(int schedule=0;schedule<3;++schedule){
            std::vector<U> prices(h+w,1);
            for(int k=0;k<h+w;++k)if(schedule)prices[k]=schedule==1?U((k*2+1)%4):0;
            auto rc=std::vector<U>(prices.begin(),prices.begin()+h);
            auto cc=std::vector<U>(prices.begin()+h,prices.end());
            auto d=shortest(h,w,prices);
            for(int v=0;v<n;++v)for(int u=0;u<n;++u){
                auto p=board(h,w,v), t=board(h,w,u);
                auto a=RC::solve(p,t,rc,cc);
                assert(bool(a)==(d[v^u].first!=~U{}));
                if(a){
                    assert((Key{a->cost,a->moves}==d[v^u]));
                    assert(a->apply_to(p)==t); actual(*a,rc,cc);
                }
                ++pairs;
            }
        }
    }
}
static void exhaustive_missing(std::uint64_t& cases){
    const int h=3,w=3;
    for(int code=0;code<19683;++code){ // absent / unchanged / toggled, independently per cell
        int t=code;
        std::vector<RC::Cell> cells;
        for(int k=0;k<9;++k){
            const int v=t%3; t/=3;
            bool b=((code/3+k*31)%7)<3;
            if(v)cells.push_back({I(k/3),I(k%3),b,static_cast<bool>(b^(v==2))});
        }
        for(int profile=0;profile<3;++profile){
            std::vector<U> rc(h),cc(w);
            for(int i=0;i<h;++i)rc[i]=profile==0?1:U((code+i*7)%5)*(profile==1);
            for(int j=0;j<w;++j)cc[j]=profile==0?1:U((code/3+j*3)%4)*(profile==1);
            std::optional<Key> best;
            for(int bits=0;bits<(1<<(h+w));++bits){
                bool ok=true;
                for(auto c:cells)if((c.before^mask_at(bits,int(c.row))^mask_at(bits,h+int(c.col)))!=c.after){ok=false;break;}
                if(!ok)continue;
                Key s{};
                for(int i=0;i<h+w;++i)if(mask_at(bits,i)){s.first+=(i<h?rc[i]:cc[i-h]);++s.second;}
                if(!best||s<*best)best=s;
            }
            auto a=RC::solve_observed(h,w,cells,rc,cc);
            assert(bool(a)==bool(best));
            if(a){
                assert((Key{a->cost,a->moves}==*best));
                for(auto c:cells)assert(a->after(c.row,c.col,c.before)==c.after);
                actual(*a,rc,cc);
            }
            ++cases;
        }
    }
}
template<class E, class F> static void exception(F f){
    bool got=false;try{f();}catch(const E&){got=true;}assert(got);
}
int main(){
    std::uint64_t pairs=0,cases=0;
    exhaustive_dense(pairs);exhaustive_missing(cases);
    assert(RC::solve({},{})->moves==0);
    assert(RC::solve({"",""},{"",""})->moves==0);
    assert(!RC::solve({"00"},{"0"}));
    assert(!RC::solve({"00","00"},{"00","01"}));
    exception<std::invalid_argument>([]{RC::solve({"2"},{""});});
    exception<std::invalid_argument>([]{RC::solve({"0",""},{""});});
    exception<std::invalid_argument>([]{RC::solve({"0"},{"0"},std::vector<U>{2,3});});
    exception<std::out_of_range>([]{RC::solve_observed(0,1,std::vector<RC::Cell>{{0,0,0,0}});});
    exception<std::length_error>([]{RC::solve_observed(~I{},1,{});});
    auto empty=RC::solve_observed(0,4,{}); assert(empty&&empty->cols.size()==4&&empty->moves==0);
    for(auto c:std::vector<RC::Cell>{{0,0,0,1},{0,0,1,1},{0,0,1,0}})
        assert(!RC::solve_observed(1,1,std::vector<RC::Cell>{{0,0,0,0},c}));
    assert(RC::solve_observed(1,1,std::vector<RC::Cell>{{0,0,1,0},{0,0,1,0}})->moves==1);
    U mx=~U{};
    const RC::Board z={"00","00"},checker={"10","01"};
    auto a=RC::solve({"00","00"},{"11","00"},std::vector<U>{mx,mx},std::vector<U>{mx,mx});
    assert(a&&a->cost==mx&&a->moves==1);
    assert(RC::solve(z,checker,std::vector<U>{mx,1},std::vector<U>{0,1})->cost==1);
    exception<std::overflow_error>([&]{RC::solve(z,checker,std::vector<U>{mx,mx},std::vector<U>{mx,mx});});
    const std::vector<RC::Cell> costly{{0,0,0,1},{1,1,0,1}};
    exception<std::overflow_error>([&]{RC::solve_observed(2,2,costly,std::vector<U>{mx,mx},std::vector<U>{mx,mx});});
    auto impossible=costly;
    for(auto e:std::vector<RC::Cell>{{2,2,0,1},{2,3,0,0},{3,2,0,0},{3,3,0,0}})
        impossible.push_back(e);
    assert(!RC::solve_observed(4,4,impossible,std::vector<U>(4,mx),std::vector<U>(4,mx)));
    exception<std::invalid_argument>([&]{a->apply_to({"0"});});
    exception<std::invalid_argument>([&]{a->apply_to({"00","9x"});});
    exception<std::out_of_range>([&]{a->after(13,0,true);});
    const I n=200000;
    std::vector<RC::Cell> obs; obs.reserve(2*n-1);
    for(I i=0;i<n;++i){
        obs.push_back({i,i,false,static_cast<bool>(i%2)});
        if(i)obs.push_back({i,i-1,true,static_cast<bool>(!(i%2))});
    }
    auto big=RC::solve_observed(n,n,obs);
    assert(big&&big->cost==n/2&&big->moves==n/2);
    for(auto c:obs)assert(big->after(c.row,c.col,c.before)==c.after);
    std::cout << "weighted whole-board shortest-path pairs " << pairs << "; partial-board subset oracles " << cases
              << "; giant sparse 200000x200000 / observations " << obs.size() << '\n';
}
