#include "../fast/graph/DynamicFunctionalGraphFold.hpp"
#include "../daily/graph/FunctionalGraphFold.hpp"
#include "dynamic_functional_graph_reference.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <cstdint>
#include <iostream>
#include <functional>
#include <limits>
#include <random>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <vector>

using U=std::uint64_t;
using Function=std::array<unsigned char,5>;
constexpr Function identity{0,1,2,3,4};

struct Compose {
    Function operator()(Function first,Function second) const noexcept {
        Function out{};
        for (unsigned i=0;i<out.size();++i) out[i]=second[first[i]];
        return out;
    }
};
const Compose compose{};
using Graph=eez::fast::DynamicFunctionalGraphFold<Function,Compose>;

struct Result {
    int endpoint;
    Function aggregate;
};

// Independent exponent oracle: walk each input of the finite function
// until its own (at most five-state) orbit repeats.
static Function repeat(Function f,U steps) {
    Function out{};
    for (unsigned s=0;s<f.size();++s) {
        std::array<int,5> visited{};
        visited.fill(-1);
        std::vector<unsigned> orbit;
        unsigned x=s;
        while (visited[x]<0) {
            visited[x]=static_cast<int>(orbit.size());
            orbit.push_back(x); x=f[x];
        }
        const U tail=static_cast<U>(visited[x]);
        const auto pos=steps<orbit.size()?steps:tail+(steps-tail)%(orbit.size()-tail);
        out[s]=static_cast<unsigned char>(orbit[pos]);
    }
    return out;
}

static Result brute(const std::vector<int>& next,const std::vector<Function>& labels,int start,U k) {
    std::vector<int> order,first(next.size(),-1);
    int x=start;
    while (first[x]<0) {
        first[x]=static_cast<int>(order.size());order.push_back(x);
        x=next[x];
    }
    const auto span=[&](std::size_t a,std::size_t b) {
        auto ans=identity;
        for (std::size_t i=a;i<b;++i) ans=compose(ans,labels[order[i]]);
        return ans;
    };
    if (k<order.size()) return {order[k],span(0,static_cast<std::size_t>(k))};
    const U tail=static_cast<U>(first[x]),cycle=order.size()-tail;
    const U rem=(k-tail)%cycle;
    auto ans=span(0,tail);
    ans=compose(ans,repeat(span(tail,order.size()),(k-tail)/cycle));
    ans=compose(ans,span(tail,tail+rem));
    return {order[tail+rem],ans};
}

static Function random_map(std::mt19937_64& rng) {
    Function f=identity;
    if (rng()%3==0) std::shuffle(f.begin(),f.end(),rng);
    else for (auto& x:f) x=static_cast<unsigned char>(rng()%f.size());
    return f;
}

static void compare(Graph& graph,const std::vector<int>& next,const std::vector<Function>& labels,
                    int x,U k) {
    const auto e=brute(next,labels,x,k);
    const auto a=graph.fold_and_jump(x,k);
    assert(a.endpoint==e.endpoint&&a.aggregate==e.aggregate);
    if (k%7==0) {
        assert(graph.jump(x,k)==e.endpoint);
        assert(graph.fold(x,k)==e.aggregate);
    }
}

