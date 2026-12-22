#include "../fast/optimization/DominanceDownset.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <vector>
using S=eez::fast::DominanceDownset;
using P=S::Point;
using R=S::Requirement;
using I=S::I;
using W=S::Wide;
constexpr W no=-(W(1)<<120);
struct Answer {W weight;std::vector<int> ids;};

static std::optional<Answer> exhaustive(const std::vector<P>& p){
    const std::size_t n=p.size();
    W best=no;
    unsigned least=0;
    for(unsigned mask=0;mask<(1u<<n);mask++){
        bool ok=true;
        W cost=0;
        for(std::size_t i=0;i<n;i++){
            const bool in=mask>>i&1;
            if((p[i].rule==R::include&&!in)||(p[i].rule==R::exclude&&in)){ok=false;break;}
            if(in){
                cost+=p[i].weight;
                for(std::size_t j=0;j<n;j++)
                    if(p[j].x<=p[i].x&&p[j].y<=p[i].y&&!(mask>>j&1)){ok=false;break;}
            }
            if(!ok)break;
        }
        if(ok){
            if(cost>best){best=cost;least=mask;}
            else if(cost==best)least&=mask;
        }
    }
    if(best==no)return std::nullopt;
    Answer out{best,{}};
    for(std::size_t i=0;i<n;i++)if(least>>i&1)out.ids.push_back(int(i));
    return out;
}

static std::optional<Answer> dense(const std::vector<P>& p){
    std::vector<I> x,y;
    for(auto a:p){x.push_back(a.x);y.push_back(a.y);}
    for(auto* a:{&x,&y}){
        std::sort(a->begin(),a->end());
        a->erase(std::unique(a->begin(),a->end()),a->end());
    }
    const auto m=x.size(),n=y.size()+1;
    std::vector<std::vector<W>> rows(m,std::vector<W>(n));
    std::vector<std::size_t> lo(m),hi(m,n-1);
    std::vector<std::size_t> loc_x,loc_y;
    for(auto a:p){
        const std::size_t i=std::lower_bound(x.begin(),x.end(),a.x)-x.begin();
        const std::size_t j=1+(std::lower_bound(y.begin(),y.end(),a.y)-y.begin());
        rows[i][j]+=a.weight;
        if(a.rule==R::include)lo[i]=std::max(lo[i],j);
        if(a.rule==R::exclude)hi[i]=std::min(hi[i],j-1);
        loc_x.push_back(i);loc_y.push_back(j);
    }
    std::vector<W> last(n);
    std::vector<std::vector<std::size_t>> witness(m,std::vector<std::size_t>(n));
    for(std::size_t i=0;i<m;i++){
        W cnt=0;
        for(std::size_t j=0;j<n;j++){
            cnt+=rows[i][j];
            if(j<lo[i]||hi[i]<j||last[j]==no)rows[i][j]=no;
            else rows[i][j]=cnt+last[j];
        }
        W best=no;
        std::size_t arg=n;
        for(std::size_t j=n;j--;){
            if(rows[i][j]>=best&&rows[i][j]!=no){best=rows[i][j];arg=j;}
            witness[i][j]=arg;last[j]=best;
        }
    }
    if(last[0]==no)return std::nullopt;
    Answer out{last[0],{}};
    std::vector<std::size_t> cut(m);
    std::size_t t=0;
    for(std::size_t i=m;i--;){t=witness[i][t];cut[i]=t;}
    for(std::size_t i=0;i<p.size();i++)if(loc_y[i]<=cut[loc_x[i]])out.ids.push_back(int(i));
    return out;
}
static void verify(const std::vector<P>& p,const S::Result& r){
    std::vector<bool> inside(p.size());
    W sum=0;
    for(int i:r.included){assert(!inside[i]);inside[i]=true;sum+=p[i].weight;}
    assert(std::is_sorted(r.included.begin(),r.included.end()));
    assert(sum==r.weight);
    for(std::size_t i=1;i<r.staircase.size();i++){
        assert(r.staircase[i-1].x<r.staircase[i].x);
        assert(r.staircase[i-1].max_y>=r.staircase[i].max_y);
    }
    for(std::size_t i=0;i<p.size();i++){
        auto where=std::lower_bound(r.staircase.begin(),r.staircase.end(),p[i].x,
                                     [](const auto& s,I x){return s.x<x;});
        assert(where!=r.staircase.end()&&where->x==p[i].x);
        assert(inside[i]==(where->max_y&&p[i].y<=*where->max_y));
        if(p[i].rule==R::include)assert(inside[i]);
        if(p[i].rule==R::exclude)assert(!inside[i]);
    }
}
static void check(const std::vector<P>& p,bool brute){
    auto a=S::solve(p);
    auto b=dense(p);
    assert(bool(a)==bool(b));
    if(a){
        verify(p,*a);
        assert(a->weight==b->weight&&a->included==b->ids);
    }
    if(brute){
        auto c=exhaustive(p);
        assert(bool(a)==bool(c));
        if(a)assert(a->weight==c->weight&&a->included==c->ids);
    }
}

int main(){
    constexpr I L=std::numeric_limits<I>::min(),H=std::numeric_limits<I>::max();
    check({},true);
    check({{L,H,L,R::include},{H,L,H,R::free},{H,H,H,R::exclude},{L,L,L,R::include}},true);
    check({{L,H,0,R::include},{L,H,1,R::exclude}},true);
    check({{H,H,0,R::include},{L,L,0,R::exclude}},true);
    check({{L,L,L},{L,L,H},{H,L,H},{H,H,H},{H,H,H}},true);
    std::mt19937_64 gen(89015322);
    for(int z=0;z<12500;z++){
        const int n=z<2500?int(gen()%13):int(gen()%101);
        std::vector<P> p;
        for(int i=0;i<n;i++){
            const I x=z%5?I(gen()%99)-49:I(gen()%5)-2;
            const I y=z%6?I(gen()%71)-35:I(gen()%5)-2;
            R rule=R::free;
            if(z%3==1&&gen()%5==0)rule=x+y<=0?R::include:R::exclude;
            if(z%3==2&&gen()%5==0)rule=gen()%2?R::include:R::exclude;
            const I w=z%11==0?(gen()%2?L:H):I(gen()%17)-8;
            p.push_back({x,y,w,rule});
        }
        check(p,z<2500);
    }
    {
        constexpr int n=160000;
        std::vector<P> p;
        W want=0;
        for(int i=0;i<n;i++){
            const I w=i%19-8;
            p.push_back({i,n-i,w});
            if(w>0)want+=w;
        }
        auto out=S::solve(p);
        assert(out&&out->weight==want);
        verify(p,*out);
        for(int i:out->included)assert(p[i].weight>0);
    }
    bool invalid=false;
    try {S::solve(std::vector<P>{{0,0,0,static_cast<R>(99)}});}
    catch(const std::invalid_argument&){invalid=true;}
    assert(invalid);
    std::cout<<"12,505 independent downsets, including 2,505 exhaustive; 160k staircase verified\n";
}
