//实现游戏主流程
#include "Game.h"

//子函数1：构造函数
//创建Game对象时，需要传入一个关卡信息 
Game::Game(const Level &config){
	startGame(config);
}

//子函数2：开始游戏
//首先将关卡信息传入到level中保存，之后进行初始化 
void Game::startGame(const Level &config){
	
	level=config;
	
	restart();
}

//子函数3：重新开始游戏
void Game::restart(){
	
	//初始化允许滑动的最大步数
	steps=level.maxSteps;
	//初始化得分
	score=0;
	//初始化级联次数
	chain=0;
	
	//恢复所有颜色目标
	for(int i=0;i<=COLOR_NUM;i++){
		target[i]=level.target[i];
	}
	
	//清空之前的匹配结果
	lines.clear();
	bombPending=false;	//避免重新开始时保留上一局未处理的炸弹请求 
	//初始化游戏状态
	status=PLAYING;
	//等待玩家输入
	phase=WAIT_INPUT;
	//生成初始棋盘
	prepareBoard(false); 
}

//子函数10：生成初始棋盘或重新排列死局棋盘
void Game::prepareBoard(bool shuffle){
	SqList temp;
	
	for(int i=0;i<100;i++){
		
		if(shuffle){
			//调用Board中函数，重新排列棋盘（死局） 
			board.shuffleBoard();
		}
		//生成初始棋盘 
		else{
			//调用Board中随机生成初始棋盘 
			board.initBoard();
		}
		
		//没有初始匹配，且存在有效走法则OK 
		if(!match.findMatch(board,temp)&&match.hasValidMove(board)){
			return;
		} 
	}//for
	
	//连续100次失败时使用备用棋盘
	//（0，1）向下交换一定能形成红色三连 
	for(int i=0;i<ROW;i++){
		for(int j=0;j<COL;j++){
			
			Position p={i,j};
			
			board.setGem(p,(GemType)(RED+(i+j)%COLOR_NUM));
		}//for行 
	}//for列
	
	Position a={0,2};
	Position b={1,1};
	
	board.setGem(a,RED);
	board.setGem(b,RED); 
}

//子函数4：接收玩家交换操作
bool Game::moveGem(Position a,Position b){
	//判断当前是否允许操作
	if(status!=PLAYING||phase!=WAIT_INPUT||steps<=0){
		return false;
	}
	
	//判断交换是否有效
	if(!match.canSwap(board,a,b)){
		return false;
	}
	
	//保存交换坐标
	from=a;
	to=b;
	
	//重置联级次数
	chain=0;
	
	//扣除一步
	steps--;
	
	//进入交换阶段
	phase=SWAPPING;
	
	return true; 
} 

//子函数11：执行一轮消除并统计得分 
void Game::clearRound(){
	//记录各种颜色的消除数量 
	int removed[COLOR_NUM+1];
	
	//执行消除并获取消除总数
	//int count=eliminate.clearGem(board,lines,removed);
	//新版本需要考虑是否是玩家主动引爆炸弹
	int count;
	if(bombPending){
		//玩家主动引爆炸弹
		count=eliminate.explodeBomb(board,bombPos,removed);
		bombPending=false;//恢复普通消除模式 
	}else{
		
		//正常匹配消除
		count=eliminate.clearGem(board,lines,removed); 
	}
	
	//级联次数增加 
	chain++; 
	
	//累计得分
	score+=count*10*chain;
	
	//更新各颜色剩余目标
	for(int i=RED;i<=GREEN;i++){
		
		target[i]-=removed[i];
		
		//剩余目标不能为负数
		if(target[i]<0){
			target[i]=0;
		}
		
	}//for 
}

//子函数12：判断胜负及死局
void Game::checkResult(){
	//假设已经完成全部目标
	bool finished=true;
	
	//逐个检查颜色目标
	for(int i=RED;i<=GREEN;i++){
		
		if(target[i]>0){
			finished=false;
		}
		
	}//for检查是否完成
	
	//优先判断胜利
	if(finished){
		status=WIN;
	}
	
	//目标未完成且步数耗尽
	/*
	else if(steps==0){
		status=LOSE;
	}*/
	
	else if(steps==0){
		//还有炸弹可以点击
		if(match.hasBomb(board)){
			status=BOMB_ONLY;
		}else{
			
			//没有炸弹，游戏失败 
			status=LOSE;
		}
	}
	
	//游戏尚未结束但出现死局
	else if(!match.hasValidMove(board)){
		prepareBoard(true);
	} 
} 

//子函数5：执行游戏的下一个阶段
void Game::nextStep(){
	switch(phase){
		
		//1.等待玩家输入
		case WAIT_INPUT:
			return;
		
		//2.交换宝石
		case SWAPPING:{
			board.swapGem(from,to);
			phase=MATCHING;
			break;
		}
		
		//3.匹配检测
		case MATCHING:{
			
			if(match.findMatch(board,lines)){
				phase=ELIMINATING;
			}else{
				phase=CHECKING;
			}
			
			break;
		}
		
		//4.执行消除
		case ELIMINATING:{
			clearRound();
			phase=FALLING;
			break;
		}
		
		//5.宝石下落
		case FALLING:{
			eliminate.dropGem(board);
			phase=FILLING;
			break;
		}
		
		//6.随机补充（填充完匹配：实现级联） 
		case FILLING:{
			eliminate.fillGem(board);
			phase=MATCHING;
			break;
		}
		
		//7.判断游戏胜负
		case CHECKING:{
			checkResult();
			phase=WAIT_INPUT;
			break;
		} 
	}//switch
} 

//子函数13：接收玩家点击炸弹操作
bool Game::clickBomb(Position p){
	//必须处于等待输入阶段
	if(phase!=WAIT_INPUT){
		return false;
	}
	
	//正常游戏或只允许使用炸弹
	if(status!=PLAYING&&status!=BOMB_ONLY){
		return false;
	}
	
	//合法坐标且必须是炸弹
	if(!board.isValidPosition(p)||board.getGem(p)!=BOMB){
		return false;
	}
	
	//保存炸弹坐标
	bombPos=p;
	
	//标记本轮主动引爆
	bombPending=true;
	
	//重置级联次数
	chain=0;
	
	//直接进入消除阶段
	phase=ELIMINATING;
	
	return true; 
}
//没有steps--是因为点击炸弹爆炸不消耗步数 