static void api_controls() {
    const int next[]{1,2,1};
    const Function labels[]{ {1,2,0,4,3}, {4,1,3,0,2}, {2,4,1,0,3} };
    const std::vector<int> a(std::begin(next),std::end(next));
    const std::vector<Function> w(std::begin(labels),std::end(labels));
    Graph g(next,labels,identity,compose);
    assert(g.size()==3&&g.next(0)==1&&g.label(0)==labels[0]);
    const auto oz=g.orbit(0);
    assert(oz.entry==1&&oz.tail_length==1&&oz.cycle_length==2);
    for (U k:{U(0),U(1),U(2),U(3),U(4),std::numeric_limits<U>::max()}) compare(g,a,w,0,k);
    assert(g.fold(0,1)==labels[0]); // Label belongs to the source, not to the arrival.

    {
        Graph empty(std::span<const int>{},std::span<const Function>{},identity,compose);
        assert(empty.size()==0);
        try { (void)empty.fold_and_jump(0,0); assert(false); }
        catch (const std::out_of_range&) {}
    }
    try { Graph bad(next,std::span<const Function>(labels,1),identity,compose); (void)bad; assert(false); }
    catch (const std::invalid_argument&) {}
    {
        const int bad_next[]{1,2,3};
        try { Graph bad(bad_next,labels,identity,compose); (void)bad; assert(false); }
        catch (const std::out_of_range&) {}
    }
    try { (void)g.fold_and_jump(-1,0); assert(false); }
    catch (const std::out_of_range&) {}
    try { g.set_next(0,3); assert(false); }
    catch (const std::out_of_range&) {}
    try { g.set_label(3,identity); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)g.label(-1); assert(false); }
    catch (const std::out_of_range&) {}

    struct NonDefault {
        Function value;
        NonDefault()=delete;
        explicit NonDefault(Function f) : value(f) {}
    };
    const NonDefault v[]{NonDefault(labels[0]),NonDefault(labels[1]),NonDefault(labels[2])};
    const auto f=[](const NonDefault& x,const NonDefault& y) noexcept {
        return NonDefault(compose(x.value,y.value));
    };
    eez::fast::DynamicFunctionalGraphFold<NonDefault,decltype(f)> t(next,v,NonDefault(identity),f);
    assert(t.fold(0,3).value==compose(compose(labels[0],labels[1]),labels[2]));

    const bool enabled[]{true,true,false};
    eez::fast::DynamicFunctionalGraphFold switches(
        std::span<const int>(next),std::span<const bool>(enabled),true,std::logical_and<bool>());
    assert(!switches.label(2)&&!switches.fold(0,3));
    switches.set_label(2,true);
    assert(switches.label(2)&&switches.fold(0,std::numeric_limits<U>::max()));

    // A merely convertible vector<bool> proxy does not satisfy a constrained
    // generic callable. Exercise tail, full cycle, remainder and rewiring.
    const auto parity=[]<std::same_as<bool> B>(B x,B y) noexcept { return x!=y; };
    eez::fast::DynamicFunctionalGraphFold bits(
        std::span<const int>(next),std::span<const bool>(enabled),false,parity);
    const U M=std::numeric_limits<U>::max();
    assert(bits.label(0)&&!bits.label(2));
    assert(!bits.fold(0,0)&&bits.fold(0,1)&&!bits.fold(0,2));
    const auto long_walk=bits.fold_and_jump(0,M-1);
    assert(long_walk.endpoint==2&&!long_walk.aggregate);
    bits.set_label(2,true);
    assert(bits.fold(0,M));
    bits.set_next(2,0);
    const auto rewired=bits.fold_and_jump(0,M);
    assert(rewired.endpoint==0&&rewired.aggregate);
}

static void cycle_stress() {
    const int n=45000;
    std::vector<int> next(n);
    std::vector<Function> labels(n,identity);
    for (int i=0;i<n;++i) next[i]=(i+1)%n;
    labels.back()={1,2,3,4,0};
    Graph graph(next,labels,identity,compose);
    std::mt19937_64 rng(262040);
    for (int i=0;i<3500;++i) {
        const int x=static_cast<int>(rng()%n);
        const U k=i%13==0?std::numeric_limits<U>::max():rng();
        const auto forward=__uint128_t(k)+x;
        const auto endpoint=static_cast<int>(forward%n);
        const auto passes=static_cast<U>(forward/n);
        const auto got=graph.fold_and_jump(x,k);
        assert(got.endpoint==endpoint&&got.aggregate==repeat(labels.back(),passes));
    }
    // Break a represented cycle edge, join a self-loop component, and
    // update the label of the edge that may be the omitted cycle edge.
    next[n-2]=n-2;graph.set_next(n-2,n-2);
    labels[n-2]={3,0,2,1,4};graph.set_label(n-2,labels[n-2]);
    compare(graph,next,labels,0,std::numeric_limits<U>::max());
    next[n-2]=0;graph.set_next(n-2,0);
    compare(graph,next,labels,n-1,std::numeric_limits<U>::max()-1);
    next[n-1]=n-1;graph.set_next(n-1,n-1);
    compare(graph,next,labels,n-1,100);
    compare(graph,next,labels,n-3,1000000);
}

