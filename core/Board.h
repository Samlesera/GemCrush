//声明棋盘类及其成员函数（棋盘初始化与宝石交换） 
#ifndef BOARD_H
#define BOARD_H

#include "GameType.h"

class Board
{
	private:
		
		GemType map[ROW][COL];
		
	public:
		
		//1.构造函数
    	Board();

    	//2.初始化随机棋盘
    	void initBoard();

    	//3.判断位置是否合法
    	bool isValidPosition(Position p) const;

    	//4.判断两个位置是否相邻
    	bool isAdjacent(Position p1, Position p2) const;

    	//5.获取指定位置的宝石
    	GemType getGem(Position p) const;

    	//6.置指定位置的宝石
    	bool setGem(Position p, GemType gem);

    	//7.交换相邻宝石
    	bool swapGem(Position p1, Position p2);

    	//8.重新排列棋盘
    	void shuffleBoard();
}; 

#endif 
