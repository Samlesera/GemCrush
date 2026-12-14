#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../core/DataStructure.h"
#include "../core/Board.h"

//==================================================
// 第二阶段：基础数据结构测试
//==================================================

// 1.测试顺序表
void testSqList()
{
    printf("\n===== SqList Test =====\n");

    SqList list;

    MatchLine line;

    line.start.row = 2;
    line.start.col = 3;
    line.color = RED;
    line.length = 4;
    line.horizontal = true;

    list.insert(line);

    printf("Length: %d\n", list.getLength());

    MatchLine result;

    if(list.get(0, result))
    {
        printf("Position: (%d, %d)\n",
               result.start.row, result.start.col);

        printf("Color: %d\n", result.color);

        printf("Match length: %d\n", result.length);
    }

    list.clear();

    printf("Empty: %d\n", list.isEmpty());
}


// 2.测试顺序栈
void testSqStack()
{
    printf("\n===== SqStack Test =====\n");

    SqStack stack;

    stack.push(RED);
    stack.push(GREEN);
    stack.push(BLUE);

    printf("Size: %d\n", stack.getSize());

    GemType gem;

    if(stack.getTop(gem))
    {
        printf("Top: %d\n", gem);
    }

    printf("Pop order: ");

    while(stack.pop(gem))
    {
        printf("%d ", gem);
    }

    printf("\n");

    printf("Empty: %d\n", stack.isEmpty());
}


// 3.测试循环队列
void testCirQueue()
{
    printf("\n===== CirQueue Test =====\n");

    CirQueue queue;

    Position p1 = {1, 2};
    Position p2 = {2, 3};
    Position p3 = {3, 4};

    queue.enqueue(p1);
    queue.enqueue(p2);
    queue.enqueue(p3);

    printf("Size: %d\n", queue.getSize());

    Position p;

    printf("Dequeue order:\n");

    while(queue.dequeue(p))
    {
        printf("(%d, %d)\n", p.row, p.col);
    }

    printf("Empty: %d\n", queue.isEmpty());
}


// 4.测试循环队列的循环特性
void testQueueCircle()
{
    printf("\n===== Queue Circle Test =====\n");

    CirQueue queue;

    Position p;

    // 第一次填满队列
    for(int i = 0; i < MAX_SIZE; i++)
    {
        p.row = i / COL;
        p.col = i % COL;

        queue.enqueue(p);
    }

    printf("Full: %d\n", queue.isFull());

    // 尝试向满队列继续插入
    printf("Extra insert: %d\n", queue.enqueue(p));

    // 将前10个元素出队
    for(int i = 0; i < 10; i++)
    {
        queue.dequeue(p);
    }

    printf("After dequeue: %d\n", queue.getSize());

    // 再次插入10个元素
    for(int i = 0; i < 10; i++)
    {
        p.row = i / COL;
        p.col = i % COL;

        queue.enqueue(p);
    }

    printf("After enqueue: %d\n", queue.getSize());

    // 检查所有元素的出队顺序
    bool correct = true;

    for(int i = 0; i < MAX_SIZE; i++)
    {
        int expected = (i + 10) % MAX_SIZE;

        if(!queue.dequeue(p) ||
           p.row != expected / COL ||
           p.col != expected % COL)
        {
            correct = false;
            break;
        }
    }

    printf("Correct order: %d\n", correct);
    printf("Empty: %d\n", queue.isEmpty());
}


// 5.测试数据结构边界情况
void testBoundary()
{
    printf("\n===== Boundary Test =====\n");

    SqList list;
    SqStack stack;
    CirQueue queue;

    MatchLine line = {{0, 0}, RED, 3, true};

    GemType gem;
    Position p;

    // 测试空表、空栈、空队列
    printf("Empty list get: %d\n", list.get(0, line));
    printf("Empty stack pop: %d\n", stack.pop(gem));
    printf("Empty queue dequeue: %d\n", queue.dequeue(p));

    // 测试顺序表容量
    for(int i = 0; i < MAX_SIZE; i++)
    {
        list.insert(line);
    }

    printf("List full: %d\n", list.isFull());
    printf("List overflow: %d\n", list.insert(line));
    printf("Invalid index: %d\n", list.get(-1, line));

    // 测试顺序栈容量
    for(int i = 0; i < ROW; i++)
    {
        stack.push(RED);
    }

    printf("Stack full: %d\n", stack.isFull());
    printf("Stack overflow: %d\n", stack.push(BLUE));
}


//==================================================
// 第三阶段：棋盘基本功能测试
//==================================================

