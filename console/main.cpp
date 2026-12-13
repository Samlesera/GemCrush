#include <stdio.h>
#include "../core/GameType.h"

int main()
{
    // 测试游戏基本参数
    printf("Board size: %d x %d\n", ROW, COL);
    printf("Max size: %d\n", MAX_SIZE);

    // 测试宝石类型
    GemType gem = BLUE;

    printf("Gem type: %d\n", gem);

    // 测试棋盘坐标
    Position p = {2, 3};

    printf("Position: (%d, %d)\n", p.row, p.col);

    // 测试匹配线段
    MatchLine line;

    line.start = p;
    line.color = BLUE;
    line.length = 4;
    line.horizontal = true;

    printf("Match length: %d\n", line.length);

    if(line.horizontal)
    {
        printf("Direction: Horizontal\n");
    }
    else
    {
        printf("Direction: Vertical\n");
    }

    // 测试关卡信息
    Level level1 = {};

    level1.id = 1;
    level1.maxSteps = 20;
    level1.target[BLUE] = 10;
    level1.target[GREEN] = 10;

    printf("Level: %d\n", level1.id);
    printf("Steps: %d\n", level1.maxSteps);
    printf("Blue target: %d\n", level1.target[BLUE]);
    printf("Green target: %d\n", level1.target[GREEN]);

    return 0;
}
