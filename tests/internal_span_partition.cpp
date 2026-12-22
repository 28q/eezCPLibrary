#include "../fast/dp/InternalSpanPartition.hpp"
#include <cassert>
#include <random>

using Plan=eez::fast::InternalSpanPartition;
using Wide=Plan::Wide;
using I=std::int64_t;
using Sp=Plan::Span;

static Wide score(const std::vector<I>& fee,const std::vector<Sp>& spans,
                  const std::vector<int>& cuts) {
    Wide sum=0;
    for(std::size_t t=1;t<cuts.size();++t) {
        int l=cuts[t-1], r=cuts[t];
        sum+=fee[l];
        for(auto e:spans) if(l<=e.first && e.last<r) sum+=e.weight;
    }
    return sum;
}
static void run(const std::vector<I>& fee,const std::vector<Sp>& rows,int l,int u,int k) {
    const int n=int(fee.size());
    std::optional<Wide> expected;
    for(int mask=0;mask<(1<<std::max(0,n-1));++mask) {
        std::vector<int> cuts{0};
        for(int j=1;j<n;++j) if(mask&(1<<(j-1))) cuts.push_back(j);
        if(n) cuts.push_back(n);
        if(k>=0 && int(cuts.size())!=k+1) continue;
        bool good=true;
        for(std::size_t p=1;p<cuts.size();++p)
            good&=cuts[p]-cuts[p-1]>=l && cuts[p]-cuts[p-1]<=u;
        if(!good) continue;
        const Wide c=score(fee,rows,cuts);
        if(!expected || c<*expected) expected=c;
    }
    Plan plan(fee,rows);
    for(bool witness:{true,false}) {
        auto out=k<0?plan.any_groups(l,u,witness):plan.exact_groups(k,l,u,witness);
        assert(bool(out)==bool(expected));
        if(!out) continue;
        assert(out->cost==*expected);
        if(!witness) { assert(out->cuts.empty()); continue; }
        assert(out->cuts.front()==0 && out->cuts.back()==n);
        if(k>=0) assert(int(out->cuts.size())==k+1);
        for(std::size_t p=1;p<out->cuts.size();++p)
            assert(out->cuts[p]-out->cuts[p-1]>=l && out->cuts[p]-out->cuts[p-1]<=u);
        assert(score(fee,rows,out->cuts)==out->cost);
    }
}
// Larger sparse inputs select the tree, including the 128-bit path. Build the
// interval-cost table directly from records and use an unrelated dense DP.
static void sparse_tree(std::mt19937& rng,bool wide) {
    const int n=181, lo=3, hi=n;
    constexpr Wide inf=Wide(1)<<120;
    std::vector<I> fee(n);
    for(auto& v:fee) v=int(rng()%17)-8;
    if(wide) { fee[0]=INT64_MAX; fee[1]=INT64_MIN; }
    std::vector<Sp> spans;
    for(int j=0;j<2*n;++j) {
        int a=int(rng()%n), b=int(rng()%n);
        if(a>b) std::swap(a,b);
        spans.push_back({a,b,int(rng()%21)-10});
    }
    if(wide) spans.push_back({0,1,INT64_MIN});
    std::vector<std::vector<Wide>> w(n,std::vector<Wide>(n+1));
    for(int l=0;l<n;++l) {
        for(auto e:spans) if(l<=e.first) w[l][e.last+1]+=e.weight;
        w[l][l]=fee[l];
        for(int r=l+1;r<=n;++r) w[l][r]+=w[l][r-1];
    }
    Plan plan(fee,spans);
    for(int k:{-1,2,5}) {
        std::vector<Wide> old(n+1,inf), next(n+1,inf);
        old[0]=0;
        for(int t=0;t<(k<0?1:k);++t) {
            next[0]=k<0?0:inf;
            for(int r=1;r<=n;++r) {
                next[r]=inf;
                for(int l=std::max(0,r-hi);l<=r-lo;++l) {
                    Wide base=(k<0?next:old)[l];
                    if(base!=inf) next[r]=std::min(next[r],base+w[l][r]);
                }
            }
            next.swap(old);
        }
        auto ans=k<0?plan.any_groups(lo,hi):plan.exact_groups(k,lo,hi);
        assert(ans && ans->cost==old[n] && score(fee,spans,ans->cuts)==ans->cost);
    }
}
int main() {
    for(int n=0;n<=9;++n) for(int k=-1;k<=n+1;++k)
        for(int lo=1;lo<=5;++lo) for(int hi=lo;hi<=7;++hi)
            run(std::vector<I>(n),{},lo,hi,k);
    std::mt19937 rng(374806);
    for(int i=0;i<50;++i) sparse_tree(rng,i%2);
    for(int t=0;t<3400;++t) {
        int n=1+int(rng()%10), m=int(rng()%(3*n+1)), lo=1+int(rng()%4);
        std::vector<I> fee(n);
        for(auto& x:fee) x=int(rng()%13)-6;
        std::vector<Sp> spans;
        for(int i=0;i<m;++i) {
            int a=int(rng()%n), b=int(rng()%n);
            if(a>b) std::swap(a,b);
            spans.push_back({a,b,int(rng()%15)-7});
        }
        run(fee,spans,lo,lo+int(rng()%8),int(rng()%(n+3))-1);
    }
    for(int k=-1;k<=5;++k) {
        run({INT64_MAX,INT64_MAX,INT64_MIN,INT64_MIN},
            {{0,0,INT64_MAX},{1,3,INT64_MAX},{1,3,INT64_MIN},{2,2,INT64_MIN}},
            1,4,k);
        run({INT64_MAX,0},{},1,2,k);
    }
    for(auto e:std::vector<Sp>{{-1,0,1},{1,0,4},{0,2,1}}) {
        bool threw=false;
        try {Plan ignored(std::vector<I>(2),std::vector<Sp>{e});}
        catch(const std::out_of_range&){threw=true;} assert(threw);
    }
    const Plan empty({},{});
    for(int mode=0;mode<3;++mode) {
        bool threw=false;
        try { if(mode==0) (void)empty.any_groups(0,1);
              if(mode==1) (void)empty.any_groups(3,2);
              if(mode==2) (void)empty.exact_groups(-2); }
        catch(const std::invalid_argument&){threw=true;} assert(threw);
    }
    // No events and zero opening fee: ties select the smallest last start.
    Plan ties(std::vector<I>(7),{});
    assert(ties.any_groups(1,3)->cuts==std::vector<int>({0,1,4,7}));
}