static void topology_compatibility() {
    using Old=eez::dynamic_functional_reference::DynamicFunctionalGraph;
    using New=eez::daily::DynamicFunctionalGraph;
    static_assert(std::is_same_v<decltype(&New::size),int (New::*)() const>);
    static_assert(std::is_same_v<decltype(&New::next),int (New::*)(int) const>);
    static_assert(std::is_same_v<decltype(&New::set_next),void (New::*)(int,int)>);
    static_assert(std::is_same_v<decltype(&New::jump),int (New::*)(int,U)>);
    static_assert(std::is_same_v<decltype(&New::orbit),eez::daily::DynamicFunctionalOrbit (New::*)(int)>);
    std::mt19937_64 rng(538216);
    std::size_t checked=0;
    for (int rep=0;rep<1700;++rep) {
        const int n=1+static_cast<int>(rng()%67);
        std::vector<int> next(n);
        for (auto& x:next) x=static_cast<int>(rng()%n);
        New g(next);
        Old h(next);
        assert(g.size()==h.size()&&g.size()==n);
        for (int j=0;j<85;++j) {
            const int x=static_cast<int>(rng()%n),y=static_cast<int>(rng()%n);
            const U k=rng()%3 ? rng() : std::numeric_limits<U>::max();
            if (j%4==0) {
                // Includes documented no-op reassignment and reassignment
                // across previously distinct components.
                const int z=j%16==0?next[x]:y;
                g.set_next(x,z);h.set_next(x,z);next[x]=z;
            } else if (j%4==1) {
                assert(g.next(x)==h.next(x)&&g.next(x)==next[x]);
            } else if (j%4==2) {
                assert(g.jump(x,k)==h.jump(x,k));
            } else {
                const auto a=g.orbit(x);
                const auto b=h.orbit(x);
                assert(a.entry==b.entry&&a.tail_length==b.tail_length&&a.cycle_length==b.cycle_length);
            }
            ++checked;
        }
    }
    {
        New g(std::span<const int>{});Old h(std::span<const int>{});
        assert(g.size()==0&&h.size()==0);
        auto bad=[](auto& t,int mode) {
            try {
                if (mode==0) (void)t.next(0);
                if (mode==1) t.set_next(0,0);
                if (mode==2) (void)t.jump(0,0);
                if (mode==3) (void)t.orbit(0);
            } catch (const std::out_of_range&) { return true; }
            return false;
        };
        for (int i=0;i<4;++i) assert(bad(g,i)&&bad(h,i));
        const int invalid[]{1};
        const auto constructor=[]<class T>(std::span<const int> a) {
            try { T t(a);(void)t; }
            catch (const std::out_of_range&) { return true; }
            return false;
        };
        assert(constructor.template operator()<New>(invalid));
        assert(constructor.template operator()<Old>(invalid));
    }
    std::cout<<checked<<" topology operations match frozen prior public implementation"<<std::endl;
}

int main() {
    api_controls();
    topology_compatibility();
    std::size_t checked=0;
    const auto M=std::numeric_limits<U>::max();
    // Enumerate every complete topology through four vertices and exercise
    // reattachment even when the removed edge is the stored cycle edge.
    for (int n=1,count=1;n<=4;++n) {
        count=1;
        for (int i=0;i<n;++i) count*=n;
        for (int e=0;e<count;++e) {
            int key=e;
            std::vector<int> to(n);
            std::vector<Function> labels(n,identity);
            for (int i=0;i<n;++i) {to[i]=key%n;key/=n;std::rotate(labels[i].begin(),labels[i].begin()+i,labels[i].end());}
            Graph f(to,labels,identity,compose);
            for (int i=0;i<n;++i) {
                for (int j=0;j<n;++j) {
                    to[i]=j;f.set_next(i,j);
                    for (int x=0;x<n;++x) { compare(f,to,labels,x,M-(i+j+x));++checked; }
                }
            }
        }
    }
    std::mt19937_64 rng(221216);
    for (int e=0;e<3700;++e) {
        const int n=1+static_cast<int>(rng()%31);
        std::vector<int> next(n);
        std::vector<Function> labels(n);
        for (int i=0;i<n;++i) { next[i]=static_cast<int>(rng()%n);labels[i]=random_map(rng); }
        Graph g(next,labels,identity,compose);
        for (int j=0;j<90;++j) {
            const int x=static_cast<int>(rng()%n),y=static_cast<int>(rng()%n);
            const int kind=static_cast<int>(rng()%5);
            if (kind==0) { next[x]=y;g.set_next(x,y);assert(g.next(x)==y); }
            else if (kind==1) { labels[x]=random_map(rng);g.set_label(x,labels[x]);assert(g.label(x)==labels[x]); }
            else {
                const auto k=(kind==2 ? rng()%100 : kind==3 ? rng() : M);
                compare(g,next,labels,x,k);
                if (e<45&&j%7==0) {
                    const eez::daily::FunctionalGraphFold legacy(std::span<const int>(next),
                        std::span<const Function>(labels),identity,compose);
                    const auto res=g.fold_and_jump(x,k);
                    assert(res.endpoint==legacy.jump(x,k)&&res.aggregate==legacy.fold(x,k));
                }
                ++checked;
            }
        }
    }
    cycle_stress();
    std::cout<<checked<<" independent exact dynamic noncommutative fold+endpoint comparisons, plus 3500 long cycles"<<std::endl;
}
