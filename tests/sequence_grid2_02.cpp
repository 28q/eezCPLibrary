#include "../daily/algorithm/FallingHorizontalBars.hpp"
#include "../daily/algorithm/ColumnAddRowResetQueries.hpp"
#include "../daily/algorithm/SparseMarginTable.hpp"
#include "../daily/algorithm/DualAxisLabelPlacement.hpp"
#include "../daily/algorithm/IncreasingRookCellChain.hpp"
#include "../daily/algorithm/RightDownJumpVisits.hpp"
#include "../daily/algorithm/LateralCostRowSelection.hpp"
#include "../daily/algorithm/DungeonInitialHealth.hpp"
#include "../daily/algorithm/ResidueMonotonePathCount.hpp"
#include "../daily/algorithm/MatrixRankCompression.hpp"
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily::board;
namespace {
int checks=0;void ck(bool b){++checks;if(!b)std::abort();}
void test(){
    std::mt19937 rng(253382);auto ri=[&](int n){return static_cast<int>(rng()%n);};
    for(int rep=0;rep<1600;++rep){
        int h=1+ri(4),w=1+ri(4),n=h*w;
        Matrix data(h,std::vector<std::int32_t>(w));auto a=data;
        for(auto& line:a)for(auto& x:line)x=ri(9)-4;
        std::vector<HorizontalBar> bars;auto occupied=data;
        for(int j=0;j<15;++j){
            int r=ri(h),l=ri(w),end=l+1+ri(w-l);bool free=true;
            for(int c=l;c<end;++c)if(occupied[r][c])free=false;
            if(free){bars.push_back({r,l,end});for(int c=l;c<end;++c)occupied[r][c]=1;}
        }
        auto final=falling_horizontal_bars(h,w,bars);
        for(;;){bool changed=false;for(auto& b:bars){bool ok=b.row+1<h;
            if(ok)for(int j=b.left;j<b.right;++j)if(occupied[b.row+1][j])ok=false;
            if(ok){for(int j=b.left;j<b.right;++j){occupied[b.row][j]=0;occupied[b.row+1][j]=1;}++b.row;changed=true;}
        }if(!changed)break;}
        for(std::size_t z=0;z<bars.size();++z)ck(final[z]==bars[z].row);
        using E=MatrixEdit;std::vector<E> ops;std::vector<std::int64_t> want;
        for(int q=0;q<60;++q){
            int k=ri(3),i=ri(h),j=ri(w),v=ri(100)-50;
            if(k==0){int r=j+ri(w-j+1);ops.push_back(E::add(j,r,v));for(auto& row:data)for(int c=j;c<r;++c)row[c]+=v;}
            if(k==1){ops.push_back(E::reset(i,v));std::fill(data[i].begin(),data[i].end(),v);}
            if(k==2){ops.push_back(E::get(i,j));want.push_back(data[i][j]);}
        }
        ck(column_add_row_reset_queries(h,w,ops)==want);
        std::vector<std::uint64_t> rs(h),cs(w);
        for(int i=0;i<h;++i)for(int j=0;j<w;++j){int v=ri(6);rs[i]+=v;cs[j]+=v;}
        bool equal=ri(2);if(!equal)++rs[0];auto table=sparse_margin_table(rs,cs);ck(bool(table)==equal);
        if(table){ck(table->size()<=static_cast<std::size_t>(h+w-1));std::set<std::pair<int,int>> seen;
            for(auto [i,j,v]:*table){ck(i<rs.size()&&j<cs.size()&&rs[i]>=v&&cs[j]>=v&&v>0&&seen.insert({i,j}).second);rs[i]-=v;cs[j]-=v;}
            for(auto x:rs)ck(!x);
            for(auto x:cs)ck(!x);
        }
        int labels=1+ri(5);using Edges=std::vector<std::pair<int,int>>;
        Edges row,col;for(int j=0;j<8;++j)(ri(2)?row:col).emplace_back(ri(labels),ri(labels));
        auto axis=[&](const Edges& edges){std::vector<int> at(labels);std::iota(at.begin(),at.end(),0);do{
            bool ok=true;for(auto [u,v]:edges)ok=ok&&at[u]<at[v];if(ok)return true;
        }while(std::next_permutation(at.begin(),at.end()));return false;};
        auto p=dual_axis_label_placement(labels,row,col);ck(bool(p)==(axis(row)&&axis(col)));
        if(p){std::set<int> rr,cc;for(auto c:*p){rr.insert(c.r);cc.insert(c.c);}ck(static_cast<int>(rr.size())==labels&&static_cast<int>(cc.size())==labels);
            for(auto [i,j]:row)ck((*p)[i].r<(*p)[j].r);
            for(auto [i,j]:col)ck((*p)[i].c<(*p)[j].c);
        }
        auto chain=increasing_rook_cell_chain(a);
        auto rec=[&](auto&& self,int i,int j)->int{int best=1;
            for(int z=0;z<n;++z){int r=z/w,c=z%w;if((r==i||c==j)&&a[r][c]>a[i][j])best=std::max(best,1+self(self,r,c));}
            return best;};
        int longest=0;for(int z=0;z<n;++z)longest=std::max(longest,rec(rec,z/w,z%w));
        ck(static_cast<int>(chain.size())==longest);
        for(std::size_t j=1;j<chain.size();++j){auto x=chain[j-1],y=chain[j];ck((x.r==y.r||x.c==y.c)&&a[x.r][x.c]<a[y.r][y.c]);}
        auto jumps=a;for(auto& row0:jumps)for(auto& x:row0)x=std::abs(x);
        std::vector<int> d(n,-1),q{0};d[0]=1;
        for(std::size_t l=0;l<q.size();++l){int x=q[l],r=x/w,c=x%w;for(int j=1;j<=jumps[r][c];++j){
            if(c+j<w&&d[x+j]<0){d[x+j]=d[x]+1;q.push_back(x+j);}
            if(r+j<h&&d[x+j*w]<0){d[x+j*w]=d[x]+1;q.push_back(x+j*w);}
        }}ck(right_down_jump_visits(jumps)==d.back());
        auto costs=std::vector<std::int32_t>(h-1);for(auto& x:costs)x=ri(8);
        int score=-10000;
        auto choose=[&](auto&& self,int i,int j,int v)->void{if(i==h){score=std::max(score,v);return;}
            for(int c=0;c<w;++c)self(self,i+1,c,v+a[i][c]-(i?costs[i-1]*std::abs(c-j):0));};
        choose(choose,0,0,0);ck(lateral_cost_row_selection(a,costs)==score);
        int need=10000,k=1+ri(6),mod=1+ri(11),target=ri(13)-6,total=0;
        auto path=[&](auto&& self,int i,int j,int sum,int low)->void{
            sum+=a[i][j];low=std::min(low,sum);
            if(i+1==h&&j+1==w){need=std::min(need,1-low);total+=(sum-target)%k==0;return;}
            if(i+1<h)self(self,i+1,j,sum,low);
            if(j+1<w)self(self,i,j+1,sum,low);
        };path(path,0,0,0,0);ck(dungeon_initial_health(a)==need);ck(residue_monotone_path_count(a,k,target,mod)==total%mod);
        // Direct difference inequalities: equal neighbours force >=, strict force >= +1.
        Matrix ref(h,std::vector<std::int32_t>(w,1));bool changed;
        do{changed=false;for(int i=0;i<n;++i)for(int j=0;j<n;++j){
            if(i/w!=j/w&&i%w!=j%w)continue;
            int v=a[i/w][i%w],u=a[j/w][j%w];if(v>u)continue;
            int x=ref[i/w][i%w]+(u>v);if(x>ref[j/w][j%w]){ref[j/w][j%w]=x;changed=true;}
        }}while(changed);
        ck(matrix_rank_compression(a)==ref);
    }
    auto table=sparse_margin_table({UINT64_MAX,UINT64_MAX},{UINT64_MAX,UINT64_MAX});ck(table&&table->size()==2);
    ck(dungeon_initial_health({{INT32_MIN,INT32_MIN}})==4294967297LL);
    ck(right_down_jump_visits({{INT32_MAX,0,0}})==2);
    ck(falling_horizontal_bars(INT32_MAX,INT32_MAX,{{0,0,INT32_MAX}})[0]==INT32_MAX-1);
    std::cout<<checks<<" oracle/witness checks passed\n";
}
}
int main(){test();}