// 6.将宝石类型转换为字符
char gemToChar(GemType gem)
{
    switch(gem)
    {
        case EMPTY:
            return '.';

        case RED:
            return 'R';

        case YELLOW:
            return 'Y';

        case BLUE:
            return 'B';

        case GREEN:
            return 'G';

        case BOMB:
            return 'X';

        default:
            return '?';
    }
}


// 7.打印棋盘
void printBoard(const Board &board)
{
    printf("\n    ");

    // 打印列号
    for(int j = 0; j < COL; j++)
    {
        printf("%d ", j);
    }

    printf("\n");

    printf("  +----------------\n");

    // 打印棋盘
    for(int i = 0; i < ROW; i++)
    {
        printf("%d | ", i);

        for(int j = 0; j < COL; j++)
        {
            Position p = {i, j};

            GemType gem = board.getGem(p);

            printf("%c ", gemToChar(gem));
        }

        printf("\n");
    }

    printf("\n");
}


// 8.测试棋盘基本操作
void testBoard()
{
    printf("\n===== Board Test =====\n");

    Board board;

    // 随机初始化棋盘
    board.initBoard();

    printf("\nInitial board:\n");

    printBoard(board);

    Position p1 = {2, 3};
    Position p2 = {2, 4};
    Position p3 = {4, 5};
    Position p4 = {-1, 2};

    // 测试坐标合法性
    printf("Valid position: %d\n",
           board.isValidPosition(p1));

    printf("Invalid position: %d\n",
           board.isValidPosition(p4));

    // 测试相邻判断
    printf("Adjacent: %d\n",
           board.isAdjacent(p1, p2));

    printf("Not adjacent: %d\n",
           board.isAdjacent(p1, p3));

    // 设置两个不同颜色的宝石
    board.setGem(p1, RED);
    board.setGem(p2, BLUE);

    printf("\nBefore swap:\n");

    printBoard(board);

    // 测试相邻宝石交换
    bool success = board.swapGem(p1, p2);

    printf("Swap success: %d\n", success);

    printf("\nAfter swap:\n");

    printBoard(board);

    // 测试不相邻宝石交换
    printf("Invalid swap: %d\n",
           board.swapGem(p1, p3));

    // 测试随机重排
    board.shuffleBoard();

    printf("\nAfter shuffle:\n");

    printBoard(board);
}


// 9.玩家手动交换宝石
void testPlay()
{
    Board board;

    board.initBoard();

    while(true)
    {
        printBoard(board);

        Position p1;

        // 输入需要操作的宝石坐标
        printf("Enter row and column (-1 -1 to exit): ");

        if(scanf("%d%d", &p1.row, &p1.col) != 2)
        {
            break;
        }

        // 输入-1 -1退出
        if(p1.row == -1 && p1.col == -1)
        {
            break;
        }

        // 判断坐标是否合法
        if(!board.isValidPosition(p1))
        {
            printf("Invalid position!\n");
            continue;
        }

        char dir;

        // 输入滑动方向
        printf("Enter direction (W/A/S/D): ");

        if(scanf(" %c", &dir) != 1)
        {
            break;
        }

        Position p2 = p1;

        // 根据方向计算目标坐标
        switch(dir)
        {
            case 'W':
            case 'w':
                p2.row--;
                break;

            case 'S':
            case 's':
                p2.row++;
                break;

            case 'A':
            case 'a':
                p2.col--;
                break;

            case 'D':
            case 'd':
                p2.col++;
                break;

            default:
                printf("Invalid direction!\n");
                continue;
        }

        // 判断目标位置是否越界
        if(!board.isValidPosition(p2))
        {
            printf("Out of bounds!\n");
            continue;
        }

        // 执行交换
        if(board.swapGem(p1, p2))
        {
            printf("Swap successful!\n");
        }
        else
        {
            printf("Swap failed!\n");
        }
    }
}


//==================================================
// 主函数：控制台测试菜单
//==================================================

int main()
{
    // 设置随机数种子，整个程序只设置一次
    srand((unsigned int)time(NULL));

    int choice;

    while(true)
    {
        printf("\n");
        printf("========== GemCrush ==========\n");
        printf("1. Data Structure Test\n");
        printf("2. Board Test\n");
        printf("3. Manual Swap Test\n");
        printf("0. Exit\n");
        printf("==============================\n");

        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            return 1;
        }

        switch(choice)
        {
            case 1:
                testSqList();
                testSqStack();
                testCirQueue();
                testQueueCircle();
                testBoundary();
                break;

            case 2:
                testBoard();
                break;

            case 3:
                testPlay();
                break;

            case 0:
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
