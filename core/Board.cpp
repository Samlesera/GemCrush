//实现棋盘类的成员函数 
#include "Board.h"
#include <stdlib.h>

//1.构造函数：初始化空棋盘
//::作用域解析运算符 
Board::Board(){
	for(int i=0;i<ROW;i++){
		for(int j=0;j<COL;j++){
			map[i][j]=EMPTY;
		}
	}
}

//2.判断坐标是否合法
bool Board::isValidPosition(Position p) const{
	return p.row>=0&&p.row<ROW&&p.col>=0&&p.col<COL;
}

//3.判断两个位置是否相邻（一个位置与其上下左右四个位置相邻） 
//用曼哈顿距离来判断 |row1-row2|+|col1-col2| =1
bool Board::isAdjacent(Position p1,Position p2) const{
	if(!isValidPosition(p1)||!isValidPosition(p2)){
		return false;
	}
	
	int rowDiff=abs(p1.row-p2.row);
	int colDiff=abs(p1.col-p2.col);
	
	return rowDiff+colDiff==1;
}

//4.获取指定位置的宝石
GemType Board::getGem(Position p) const{
	//不合法直接返回空格，避免非法访问 
	if(!isValidPosition(p)){
		return EMPTY;
	}
	
	//合法则返回对应位置的宝石 
	return map[p.row][p.col];
}

//5.修改指定位置的宝石
bool Board::setGem(Position p,GemType gem){
	if(!isValidPosition(p))	return false;
	
	map[p.row][p.col]=gem;
	
	return true;
} 

//6.交换两个相邻宝石
bool Board::swapGem(Position p1,Position p2){
	//不相邻无法交换 
	if(!isAdjacent(p1,p2)){
		return false;
	}
	
	GemType temp=map[p1.row][p1.col];
	map[p1.row][p1.col]=map[p2.row][p2.col];
	map[p2.row][p2.col] = temp;
	
	return true;
}

//7.随机生成初始棋盘（要避免初始的时候发生三连） O(mn) 
void Board::initBoard()
{
    for(int i=0;i<ROW;i++)
    {
        for(int j=0;j<COL;j++)
        {
            GemType available[COLOR_NUM];
			
			//count用于统计可以生成的颜色个数 
            int count=0;

            //枚举所有普通宝石颜色
            //最多排除两个（左上派出两个） 
            for(int k=RED; k<=GREEN; k++)
            {
                GemType gem=(GemType)k;

                //判断是否形成横向三连
                if(j>=2 &&map[i][j-1]==gem&&map[i][j-2]==gem)
                {
                    continue;
                }

                //判断是否形成纵向三连
                if(i>=2&&map[i-1][j]==gem&&map[i-2][j]==gem)
                {
                    continue;
                }

                //保存允许生成的颜色
                available[count]=gem;

                count++;
            }

            // 从允许的颜色中随机选择一个
            int index=rand()%count;

            map[i][j]=available[index];
        }
    }
}

//8.棋盘重新排列（死局的时候需要）
void Board::shuffleBoard()
{
    for(int i=MAX_SIZE-1;i>0;i--)
    {
        int j=rand()%(i + 1);

        int row1=i/COL;
        int col1=i%COL;

        int row2=j/COL;
        int col2=j%COL;

        GemType temp=map[row1][col1];

        map[row1][col1]=map[row2][col2];

        map[row2][col2]=temp;
    }
}
 




































