// https://28q.github.io/eezCPLibrary/fast/geometry/WeightedBoxMaximumDepth.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/WeightedBoxMaximumDepth.hpp
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

// Maximizes the sum of signed weights of 3D half-open boxes covering a point.
struct WeightedBoxMaximumDepth {
    using Coordinate = std::int64_t;
    using Wide = __int128_t;
    using Point = std::array<Coordinate,3>;
    struct Box { Point lower, upper; Coordinate weight; };
    struct Result {
        Wide value=0;
        Point point{std::numeric_limits<Coordinate>::max(),0,0};
    };
    enum class Backend { Automatic, ActiveSections, Slabs };
    struct Options {Backend backend=Backend::Automatic;int slab_block=0;};
    static constexpr int max_boxes=1<<24;

private:
    using I=Coordinate;
    using W=Wide;
    struct Item {Point l,r;I w;};
    struct Candidate {W val=0;Point p{std::numeric_limits<I>::max(),0,0};};
    struct Event {I z;int id,sign;};
    struct RangeMax {
     int n=0;std::vector<W>top,lazy;std::vector<int>arg;
     void init(int m){
       n=m;top.assign(4ULL*n,0);lazy.assign(4ULL*n,0);arg.resize(4ULL*n);
       auto go=[&](auto&&self,int v,int l,int r)->void{
          arg[v]=l;int k=l+(r-l)/2;if(r-l>1){self(self,v*2,l,k);self(self,v*2+1,k,r);}
       };go(go,1,0,n);
     }
     void add(int a,int b,W d){
       if(!d||a>=b)return;
       auto go=[&](auto&& self,int v,int l,int r)->void{
          if(a<=l&&r<=b){top[v]+=d;lazy[v]+=d;return;}
          int k=l+(r-l)/2;
          if(a<k)self(self,v*2,l,k);
          if(k<b)self(self,v*2+1,k,r);
          int j=top[2*v]>=top[2*v+1]?2*v:2*v+1;
          top[v]=top[j]+lazy[v];arg[v]=arg[j];
       };go(go,1,0,n);
     }
     std::pair<W,int> best()const{return {top[1],arg[1]};}
    };
    static std::vector<I> unique_coords(std::vector<I>a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());return a;}
    static int ix(const std::vector<I>&a,I x){return int(std::lower_bound(a.begin(),a.end(),x)-a.begin());}
    static std::vector<I> cuts(const std::vector<Item>&b,int x,int B){
     std::vector<I>q;q.reserve(2*b.size());for(const auto& t:b){q.push_back(t.l[x]);q.push_back(t.r[x]);}std::sort(q.begin(),q.end());
     std::vector<I>a{q.front()};int count=0;
     for(int i=0;i<int(q.size());){int j=i+1;while(j<int(q.size())&&q[j]==q[i])j++;
       if(i>0&&j<int(q.size())){if(count+j-i>B){a.push_back(q[i]);count=0;}else count+=j-i;}
       i=j;
     }
     a.push_back(q.back());return a;
    }
    static std::pair<int,W> choose_sweep(const std::vector<Item>&b){
     std::array<W,3>score{};
     for(int d=0;d<3;d++){
       std::vector<I>q;for(auto a:b){q.push_back(a.l[d]);q.push_back(a.r[d]);}q=unique_coords(std::move(q));
       for(auto a:b)score[d]+=ix(q,a.r[d])-ix(q,a.l[d]);
     }
     const auto p=std::min_element(score.begin(),score.end());
     return {int(p-score.begin()),*p};
    }
    static std::vector<Event> order_events(const std::vector<Item>&b,int z){
     std::vector<Event>out;out.reserve(2*b.size());
     for(int i=0;i<int(b.size());i++){out.push_back({b[i].l[z],i,1});out.push_back({b[i].r[z],i,-1});}
     std::sort(out.begin(),out.end(),[](auto a,auto b){return a.z<b.z;});return out;
    }
    // Sweep z slabs, maintaining sorted x events of the active boxes.
    static Candidate section_solution(const std::vector<Item>& b,int z){
       Candidate ans;
       const int x=(z+1)%3,y=(z+2)%3;
       auto ez=order_events(b,z);
       const int n=b.size();
       std::vector<I>ys;
       for(auto a:b){ys.push_back(a.l[y]);ys.push_back(a.r[y]);}ys=unique_coords(std::move(ys));
       std::vector<std::pair<int,int>>ry(n);
       for(int i=0;i<n;i++)ry[i]={ix(ys,b[i].l[y]),ix(ys,b[i].r[y])};
       std::set<std::tuple<I,int,int>>active;
       RangeMax tree;tree.init(int(ys.size())-1);
       for(int k=0;k<int(ez.size());){
         I val=ez[k].z;int r=k;
         for(;r<int(ez.size())&&ez[r].z==val;r++){
           int a=ez[r].id,s=ez[r].sign;
           if(s>0){active.emplace(b[a].l[x],a,1);active.emplace(b[a].r[x],a,-1);}
           else{active.erase({b[a].l[x],a,1});active.erase({b[a].r[x],a,-1});}
         }
         k=r;if(active.empty())continue;
         for(auto t=active.begin();t!=active.end();){
           I u=std::get<0>(*t);
           do{
             auto[at,id,d]=*t++;const auto[a,c]=ry[id];
             tree.add(a,c,W(d)*b[id].w);
           }while(t!=active.end()&&std::get<0>(*t)==u);
           if(t!=active.end()){
             auto[w,j]=tree.best();
             if(w>ans.val){ans.val=w;ans.p[z]=val;ans.p[x]=u;ans.p[y]=ys[j];}
           }
         }
       }
       return ans;
    }
    struct SlabPlan {int x=0; W price=0; std::vector<I> endpoints;};

    static SlabPlan plan_slabs(const std::vector<Item>& b,int block){
       SlabPlan best;
       for(int x=0;x<3;++x){
          auto c=cuts(b,x,block);
          W price=W(c.size())*b.size();
          for(const auto& q:b){
             const int l=int(std::upper_bound(c.begin(),c.end(),q.l[x])-c.begin())-1;
             const int r=int(std::lower_bound(c.begin(),c.end(),q.r[x])-c.begin());
             price+=r-l+W(block)*(int(c[l]!=q.l[x])+int(c[r]!=q.r[x]));
          }
          if(best.endpoints.empty() || price<best.price)best={x,price,std::move(c)};
       }
       return best;
    }

    // Long boxes contribute an x-independent function F(y). Short boxes
    // contribute max_x S(x,y), recomputed only when a short box enters/leaves.
    static Candidate slab_solution(const std::vector<Item>&b,const SlabPlan& plan){
     const int x=plan.x,y=(x+1)%3,z=(x+2)%3;
     const auto& cx=plan.endpoints;
     Candidate ans;
     const auto ez=order_events(b,z);
     for(int g=0;g+1<int(cx.size());g++){
       I a=cx[g],c=cx[g+1];std::vector<I>ys,ys_short,xs{a,c};std::vector<int>ids,shorts;
       std::vector<int>in(b.size(),-1),kind(b.size(),-1);
       for(int i=0;i<int(b.size());i++)if(b[i].l[x]<c&&a<b[i].r[x]){
          in[i]=ids.size();ids.push_back(i);ys.push_back(b[i].l[y]);ys.push_back(b[i].r[y]);
          if(a<b[i].l[x]||b[i].r[x]<c){
             kind[i]=shorts.size();shorts.push_back(i);
             ys_short.push_back(b[i].l[y]);ys_short.push_back(b[i].r[y]);xs.push_back(std::max(a,b[i].l[x]));xs.push_back(std::min(c,b[i].r[x]));
          }
       }
       if(ids.empty())continue;

       ys=unique_coords(std::move(ys));ys_short.push_back(ys.front());ys_short.push_back(ys.back());ys_short=unique_coords(std::move(ys_short));
       xs=unique_coords(std::move(xs));
       std::vector<int>iyshort;for(auto v:ys_short)iyshort.push_back(ix(ys,v));
       std::vector<std::pair<int,int>>yy;
       for(int i:ids)yy.emplace_back(ix(ys,b[i].l[y]),ix(ys,b[i].r[y]));
       std::vector<std::pair<int,int>>xx;
       std::vector<Event>ey;
       for(int i:shorts){
         ey.push_back({b[i].l[y],kind[i],1});ey.push_back({b[i].r[y],kind[i],-1});
         xx.emplace_back(ix(xs,std::max(a,b[i].l[x])),ix(xs,std::min(c,b[i].r[x])));
       }
       std::sort(ey.begin(),ey.end(),[](auto p,auto q){return p.z<q.z;});
       std::vector<bool>on(shorts.size());
       std::vector<W>old(ys_short.size()-1);
       std::vector<int>arg(ys_short.size()-1,0);
       RangeMax full,xTree;full.init(int(ys.size())-1);
       auto set_short_profile=[&]{
          xTree.init(int(xs.size())-1);
          std::size_t e=0;
          for(int i=0;i+1<int(ys_short.size());i++){
            for(;e<ey.size()&&ey[e].z==ys_short[i];e++)if(on[ey[e].id]){
               const auto[p,q]=xx[ey[e].id];xTree.add(p,q,W(ey[e].sign)*b[shorts[ey[e].id]].w);
            }
            auto[v,j]=xTree.best();arg[i]=j;
            full.add(iyshort[i],iyshort[i+1],v-old[i]);old[i]=v;
          }
       };
       for(int k=0;k<int(ez.size());){
         I t=ez[k].z;int r=k;bool changed=false;
         for(;r<int(ez.size())&&ez[r].z==t;r++){
           const int i=ez[r].id,f=in[i];
           if(f<0)continue;
           if(kind[i]>=0){on[kind[i]]=ez[r].sign>0;changed=true;}
           else{const auto[l,u]=yy[f];full.add(l,u,W(ez[r].sign)*b[i].w);}
         }
         k=r;
         if(changed)set_short_profile();
         if(k<int(ez.size())){
           auto[w,iy]=full.best();
           if(w>ans.val){
              int i=int(std::upper_bound(iyshort.begin(),iyshort.end(),iy)-iyshort.begin())-1;
              ans.val=w;ans.p[x]=xs[arg[i]];ans.p[y]=ys[iy];ans.p[z]=t;
           }
         }
       }
     }
     return ans;
    }

