//实现匹配检测算法
#include "Match.h"

//匹配的基本思想：双指针，只要颜色相同，尾指针一直向后移动 

//子函数1：横向匹配检测
void Match::checkRow(const Board &board,SqList &list) const{
	
	//逐行扫描 
	for(int i=0;i<ROW;i++){
		
		int start=0;
		
		while(start<COL){
			Position p={i,start};
			GemType color=board.getGem(p);//返回对应位置的宝石 
			
			//如果对应位置宝石为空或者是炸弹，start前移 
			if(color==EMPTY||color==BOMB){
				start++;
				continue;
			}
			
			int end=start+1;
			
			while(end<COL){
				Position next={i,end};
				
				//如果下一个宝石和本序列宝石颜色不同，那么序列结束 
				if(board.getGem(next)!=color){
					break;
				}
				
				end++;
			}
			
			//求相同颜色序列长度 
			int length=end-start;
			
			//若序列长度大于等于3，则加入顺序表保存 
			if(length>=3){
				MatchLine line;
				
				line.start=p;
				line.color=color;
				line.length=length;
				line.horizontal=true;//横向为true，纵向为false 
				
				list.insert(line);
			}//if
			
			start=end;//匹配完当前段则更新start到尾部 
			
		}//while
	}//for
}//checkRow

//子函数2：纵向匹配检测
void Match::checkCol(const Board &board,SqList &list) const
{
	
	//逐列扫描 
	for(int j=0;j<COL;j++){
		int start=0;
		
		//检测第j列的纵向匹配 
		while(start<ROW){
			
			//初始化start 
			Position p={start,j};
			GemType color=board.getGem(p);
			
			//若为空或者炸弹则跳过 
			if(color==EMPTY||color==BOMB){
				start++;
				continue;
			}
			
			int end=start+1;
			
			while(end<ROW){
				Position next={end,j};
				
				if(board.getGem(next)!=color){
					break;
				}
				
				end++;
			}
			
			//求纵向匹配段长度 
			int length=end-start;
			
			//记录纵向匹配段，入顺序表 
			if(length>=3){
				MatchLine line;
				
				line.start = p;
                line.color = color;
                line.length = length;
                line.horizontal = false;

                list.insert(line);
			}
			
			//更新start 
			start=end;
			
		}//while
		
	}//for
	
}//checkCol

//子函数4：获取全部匹配结果(封装横纵匹配，提供一个公共接口)
bool Match::findMatch(const Board &board,SqList &list) const
{
	//首先清空上一次匹配结果 
	list.clear();
	
	//横向检测 
	checkRow(board,list);
	//纵向检测 
	checkCol(board,list);
	
	//返回是否存在匹配（顺序表为空则无匹配） 
	return !list.isEmpty();	
}

//子函数3：判断一个位置是否处于匹配线段上
bool Match::isInLine(Position p,MatchLine line) const
{
	//首先检测可能是恒匹配还是纵匹配
	//之后检查是否真的属于匹配线段中 
	if(line.horizontal){
		return p.row==line.start.row&&p.col>=line.start.col&&p.col<line.start.col+line.length;
	}else{
		return p.col==line.start.col&&p.row>=line.start.row&&p.row<line.start.row+line.length;
	}
}

//子函数5：判断交换是否有效
bool Match::canSwap(const Board &board,Position p1,Position p2) const
{
	//1.判断是否相邻，若不相邻则无法交换 
	if(!board.isAdjacent(p1, p2)){
        return false;
    }
    
    //2.空格不能交换
    
    GemType gem1=board.getGem(p1);
    GemType gem2=board.getGem(p2);
    
	if(gem1==EMPTY||gem2==EMPTY){
		return false;
	}
	
	//3.炸弹只能引爆
	if(gem1==BOMB||gem2==BOMB){
		return false;
	}
	
	//4.同色宝石交换没有意义
	if(gem1==gem2){
		return false;
	}
	
	//创建副本后在副本中交换 
	Board temp=board;
	temp.swapGem(p1,p2);
	SqList list;
	
	//5.交换后没有形成匹配则不能交换 
	if(!findMatch(temp,list)){
		return false;
	}
	
	//6.若本次匹配不涉及本次交换位置则不能交换
	for(int i=0;i<list.getLength();i++){
		MatchLine line;
		
		if(list.get(i,line)){	//获取指定位置元素
			//如果发现交换的两个宝石中的任何一个在匹配范围里，则可以交换 
			if(isInLine(p1,line)||isInLine(p2,line)){
				return true;
			}
		}
	}
	
	return false; 
}

//子函数6：检查目前棋盘上是否存在有效走法（是否死局）
bool Match::hasValidMove(const Board &board) const
{
	//如果存在炸弹依然可以操作
	if(hasBomb(board)){
		return true;
	}
	
	//查找
	//原理是遍历棋盘上所有点，如果该点右侧或下侧可交换则说明不是死局 
	for(int i=0;i<ROW;i++){
		for(int j=0;j<COL;j++){
			
			Position current={i,j};
 			
 			//检查右侧 
			if(j+1<COL){
				Position right={i,j+1};
 				
				if(canSwap(board,current,right)){
					return true;
				}
				
			}//if检查右侧
			
			//检查下方
			if(i+1<ROW){
				Position down={i+1,j};
				
				if(canSwap(board,current,down)){
					return true;
				}
				
			}//if检查下方 
			
		}//for列 
		
	}//for行 
	
	return false;
	
}

//子函数7：判断是否生成能生成炸弹（十字形或T字形）
bool Match::checkSpecial(MatchLine line1,MatchLine line2,Position &cross) const
{
	//1.两个匹配段颜色不同不能生成炸弹 
	if(line1.color!=line2.color){
		return false;
	}
	
	//2.两种匹配段横纵相同不能生成炸弹 
	if(line1.horizontal==line2.horizontal){
		return false;
	}
	
	MatchLine h;	//h代表横向线段 
	MatchLine v;	//v代表纵向线段 
	
	//区分横向和纵向线段 
	if(line1.horizontal){
		h=line1;
		v=line2;
	}else{
		h=line2;
		v=line1;
	}
	
	//计算可能的交点 
	Position p;
	
	p.row=h.start.row;
	p.col=v.start.col;
	
	//判断交点是否同时位于两条匹配段中 
	if(!isInLine(p,h)||!isInLine(p,v)){
		return false;
	}
	
	//判断交点是否位于横线/纵线内部 
	bool insideH=p.col>h.start.col&&p.col<h.start.col+h.length-1;
	bool insideV=p.row>v.start.row&&p.row<v.start.row+v.length-1;
	
	//如果两条线段均为端点，说明是L型 
	if(!insideH&&!insideV){
		return false;
	}
	
	cross=p;
	
	return true;
}

//子函数8：棋盘中是否存在炸弹
bool Match::hasBomb(const Board &board) const
{
	for(int i=0;i<ROW;i++){
		for(int j=0;j<COL;j++){
			Position p={i,j};
			
			if(board.getGem(p)==BOMB){
				return true;
			}
		}
	}
	
	return false;
	
} 
