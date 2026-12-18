//宝石消除类（包括：消除 下落 补充） 
#ifndef ELIMINATE_H
#define ELIMINATE_H

#include "Board.h"				//提供棋盘操作功能 
#include "DataStructure.h"		//提供三种数据结构 

class Eliminate
{
	private:
		
		//子函数1：标记需要消除的宝石，避免重复入队
		//负责将需要消除的坐标p，加入循环队列queue，marked用于标记哪些坐标已入队 
		void markGem(Position p,bool marked[][COL],CirQueue &queue);
	
	public:
		
		//子函数2：消除宝石并统计各颜色消除数量
		//removed[]用于保存哥哥颜色的消除数量 
		int clearGem(Board &board,const SqList &list,int removed[]);
		
		//子函数3：使用顺序栈实现宝石下落
		void dropGem(Board &board);
		
		//子函数4：随机填补空缺位置
		void fillGem(Board &board);
		
};

#endif
