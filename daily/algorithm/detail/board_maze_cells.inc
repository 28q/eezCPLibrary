#pragma once
#include "grid_operation_base.inc"
#include <array>
namespace eez::daily::board::detail {
struct MazeCells{
    int h,w;std::vector<int> index;std::vector<Cell> cells;std::vector<std::array<int,4>> to;
    explicit MazeCells(const Bits& board){
        auto s=shape(board);h=s.h;w=s.w;index.assign(h*w,-1);
        for(int i=0;i<h;++i)for(int j=0;j<w;++j){auto x=board[i][j];if(x=='#')continue;if(x!='.')throw std::invalid_argument("terrain must contain . and #");
            index[i*w+j]=static_cast<int>(cells.size());cells.push_back({i,j});}
        to.resize(cells.size());for(std::size_t k=0;k<cells.size();++k)for(int d=0;d<4;++d){
            int r=cells[k].r+dr[d],c=cells[k].c+dc[d];to[k][d]=r>=0&&r<h&&c>=0&&c<w?index[r*w+c]:-1;}
    }
    int open(Cell c)const{if(c.r<0||c.r>=h||c.c<0||c.c>=w||index[c.r*w+c.c]<0)throw std::invalid_argument("coordinate not an open floor cell");return index[c.r*w+c.c];}
};
}
namespace eez::daily::board{
enum class MazeVerdict{solved,impossible,state_limit};
struct MazePlan{MazeVerdict verdict;std::string commands;}; // U,R,D,L; no wall-wrap
}
