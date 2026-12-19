//游戏主控制类
#ifndef GAME_H
#define GAME_H

#include "Match.h"
#include "Eliminate.h"

class Game
{
	private:
		
		//1.游戏核心对象
		Board board;
		Match match;
		Eliminate eliminate;
		
		//2.保存匹配结果
		SqList lines;
		
		//3.保存待交换的两个位置
		Position from,to;
		
		//4.关卡信息
		Level level;
		Level levels[MAX_LEVEL];
		//用于记录当前是否处于连续闯关模式
		//true表示已经成功加载5个关卡 false表示使用原来的单关模式 
		bool inCampaign; 
		
		//5.剩余颜色目标
		int target[COLOR_NUM+1];
		
		//6.剩余步数、得分、级联次数
		int steps;
		int score;
		int chain;
		
		//7.游戏状态及执行阶段
		GameStatus status;
		GamePhase phase;
		
		//8.私有辅助函数
		//子函数10：生成初始棋盘或重新排列死局棋盘 
		void prepareBoard(bool shuffle);
		//子函数11：消除及计分 
		void clearRound();
		//子函数12：判断胜负及死局 
		void checkResult();
		
		//是否正在等待主动引爆炸弹(false正常匹配消除 true玩家主动点击炸弹)
		bool bombPending;
		
		//玩家点击的炸弹坐标
		Position bombPos; 
		
	public:
		
		//9.子函数1：构造函数
		Game(const Level &config);
		
		//10.子函数2：开始游戏
		void startGame(const Level &config);
		
		//11.子函数3：重新开始
		void restart();
		
		//12.子函数4：接收玩家交换操作
		// 相邻异色普通宝石交换后即使没有匹配也扣一步并进入 CHECKING（返回 false）；
		// 越界、非相邻、空格、炸弹、同色输入不扣步。
		bool moveGem(Position a,Position b);
		
		//13.子函数5：执行下一阶段
		void nextStep();
		
		//14.子函数6：获取棋盘
		const Board &getBoard() const{
			return board;
		}
		
		//15.子函数7：获取指定位置宝石
		GemType getGem(Position p) const{
			return board.getGem(p);
		}
		
		//16.子函数8：获取游戏信息
		int getScore() const{
			return score;
		}
		
		int getStep() const{
			return steps;
		}
		
		int getChain() const{
			return chain;
		}
		
		GameStatus getStatus() const{
			return status;
		}
		
		GamePhase getPhase() const{
			return phase;
		}
		
		//17.子函数9：获取制定颜色剩余目标
		int getTarget(GemType color) const{
			
			if(color<RED||color>GREEN){
				return 0;
			}
			
			return target[color];
		}
		
		//18.子函数13：接收玩家点击炸弹操作
		bool clickBomb(Position p); 
		
		//19.子函数14：关卡模式
		
		//读取关卡文件并开始第一关 
		bool loadLevels(const char *path);
		
		//进入下一关
		bool nextLevel();
		//获取当前关卡编号
		
		int getLevelId() const{
			return level.id;
		} 
		
		//判断是否全部通关
		bool isAllClear() const{
			return inCampaign&&status==WIN&&level.id==MAX_LEVEL;
		} 
};

#endif
