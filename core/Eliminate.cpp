//实现宝石的消除、下落和补充算法
#include "Eliminate.h"
#include <stdlib.h>		//用于调用rand()随机函数
#include "Match.h"		//需要调用checkSpatial 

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

//第一版clearGem函数
/* 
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

}//clearGem*/

//第二版clearGem函数
//子函数2：执行宝石消除
int Eliminate::clearGem(Board &board,const SqList &list,int removed[]){
	//初始化标记数组为false 
	bool marked[ROW][COL]={};
	//创建循环队列
	CirQueue queue;
	
	//遍历全部匹配线段
	for(int i=0;i<list.getLength();i++){
		
		MatchLine line;
		
		if(!list.get(i,line)){
			continue;
		}
		
		//四连及以上特殊处理
		//注意：这里修改的line只是顺序表里该匹配段的复制值
		//如果修改实际的匹配段顺序表，可能造成误生成炸弹 
		if(line.length>=4){
			
			//横向四连，扩展到整行
			if(line.horizontal){
				line.start.col=0;
				line.length=COL;
			}else{
			//纵向四连，扩展到整列 
				line.start.row=0;
				line.length=ROW;
			}
		}//if处理四连特殊情况
		
		//展开匹配线段
		for(int k=0;k<line.length;k++){
			
			Position p=line.start;
			
			//横向匹配段 
			if(line.horizontal){
				p.col+=k;
			}else{
			//纵向匹配段
				p.row+=k; 
			}
			
			//合法位置则入循环队列+标记已入队 
			if(board.isValidPosition(p)){
				markGem(p,marked,queue);
			}
		}//for展开匹配段
		
	}//for遍历全部匹配线段
	
	//统一执行消除及炸弹连爆
	int count=processQueue(board,marked,queue,removed);
	
	//生成本轮的新炸弹
	createBomb(board,list);
	
	return count;
} 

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
//fillGem中允许三连，补充后的新匹配可以触发级联消除

//子函数6：生成本轮新的炸弹 O(n^2)
void Eliminate::createBomb(Board &board,const SqList &list){
	Match match;
	
	//枚举第一条匹配线段
	for(int i=0;i<list.getLength();i++){
		
		MatchLine a;
		
		if(!list.get(i,a)){
			continue;
		}
		
		//枚举第二条匹配线段
		for(int j=i+1;j<list.getLength();j++){
			MatchLine b;
			
			Position cross;
			
			//判断是否满足特殊形状
			if(list.get(j,b)&&match.checkSpecial(a,b,cross)){
				//在交点生成炸弹
				board.setGem(cross,BOMB); 
			}
			
		}//for枚举第二条匹配线段 
		
	}//for枚举第一条匹配线段
	
} 

//子函数5：统一处理消除队列+炸弹连爆（BFS）
int Eliminate::processQueue(Board &board,bool marked[][COL],CirQueue &queue,int removed[]){
	
	//初始化颜色统计数组
	for(int i=0;i<=COLOR_NUM;i++){
		removed[i]=0;
	}
	
	//记录普通宝石消除数量
	int count=0;
	Position p;
	
	//不断取出队头元素
	while(queue.dequeue(p)){
		GemType gem=board.getGem(p);
		
		//如果当前位置是炸弹
		if(gem==BOMB){
			
			//遍历周围8个位置
			for(int dr=-1;dr<=1;dr++){
				for(int dc=-1;dc<=1;dc++){
					
					//跳过炸弹自身
					if(dr==0&&dc==0){
						continue;
					}
					
					//计算相邻位置
					Position next={p.row+dr,p.col+dc};
					
					//检查边界并加入队列
					if(board.isValidPosition(next)){
						markGem(next,marked,queue);
					}
					
				}//for遍历周围8个位置
				 
			}//for遍历周围8个位置 
			
		}//if当前位置是炸弹
		
		//普通颜色宝石 
		else if(gem>=RED&&gem<=GREEN){
			
			removed[gem]++;
			count++;
			
		}
		
		//清空当前位置
		board.setGem(p,EMPTY); 
		
	}//while
	
	return count;
}

//子函数7：主动引爆炸弹
int Eliminate::explodeBomb(Board &board,Position center,int removed[]){
	//初始化标记数组
	bool marked[ROW][COL]={};
	
	//创建循环队列
	CirQueue queue;
	
	//判断当前位置合法且为炸弹
	if(board.isValidPosition(center)&&board.getGem(center)==BOMB){
		markGem(center,marked,queue);
	}
	
	//统一执行爆炸和消除
	return processQueue(board,marked,queue,removed); 
}