public:
    [[nodiscard]] static Result solve(std::span<const Box> boxes,Options options){
        if(boxes.size()>max_boxes)
            throw std::length_error("WeightedBoxMaximumDepth: too many boxes");
        if(options.slab_block<0 || options.slab_block>2*max_boxes ||
           (options.backend!=Backend::Automatic && options.backend!=Backend::ActiveSections &&
            options.backend!=Backend::Slabs))
            throw std::invalid_argument("WeightedBoxMaximumDepth: options");
        std::vector<Item> b;
        for(const auto& q:boxes){
            bool nonempty=q.weight!=0;
            for(int i=0;i<3;++i){
                if(q.lower[i]>q.upper[i])
                    throw std::invalid_argument("WeightedBoxMaximumDepth: reversed bounds");
                nonempty &= q.lower[i]<q.upper[i];
            }
            if(nonempty)b.push_back({q.lower,q.upper,q.weight});
        }
        if(b.empty())return {};
        const auto convert=[](Candidate a){return Result{a.val,a.p};};
        const int block=options.slab_block?std::min(options.slab_block,int(b.size())):
                        std::max(1,int(std::sqrt(double(b.size()))));
        if(options.backend==Backend::ActiveSections)
            return convert(section_solution(b,choose_sweep(b).first));
        if(options.backend==Backend::Slabs)
            return convert(slab_solution(b,plan_slabs(b,block)));

        const auto [axis,load]=choose_sweep(b);
        if(b.size()<=32 || load<=W(b.size())*8)
            return convert(section_solution(b,axis));
        const auto p=plan_slabs(b,block);
        if(load<=p.price)
            return convert(section_solution(b,axis));
        return convert(slab_solution(b,p));
    }
    [[nodiscard]] static Result solve(std::span<const Box> boxes){return solve(boxes,Options{});}
};

} // namespace eez::fast
