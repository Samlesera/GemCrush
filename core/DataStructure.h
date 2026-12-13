//功能：数据结构基础实现
#ifndef DATASTRUCTURE_H
#define DATASTRUCTURE_H

#include "GameType.h"

//用类实现，保护内部数据，防止修改 

//1.定义顺序表存储结构SqList：用于保存检测出的匹配线段

//为什么匹配结果适合用顺序表存储？
//棋盘大小固定，数量有限，主要操作是尾部插入和顺序遍历
//顺序表尾部插入和按下标访问都是O(1) 

class SqList
{
	private:
    	MatchLine data[MAX_SIZE];
    	int length;//顺序表实际长度 
	public:
		
		//子函数1：构造函数，SqList list时自动调用，相当于初始化操作 
		SqList(){
    		length=0;
		}
		
		//子函数2：判断顺序表是否为空
		bool isEmpty() const{	//const表示不会修改对象内部数据 
			return length==0;
		}
		
		//子函数3：判断顺序表是否已满
		bool isFull() const{
			return length>=MAX_SIZE;
		}
		
		//子函数4：获取顺序表长度
		int getLength() const{
			return length;
		}
		
		//子函数5：向顺序表中插入元素(尾插)
		bool insert(MatchLine line){
			if(isFull()){
				return false;
			}
			
			data[length]=line;
			length++;
			return true;
		}
		
		//子函数6：获取指定位置的元素
		bool get(int index,MatchLine &line) const{
			if(index<0||index>=length){
				return false;
			}
			line=data[index];
			return true;
		}
		
		//子函数7：清空顺序表
		void clear(){
			length=0;
		}
		
};

//2.定义顺序栈存储结构SqStack:用于实现宝石下落
class SqStack
{
	private:

    	GemType data[ROW];	//存储当前列的宝石类型 
    	int top;			//top指向栈顶元素的下一个空位置 

	public:
		
		//子函数1：初始化(构造函数)
		SqStack(){
			top=0;
		}
		
		//子函数2：判断栈空
		bool isEmpty() const{
			return top==0;
		}
		
		//子函数3：判断栈满
		bool isFull() const{
			return top>=ROW;
		} 
		
		//子函数4：入栈push
		bool push(GemType gem){
			if(isFull()){
				return false;
			}
			data[top]=gem;
			top++;
			return true;
		}
		
		//子函数5：出栈pop
		bool pop(GemType &gem){
			if(isEmpty()){
				return false;
			}
			top--;
			gem=data[top];
			return true;
		}
		
		//子函数6：读取栈顶元素
		bool getTop(GemType &gem) const{
			if(isEmpty()){
				return false;
			}
			
			gem=data[top-1];
			
			return true;
		}
		
		//子函数7：获取栈中元素数量
		int getSize() const{
			return top;
		}
		
		//子函数8：清空栈
		void clear(){
			top=0;
		} 

};

//3.循环队列的存储结构（CirQueue）：实现宝石消除和炸弹的BFS
//(保存待消除位置/保存待引爆炸弹的位置)
class CirQueue
{
	private:

    	Position data[MAX_SIZE];

    	int front;
    	int rear;
    	int count;//当前队列中元素数量 

	public:
		
		//子函数1：循环队列初始化
		CirQueue(){
			front=0;
			rear=0;
			count=0;
		}
		
		//子函数2：判断队空
		bool isEmpty() const{
			return count==0;
		}
		
		//子函数3：判断队满
		bool isFull() const{
			return count>=MAX_SIZE;
		} 
		
		//子函数4：入队列操作
		bool enqueue(Position p){
			if(isFull()){
				return false;
			}
			
			data[rear]=p;
			
			rear=(rear+1)%MAX_SIZE;
			
			count++;
			return true;
		}
		
		//子函数5：出队列操作
		bool dequeue(Position &p){
			if(isEmpty()){
				return false;
			}
			p=data[front];
			front=(front+1)%MAX_SIZE;
			count--;
			return true;
		}
		
		//子函数6：获取队列长度
		int getSize() const{
			return count;
		}
		
		//子函数7：读取队头元素
		bool getFront(Position &p) const{
			if(isEmpty()){
				return false;
			}
			p=data[front];
			return true;
		}
		
		//子函数8：清空队列
		void clear(){
			front=0;
			rear=0;
			count=0;
		} 

};

#endif
