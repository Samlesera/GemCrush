//声明匹配检测类
//用于检查是否匹配等相关内容 
#ifndef MATCH_H
#define MATCH_H

#include "Board.h"
#include "DataStructure.h"

class Match
{
	private:
		//checkRow和checkCol放在private是因为findMatch提供了对外接口 
		
		//子函数1：横向匹配检测 （向顺序表中插入检测到的匹配结果） 
		void checkRow(const Board &board,SqList &list) const;
		
		//子函数2：纵向匹配检测
		void checkCol(const Board &board,SqList &list) const;
		
		//子函数3：判断坐标是否属于匹配线段
		bool isInLine(Position p,MatchLine line) const;
		
	public:
	
		//子函数4：获取全部匹配结果
		bool findMatch(const Board &board,SqList &list) const;
		
		//子函数5：判断交换是否有效
		bool canSwap(const Board &board,Position p1,Position p2) const;
		
		//子函数6：判断是否存在有效走法
		bool hasValidMove(const Board &board) const;
		
		//子函数7：判断T形和十字形
		bool checkSpecial(MatchLine line1,MatchLine line2,Position &cross) const;
		
		//子函数8：判断棋盘中是否存在炸弹
		bool hasBomb(const Board &board) const; 
 
};

#endif
