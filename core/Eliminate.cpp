//实现宝石的消除、下落和补充算法
#include "Eliminate.h"
#include <stdlib.h>		//用于调用rand()随机函数

//子函数1：标记需要消除的宝石
void Eliminate::markGem(Position p,bool marked[][COL],CirQueue &queue){
	
	//如果位置已经被标记，则直接返回 
	if(marked[p.row][p.col]){
		return;
	}
	
	//否则直接将该位置加入循环队列
	if(queue.enqueue(p)){
		marked[p.row][p.col]=true;
	}
	
}

//子函数2：执行宝石消除
int Eliminate::clearGem(Board &board,const SqList &list,int removed[]){
	
	//1.初始化 
	//标记数组初始化(全部初始化为false)
	bool marked[ROW][COL]={};
	//创建循环队列
	CirQueue queue;
	//记录实际消除的宝石数量
	int count=0;
	//初始化每种颜色的消除数量
	for(int i=0;i<=COLOR_NUM;i++){
		removed[i]=0;
	}
	
	//2.遍历顺序表，展开匹配线段（待消除宝石全部入队列） 
	for(int i=0;i<list.getLength();i++){
		
		MatchLine line;
		
		//获取第i条匹配线段 
		if(!list.get(i,line)){
			continue;
		}
		
		//遍历当前线段中的每一个宝石 
		for(int k=0;k<line.length;k++){
			
			Position p=line.start;
			
			//横向匹配，列号增加 
			if(line.horizontal){
				p.col+=k; 
			}else{	//纵向匹配，行号增加 
				p.row+=k;
			}
			
			//合法坐标加入到待消除队列
			if(board.isValidPosition(p)){
				markGem(p,marked,queue);
			}
			
		}//for但前线段
		
	}//for全部线段
	
	//3.循环队列出队列并执行消除
	Position p;
	
	//依次取出所有待消除宝石
	while(queue.dequeue(p)){
		
		//获取当前位置宝石 
		GemType gem=board.getGem(p);
		
		//只统计普通颜色宝石
		if(gem<RED||gem>GREEN){
			continue;
		}
		
		//统计对应颜色消除量
		removed[gem]++;
		
		//统计实际消除总数
		count++;
		
		//将该位置设置为空(先统计再消除)
		board.setGem(p,EMPTY);
		 
	}//while
	
	return count;

}//clearGem

//子函数3：使用顺序栈实现下落
//step1:从上到下扫描，非空宝石入栈
//step2:从下到上遍历棋盘，依次出栈
//利用栈先进后出的特性

void Eliminate::dropGem(Board &board){
	//逐列处理
	for(int j=0;j<COL;j++){
		
		//每列创建一个空栈
		SqStack stack;
		
		//1.从上到下，将非空宝石压入栈 
		for(int i=0;i<ROW;i++){
			
			Position p={i,j};
			GemType gem=board.getGem(p);
			
			if(gem!=EMPTY){
				stack.push(gem);
			}
			
		}//for入栈
		
		//2.从下到上，将宝石依次弹出入位 
		for(int i=ROW-1;i>=0;i--){
			
			Position p={i,j};
			GemType gem;
			
			//出栈成功，将宝石放入当前位置
			if(stack.pop(gem)){
				board.setGem(p,gem);
			}
			
			//栈为空则剩余位置设为空格
			else{
				board.setGem(p,EMPTY);
			}
			
		}//for出栈

	}//for逐列
	 
} 

//子函数4：随机补充宝石
void Eliminate::fillGem(Board &board){
	
	//遍历整个棋盘
	for(int i=0;i<ROW;i++){
		for(int j=0;j<COL;j++){
			
			Position p={i,j};
			
			//只补充空格
			if(board.getGem(p)==EMPTY){
				
				//随机生成一种普通宝石 
				GemType gem=(GemType)(RED+rand()%COLOR_NUM);
				
				//放入棋盘
				board.setGem(p,gem); 
				
			}//补充空格if
			 
		}//for列
		 
	}//for行
	 
} 
//InitBoard时不允许出现三连
//fillGem中允许三连，补充后的新匹配可以出发联系级联消除 
