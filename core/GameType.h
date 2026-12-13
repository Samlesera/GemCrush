//功能：公共头文件，统一整个游戏的数据定义
#ifndef GAMETYPE_H
#define GAMETYPE_H

//1.游戏基本参数
//行数8 列数8 4种颜色 最多8*8=64个位置 最多5个关卡 
const int ROW = 8;
const int COL = 8;
const int COLOR_NUM = 4;	//炸弹属于特殊宝石，不在这4种颜色里 
const int MAX_SIZE = ROW * COL;
const int MAX_LEVEL = 5;

//2.枚举定义宝石类型
//空0 红1 黄2 蓝3 绿4 炸弹5 
enum GemType
{
    EMPTY = 0,
    RED = 1,
    YELLOW = 2,
    BLUE = 3,
    GREEN = 4,
    BOMB = 5
};

//3.定义宝石坐标（下标从0开始） 
struct Position
{
    int row;
    int col;
};

//4.定义滑动方向（上0下1左2右3） 
enum Direction
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

//5.定义匹配宝石线段结构体，用于记录一次匹配 
struct MatchLine
{
    Position start;		//从哪里开始 
    GemType color;		//连续宝石颜色 
    int length;			//连续个数 
    bool horizontal;	//横向还是纵向（true横向 false纵向） 
};

//6.关卡信息
struct Level
{
    int id;						//关卡编号 
    int maxSteps;				//允许的最大滑动步数 
    int target[COLOR_NUM + 1];	//每一种颜色需要消除的宝石数量
	//COLOR_NUM+1是因为0是空 
};

//7.游戏状态 
enum GameStatus
{
    PLAYING,	//正常游戏中 
    BOMB_ONLY,	//步数已经用完，只能点击炸弹 
    WIN,		//关卡胜利 
    LOSE		//关卡失败 
};

//8.游戏运行阶段
enum GamePhase
{
    WAIT_INPUT,		//等待玩家输入 
    SWAPPING,		//交换宝石 
    MATCHING,		//扫描匹配 
    ELIMINATING,	//消除宝石 
    FALLING,		//宝石下落 
    FILLING,		//填充宝石 
    CHECKING		//检查游戏胜负和死局 
}; 

#endif
