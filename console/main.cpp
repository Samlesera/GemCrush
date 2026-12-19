#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../core/DataStructure.h"
#include "../core/Board.h"
#include "../core/Match.h"
#include "../core/Eliminate.h"
#include "../core/Game.h"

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


//==================================================
// 第四阶段：匹配检测
//==================================================

// 构造坐标。这样写也兼容 Dev-C++ 默认的旧版 C++ 标准。
Position pos(int row, int col)
{
    Position p = {row, col};
    return p;
}

// 每条测试输出结果，并累计本次选择的通过数。
int total = 0;
int passed = 0;

void check(bool ok, const char *name)
{
    total++;
    if(ok) passed++;
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
}

// 读取顺序表中的每一条匹配线段。长连只打印一次。
void printLines(const SqList &list)
{
    printf("Lines: %d\n", list.getLength());
    for(int i = 0; i < list.getLength(); i++)
    {
        MatchLine line;
        if(list.get(i, line))
        {
            printf("  %c  (%d,%d)  %s  length=%d\n",
                   gemToChar(line.color), line.start.row, line.start.col,
                   line.horizontal ? "Horizontal" : "Vertical", line.length);
        }
    }
}

// 只要顺序表中存在指定线段就算通过，不要求横线一定排在竖线前面。
bool containsLine(const SqList &list, Position p, GemType color,
                  int length, bool horizontal)
{
    for(int i = 0; i < list.getLength(); i++)
    {
        MatchLine line;
        if(list.get(i, line) && line.start.row == p.row &&
           line.start.col == p.col && line.color == color &&
           line.length == length && line.horizontal == horizontal)
            return true;
    }
    return false;
}

// 4. 横向、纵向、长连、边界及非普通宝石
void testLines()
{
    printf("\n===== 4. Find matches =====\n");
    Board board;
    Match match;
    SqList list;
    check(!match.findMatch(board, list) && list.isEmpty(), "Empty board");

    for(int j = 0; j < 3; j++) board.setGem(pos(0, j), RED);
    for(int j = 1; j <= 4; j++) board.setGem(pos(3, j), BLUE);
    for(int i = 3; i < ROW; i++) board.setGem(pos(i, 7), GREEN);
    for(int j = 0; j < 3; j++) board.setGem(pos(6, j), BOMB);

    printBoard(board);
    bool found = match.findMatch(board, list);
    printLines(list);
    check(found && list.getLength() == 3, "Exactly 3 lines, ignore bombs");
    check(containsLine(list, pos(0, 0), RED, 3, true), "Red horizontal 3");
    check(containsLine(list, pos(3, 1), BLUE, 4, true), "Blue horizontal 4");
    check(containsLine(list, pos(3, 7), GREEN, 5, false), "Green vertical 5 at edge");

    Board other;
    other.setGem(pos(0, 0), RED);
    other.setGem(pos(1, 1), RED);
    other.setGem(pos(2, 2), RED);
    check(!match.findMatch(other, list) && list.isEmpty(), "Ignore diagonal, clear old list");

    for(int j = 0; j < COL; j++) other.setGem(pos(7, j), YELLOW);
    check(match.findMatch(other, list) && list.getLength() == 1 &&
          containsLine(list, pos(7, 0), YELLOW, COL, true), "Full row is one line");

    other.setGem(pos(7, 3), EMPTY);
    check(match.findMatch(other, list) && list.getLength() == 2 &&
          containsLine(list, pos(7, 0), YELLOW, 3, true) &&
          containsLine(list, pos(7, 4), YELLOW, 4, true), "Gap splits a row into 3 and 4");
}

// 四种颜色循环排列。每行每列都没有重复相邻项，交换也无法形成三连。
void makeDeadBoard(Board &board)
{
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++)
            board.setGem(pos(i, j), (GemType)(RED + (i + j) % COLOR_NUM));
}

// 固定测试棋盘。前两行开头为 R Y R 和 Y R G。
// 将 (0,1) 向下滑动，就能得到横向 R R R。
void makeDemoBoard(Board &board)
{
    makeDeadBoard(board);
    board.setGem(pos(0, 2), RED);
    board.setGem(pos(1, 1), RED);
}

bool sameBoard(const Board &a, const Board &b)
{
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++)
            if(a.getGem(pos(i, j)) != b.getGem(pos(i, j))) return false;
    return true;
}

// 5. 先试交换，再在原棋盘上真正交换
void testSwaps()
{
    printf("\n===== 5. Swap rules =====\n");
    Board board;
    Match match;
    SqList list;
    makeDemoBoard(board);
    Board before = board;
    Position a = pos(0, 1);
    Position b = pos(1, 1);
    printBoard(board);

    check(!match.findMatch(board, list), "No match before swap");
    check(match.canSwap(board, a, b), "Valid downward swap");
    check(match.canSwap(board, b, a), "Valid reverse input");
    check(!match.canSwap(board, pos(0, 0), a), "Adjacent but no match");
    check(!match.canSwap(board, pos(0, 0), b), "Reject diagonal");
    check(!match.canSwap(board, a, pos(2, 1)), "Reject distant cells");
    check(!match.canSwap(board, a, pos(-1, 1)), "Reject out of bounds");
    check(!match.canSwap(board, a, a), "Reject same cell");
    check(sameBoard(board, before), "canSwap leaves all 64 cells unchanged");

    bool moved = match.canSwap(board, a, b) && board.swapGem(a, b);
    printf("After (0,1) S:\n");
    printBoard(board);
    bool found = match.findMatch(board, list);
    printLines(list);
    check(moved && found && list.getLength() == 1 &&
          containsLine(list, pos(0, 0), RED, 3, true), "Real swap creates red 3");
    check(!match.canSwap(board, pos(7, 6), pos(7, 7)), "Ignore unrelated old match");
    check(!match.canSwap(board, pos(0, 0), a), "Reject same color");

    board = before;
    board.setGem(b, EMPTY);
    check(!match.canSwap(board, a, b), "Reject empty cell");
    board.setGem(b, BOMB);
    check(!match.canSwap(board, a, b), "Reject bomb swap");
}

// 6. 在空棋盘上放置两条蓝色线段，再用实际扫描结果验证交点。
// 横线在第 3 行，竖线在第 3 列。改变各自的起点就能改变形状。
void testShape(const char *name, int left, int top, int width, bool expected)
{
    Board board;
    Match match;
    SqList list;
    for(int j = left; j < left + width; j++) board.setGem(pos(3, j), BLUE);
    for(int i = top; i < top + 3; i++) board.setGem(pos(i, 3), BLUE);
    printf("\n%s\n", name);
    printBoard(board);
    match.findMatch(board, list);
    printLines(list);

    MatchLine first, second;
    Position cross = {-1, -1};
    if(list.getLength() != 2 || !list.get(0, first) || !list.get(1, second))
    {
        check(false, name);
        return;
    }
    bool special = match.checkSpecial(first, second, cross);
    if(special) printf("Bomb position: (%d,%d)\n", cross.row, cross.col);
    else printf("No bomb\n");
    check(special == expected && (!special || (cross.row == 3 && cross.col == 3)), name);
}

void testSpecial()
{
    printf("\n===== 6. Special shapes =====\n");
    testShape("T", 2, 3, 3, true);
    testShape("Upside-down T", 2, 1, 3, true);
    testShape("Sideways T (right arm)", 3, 2, 3, true);
    testShape("Sideways T (left arm)", 1, 2, 3, true);
    testShape("Plus", 2, 2, 3, true);
    testShape("L", 3, 3, 3, false);
    testShape("T with horizontal 4", 1, 3, 4, true);

    Match match;
    Position cross;
    MatchLine h = {{3, 2}, RED, 3, true};
    MatchLine v = {{2, 3}, BLUE, 3, false};
    check(!match.checkSpecial(h, v, cross), "Different colors");
    v.color = RED;
    check(match.checkSpecial(v, h, cross) && cross.row == 3 && cross.col == 3,
          "Vertical line first");
    v.start.col = 7;
    check(!match.checkSpecial(h, v, cross), "Lines do not intersect");
    v.horizontal = true;
    v.start.col = 2;
    check(!match.checkSpecial(h, v, cross), "Parallel lines");
}

// 7. 区分死局、可滑动和只有炸弹可点击三种情况
void testMoves()
{
    printf("\n===== 7. Available actions =====\n");
    Board board;
    Match match;
    SqList list;
    makeDeadBoard(board);
    printBoard(board);
    check(!match.findMatch(board, list) && !match.hasBomb(board) &&
          !match.hasValidMove(board), "Full board with no legal action");

    board.setGem(pos(7, 7), BOMB);
    check(match.hasBomb(board), "Bomb at bottom right");
    check(match.hasValidMove(board), "A bomb can be clicked even without swaps");

    makeDemoBoard(board);
    check(!match.hasBomb(board) && match.hasValidMove(board), "Legal swap without bombs");

    bool stable = true;
    int playable = 0;
    for(int i = 0; i < 100; i++)
    {
        board.initBoard();
        if(match.findMatch(board, list)) stable = false;
        if(match.hasValidMove(board)) playable++;
    }
    check(stable, "100 random boards without initial matches");
    // initBoard 只排除了初始三连。是否有走法要另外检查。
    printf("Random boards with a move: %d/100 (observation only)\n", playable);
}

//==================================================
// 第五阶段：只做一轮消除、下落、补充。级联留到 Game 类。
//==================================================

// 菜单 10 和手动交换共用同一套分步展示。
void showOneRound(Board &board, const SqList &list)
{
    Eliminate e;
    int removed[COLOR_NUM + 1];
    int n = e.clearGem(board, list, removed);
    printf("\n1. Cleared %d  R=%d Y=%d B=%d G=%d\n",
           n, removed[RED], removed[YELLOW], removed[BLUE], removed[GREEN]);
    printBoard(board);

    e.dropGem(board);
    printf("2. After gravity\n");
    printBoard(board);

    e.fillGem(board);
    printf("3. After refill\n");
    printBoard(board);

    Match match;
    SqList next;
    match.findMatch(board, next);
    printf("New matches (not cleared yet): %d\n", next.getLength());
}

// 把第 5 行中间改成红色三连。消除后能看到上方三列下落。
void demoEliminate()
{
    Board board;
    makeDeadBoard(board);
    for(int j = 2; j <= 4; j++) board.setGem(pos(5, j), RED);
    printf("\n0. Before clearing\n");
    printBoard(board);
    Match match;
    SqList list;
    match.findMatch(board, list);
    printLines(list);
    showOneRound(board, list);
}

void testEliminate()
{
    Eliminate e;
    Match match;
    SqList list;
    int removed[COLOR_NUM + 1];
    Board board;

    // 横三连和竖三连交叉，交点只算一次。还放一条独立的绿色竖线。
    for(int i = 2; i <= 4; i++)
    {
        board.setGem(pos(3, i), BLUE);
        board.setGem(pos(i, 3), BLUE);
        board.setGem(pos(i, 7), GREEN);
    }
    board.setGem(pos(7, 7), YELLOW);
    match.findMatch(board, list);
    check(list.getLength() == 3, "Three lines before clearing");
    int n = e.clearGem(board, list, removed);
    check(n == 8, "Cross counts once: 3 + 3 - 1 + 3 = 8");
    check(removed[BLUE] == 5 && removed[GREEN] == 3 &&
          removed[RED] == 0 && removed[YELLOW] == 0, "Color totals");
    Board expected;
    expected.setGem(pos(7, 7), YELLOW);
    expected.setGem(pos(3, 3), BOMB);
    check(sameBoard(board, expected), "Clear exactly the matched cells");
    match.findMatch(board, list);
    n = e.clearGem(board, list, removed);
    check(n == 0 && sameBoard(board, expected), "No match leaves board alone");
    check(removed[BLUE] == 0 && removed[GREEN] == 0, "Reset totals each round");

    // 每行同色、上下异色。64 格全清，没有交点。
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++) board.setGem(pos(i, j), (GemType)(RED + i % COLOR_NUM));
    match.findMatch(board, list);
    n = e.clearGem(board, list, removed);
    Board blank;
    check(n == MAX_SIZE && removed[RED] == 16 && removed[YELLOW] == 16 &&
          removed[BLUE] == 16 && removed[GREEN] == 16 &&
          sameBoard(board, blank), "All 64 cells cleared exactly once");
    e.dropGem(board);
    check(sameBoard(board, blank), "All columns empty");

    // 空格分散，炸弹也必须跟着下落。最后一列已满，不能变化。
    Board falling, target;
    falling.setGem(pos(0, 0), RED);
    falling.setGem(pos(2, 0), BOMB);
    falling.setGem(pos(7, 0), GREEN);
    target.setGem(pos(5, 0), RED);
    target.setGem(pos(6, 0), BOMB);
    target.setGem(pos(7, 0), GREEN);
    for(int i = 0; i < ROW; i++)
    {
        GemType gem = (GemType)(RED + i % COLOR_NUM);
        falling.setGem(pos(i, 7), gem);
        target.setGem(pos(i, 7), gem);
    }
    e.dropGem(falling);
    check(sameBoard(falling, target), "Keep order, bomb and full column");
    e.dropGem(falling);
    check(sameBoard(falling, target), "Second drop changes nothing");

    // 检查随机补充的范围和保留项，无需猜测随机颜色。
    e.fillGem(falling);
    bool valid = true, kept = true;
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++)
        {
            Position p = pos(i, j);
            GemType oldGem = target.getGem(p);
            GemType newGem = falling.getGem(p);
            if(oldGem == EMPTY)
            {
                if(newGem < RED || newGem > GREEN) valid = false;
            }
            else if(oldGem != newGem) kept = false;
        }
    check(valid, "All holes filled with ordinary colors");
    check(kept, "Existing gems and bombs unchanged");
}


// 3 和 9 共用手动测试入口。一行输入三个值，例如 0 1 S。
void testPlay(bool fixedBoard)
{
    Board board;
    Match match;
    SqList list;
    if(fixedBoard)
    {
        makeDemoBoard(board);
        printf("\nTry 0 0 D (invalid), then 0 1 S (valid).\n");
    }
    else
    {
        // 只在测试入口筛选随机开局，最多试 100 次。
        int i;
        for(i = 0; i < 100; i++)
        {
            board.initBoard();
            if(!match.findMatch(board, list) && match.hasValidMove(board))
                break;
        }
        if(i == 100)
        {
            printf("Could not get a playable board.\n");
            return;
        }
    }

    printBoard(board);
    while(true)
    {
        char input[80], dir, extra;
        Position a;
        printf("Row col W/A/S/D (or -1 -1 to return): ");
        if(!fgets(input, sizeof(input), stdin)) return;
        int n = sscanf(input, "%3d %3d %c %c", &a.row, &a.col, &dir, &extra);
        if(n == 2 && a.row == -1 && a.col == -1) return;
        if(n != 3 || !board.isValidPosition(a))
        {
            printf("Invalid input. Example: 0 1 S\n");
            continue;
        }
        Position b = a;
        switch(dir)
        {
            case 'W': case 'w': b.row--; break;
            case 'S': case 's': b.row++; break;
            case 'A': case 'a': b.col--; break;
            case 'D': case 'd': b.col++; break;
            default: printf("Invalid direction!\n"); continue;
        }
        if(!board.isValidPosition(b))
        {
            printf("Out of bounds!\n");
            continue;
        }
        if(!match.canSwap(board, a, b))
        {
            printf("Invalid swap. Board unchanged.\n");
            printBoard(board);
            continue;
        }

        // 只有判断通过，才修改原棋盘。接着展示一轮消除与下落。
        if(!board.swapGem(a, b))
        {
            printf("Swap failed!\n");
            return;
        }
        printf("Swap successful!\n");
        printBoard(board);
        match.findMatch(board, list);
        printLines(list);
        showOneRound(board, list);
        return;
    }
}

//==================================================
// 第六阶段。菜单 12 实际游玩，13 自动测试，14 复现连续消除。
//==================================================

Level firstLevel()
{
    Level first;
    first.id = 1;
    first.maxSteps = 20;
    for(int i = 0; i <= COLOR_NUM; i++) first.target[i] = 0;
    first.target[BLUE] = 10;
    first.target[GREEN] = 10;
    return first;
}

// 先检查仓库根目录下的 data，再检查从 console 运行时的上一级。
// 找到文件但格式有误时要明确报警，避免误读另一个同名文件。
bool loadCampaign(Game &game)
{
    const char *paths[] = {"data/levels.txt", "../data/levels.txt"};
    for(int i = 0; i < 2; i++)
    {
        FILE *fp = fopen(paths[i], "r");
        if(!fp) continue;
        fclose(fp);
        if(!game.loadLevels(paths[i]))
        {
            printf("Invalid level file: %s. Check 5 rows / 6 columns.\n", paths[i]);
            return false;
        }
        printf("Loaded %s\n", paths[i]);
        return true;
    }
    printf("Cannot open data/levels.txt or ../data/levels.txt.\n");
    printf("Check the working directory and the .txt extension.\n");
    return false;
}

void showGame(const Game &game)
{
    printBoard(game.getBoard());
    printf("Level %d  Steps: %d  Score: %d  Chain: %d\n",
           game.getLevelId(), game.getStep(), game.getScore(), game.getChain());
    printf("Left: R=%d Y=%d B=%d G=%d\n",
           game.getTarget(RED), game.getTarget(YELLOW),
           game.getTarget(BLUE), game.getTarget(GREEN));
    if(game.getStatus() == BOMB_ONLY) printf("Zero steps: click X with row col X.\n");
    if(game.isAllClear()) printf("All five levels cleared!\n");
    else if(game.getStatus() == WIN) printf("Level cleared!\n");
    else if(game.getStatus() == LOSE) printf("Out of steps. Try again.\n");
}

// 12 使用文件中的五关。N 下一关，R 重试当前关，Q 返回菜单。
void playGame()
{
    Game game(firstLevel());
    if(!loadCampaign(game)) return;
    while(true)
    {
        showGame(game);
        if(game.isAllClear()) printf("R replay level 5, Q menu: ");
        else if(game.getStatus() == WIN) printf("N next, R retry, Q menu: ");
        else if(game.getStatus() == LOSE) printf("R retry, Q menu: ");
        else printf("Row col W/A/S/D or row col X, R restart, Q menu: ");
        char input[80], direction, extra;
        if(!fgets(input, sizeof(input), stdin)) return;
        if(input[0] == 'q' || input[0] == 'Q') return;
        if(input[0] == 'r' || input[0] == 'R')
        {
            game.restart();
            continue;
        }
        if(input[0] == 'n' || input[0] == 'N')
        {
            if(!game.nextLevel()) printf("Cannot advance yet.\n");
            continue;
        }
        if(game.getStatus() == WIN || game.getStatus() == LOSE) continue;
        Position a;
        if(sscanf(input, "%3d %3d %c %c", &a.row, &a.col, &direction, &extra) != 3)
        {
            printf("Invalid input.\n");
            continue;
        }
        if(direction == 'X' || direction == 'x')
        {
            if(!game.clickBomb(a))
            {
                printf("No clickable bomb here.\n");
                continue;
            }
        }
        else
        {
            Position b = a;
            switch(direction)
            {
                case 'W': case 'w': b.row--; break;
                case 'A': case 'a': b.col--; break;
                case 'S': case 's': b.row++; break;
                case 'D': case 'd': b.col++; break;
                default: printf("Invalid direction.\n"); continue;
            }
            if(!game.moveGem(a, b))
            {
                if(game.getPhase() == CHECKING)
                {
                    printf("Invalid move. One step used.\n");
                }
                else
                {
                    printf("Invalid move. No step used.\n");
                    continue;
                }
            }
        }

        // 只由控制台连续推进，不能在每轮级联时重新调用 moveGem。
        int calls = 0;
        while(game.getPhase() != WAIT_INPUT && calls < 1000)
        {
            game.nextStep();
            calls++;
        }
        if(game.getPhase() != WAIT_INPUT)
        {
            printf("Stopped after 1000 calls. Check phase transitions.\n");
            return;
        }
    }
}

// 以下工具仅供自动测试，不向玩家提供走法提示。
bool findTestPair(const Board &board, bool wanted, Position &a, Position &b)
{
    Match m;
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++)
        {
            a = pos(i, j);
            for(int k = 0; k < 2; k++)
            {
                b = pos(i + k, j + 1 - k);
                if(board.isValidPosition(b) && board.getGem(a) != board.getGem(b)
                   && m.canSwap(board, a, b) == wanted) return true;
            }
        }
    return false;
}

bool isStable(const Board &board)
{
    Match m;
    SqList lines;
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++)
            if(board.getGem(pos(i, j)) == EMPTY) return false;
    return !m.findMatch(board, lines);
}

// 独立核对每一阶段、计分和颜色目标。用清空前后的棋盘差异计数。
bool verifyTurn(Game &game, bool trace)
{
    Position a, b;
    if(!findTestPair(game.getBoard(), true, a, b)) return false;
    int beforeSteps = game.getStep();
    int expectedScore = game.getScore();
    int left[COLOR_NUM + 1] = {};
    for(int k = RED; k <= GREEN; k++) left[k] = game.getTarget((GemType)k);
    if(trace)
    {
        printf("\nBefore move (%d,%d) -> (%d,%d)\n", a.row, a.col, b.row, b.col);
        showGame(game);
    }

    Board swapped = game.getBoard();
    swapped.swapGem(a, b);
    if(!game.moveGem(a, b) || game.getPhase() != SWAPPING || game.getChain() != 0)
        return false;
    if(game.moveGem(a, b)) return false;
    int rounds = 0;
    Match m;
    SqList lines;
    for(int calls = 0; calls < 1000; calls++)
    {
        GamePhase action = game.getPhase();
        Board before = game.getBoard();
        game.nextStep();
        GamePhase next = game.getPhase();
        if(game.getStep() != beforeSteps - 1) return false;

        switch(action)
        {
            case SWAPPING:
                if(next != MATCHING || !sameBoard(swapped, game.getBoard())) return false;
                if(trace) printf("\nSwapped\n");
                break;
            case MATCHING:
                if(next != (m.findMatch(before, lines) ? ELIMINATING : CHECKING))
                    return false;
                if(trace) printf("Matched lines: %d\n", lines.getLength());
                break;
            case ELIMINATING:
            {
                if(next != FALLING) return false;
                int n = 0;
                rounds++;
                for(int i = 0; i < ROW; i++)
                    for(int j = 0; j < COL; j++)
                    {
                        Position p = pos(i, j);
                        GemType old = before.getGem(p);
                        if((game.getGem(p) == EMPTY || game.getGem(p) == BOMB) &&
                           old >= RED && old <= GREEN)
                        {
                            n++;
                            if(left[old] > 0) left[old]--;
                        }
                    }
                expectedScore += n * 10 * rounds;
                if(n < 3) return false;
                if(trace) printf("Round %d: %d gems x 10 x %d = %d points\n",
                                 rounds, n, rounds, n * 10 * rounds);
                break;
            }
            case FALLING:
                if(next != FILLING) return false;
                if(trace) printf("After gravity\n");
                break;
            case FILLING:
                if(next != MATCHING) return false;
                if(trace) printf("After refill\n");
                break;
            case CHECKING:
                if(next != WAIT_INPUT || rounds < 1 || !isStable(game.getBoard()))
                    return false;
                if(trace) printf("Settled. Only one step used.\n");
                break;
            default: return false;
        }
        if(game.getScore() != expectedScore || game.getChain() != rounds) return false;
        for(int k = RED; k <= GREEN; k++)
            if(game.getTarget((GemType)k) != left[k]) return false;
        if(trace && action != MATCHING) showGame(game);
        if(next == WAIT_INPUT)
        {
            bool done = true;
            for(int k = RED; k <= GREEN; k++) if(left[k] > 0) done = false;
            if(done) return game.getStatus() == WIN;
            if(beforeSteps == 1) return game.getStatus() ==
                (m.hasBomb(game.getBoard()) ? BOMB_ONLY : LOSE);
            return game.getStatus() == PLAYING && m.hasValidMove(game.getBoard());
        }
        if(game.getStatus() != PLAYING) return false;
    }
    return false;
}

// 测试专用固定种子。在同一编译器下能重复展示相同的级联过程。
// 不假设所有编译器的 rand() 序列相同，先查找，再回放。
bool cascadeDemo(bool trace)
{
    for(unsigned int seed = 1; seed <= 200; seed++)
    {
        srand(seed);
        Game trial(firstLevel());
        if(!verifyTurn(trial, false)) return false;
        if(trial.getChain() >= 2)
        {
            if(!trace) return true;
            printf("Replay seed: %u\n", seed);
            srand(seed);
            Game replay(firstLevel());
            return verifyTurn(replay, true) && replay.getChain() == trial.getChain()
                   && replay.getScore() == trial.getScore()
                   && sameBoard(replay.getBoard(), trial.getBoard());
        }
    }
    return false;
}

void testGame()
{
    srand(2026);
    Game game(firstLevel());
    Match match;
    check(game.getStatus() == PLAYING && game.getPhase() == WAIT_INPUT
          && game.getScore() == 0 && game.getStep() == 20 && game.getChain() == 0
          && game.getTarget(BLUE) == 10 && game.getTarget(GREEN) == 10, "Initial values");
    check(isStable(game.getBoard()) && match.hasValidMove(game.getBoard()), "Playable board");
    Board before = game.getBoard();
    game.nextStep();
    check(sameBoard(before, game.getBoard()) && game.getPhase() == WAIT_INPUT, "Idle is safe");
    Position a, b;
    check(!game.moveGem(pos(0,0), pos(-1,0)) && !game.moveGem(pos(0,0), pos(1,1)),
          "Out-of-bounds and diagonal input");
    check(findTestPair(before, false, a, b) && !game.moveGem(a, b) &&
          game.getStep() == 19 && game.getScore() == 0 &&
          game.getPhase() == CHECKING && sameBoard(before, game.getBoard()),
          "Invalid move costs one step");
    game.nextStep();
    check(game.getPhase() == WAIT_INPUT && game.getStep() == 19 && game.getScore() == 0,
          "Invalid move settles through CHECKING");
    check(verifyTurn(game, false), "Phases, blocked input, score, goals and one step");
    check(verifyTurn(game, false), "Next move resets chain and keeps score");
    game.restart();
    check(game.getScore() == 0 && game.getStep() == 20 && game.getChain() == 0 &&
          game.getTarget(GREEN) == 10 && game.getTarget(BLUE) == 10 &&
          isStable(game.getBoard()) && match.hasValidMove(game.getBoard()), "Restart");
    check(cascadeDemo(false), "At least two rounds for one move");

    // 先在同一个随机开局上试交换，取第一条匹配线的颜色作为单步目标。
    Level last = firstLevel();
    last.maxSteps = 1;
    srand(77);
    Game probe(last);
    Board temp = probe.getBoard();
    MatchLine line;
    SqList lines;
    if(!findTestPair(temp, true, a, b) || !temp.swapGem(a, b) ||
       !match.findMatch(temp, lines) || !lines.get(0, line))
    {
        check(false, "Prepare last-step sample");
        return;
    }
    for(int k = RED; k <= GREEN; k++) last.target[k] = 0;
    last.target[line.color] = 1;
    srand(77);
    game.startGame(last);
    check(verifyTurn(game, false) && game.getStep() == 0 && game.getStatus() == WIN,
          "Last step wins after all rounds");
    check(!game.moveGem(a, b) && game.getTarget(line.color) == 0, "Win locks input");
    last.target[line.color] = 10000;
    game.startGame(last);
    check(verifyTurn(game, false) && game.getStep() == 0 && game.getStatus() == LOSE,
          "Out of steps, goals unfinished");
    check(!game.moveGem(a, b), "Loss locks input");
    game.restart();
    check(game.getStep() == 1 && game.getTarget(line.color) == 10000 &&
          game.getStatus() == PLAYING && game.getScore() == 0, "Retry same level");
}


// 第七阶段。直接造棋盘测试 Eliminate，不向 Game 暴露可写的棋盘。
int clearSample(Board &board, int removed[])
{
    Match match;
    SqList list;
    Eliminate e;
    match.findMatch(board, list);
    return e.clearGem(board, list, removed);
}

void demoBomb()
{
    Board board;
    makeDeadBoard(board);
    for(int j = 2; j <= 4; j++) board.setGem(pos(3, j), BOMB);
    printf("\nClick (3,2). X = bomb. The third bomb is outside the first blast.\n");
    printBoard(board);
    Eliminate e;
    int removed[COLOR_NUM + 1];
    int n = e.explodeBomb(board, pos(3, 2), removed);
    printf("After BFS: 3 bombs + %d ordinary gems. Expected holes: 15\n", n);
    printBoard(board);
    e.dropGem(board);
    printf("After gravity\n");
    printBoard(board);
    e.fillGem(board);
    printf("After refill\n");
    printBoard(board);
}

void testSpecialClear()
{
    int removed[COLOR_NUM + 1];
    int n;
    Board blank, b, expected;
    Eliminate e;

    // 横向四连。左右两侧的不同颜色也要计入消除数。
    for(int j = 0; j < COL; j++)
        b.setGem(pos(0, j), (j >= 2 && j <= 5) ? RED : BLUE);
    b.setGem(pos(1, 6), YELLOW);
    expected.setGem(pos(1, 6), YELLOW);
    n = clearSample(b, removed);
    check(n == 8 && removed[RED] == 4 && removed[BLUE] == 4 &&
          sameBoard(b, expected), "Horizontal 4 clears full row including other colors");

    b = blank;
    for(int i = 0; i < ROW; i++)
        b.setGem(pos(i, 7), i < 5 ? GREEN : YELLOW);
    n = clearSample(b, removed);
    check(n == 8 && removed[GREEN] == 5 && removed[YELLOW] == 3 &&
          sameBoard(b, blank), "Vertical 5 clears full last column");

    b = blank;
    for(int j = 1; j <= 3; j++) b.setGem(pos(2, j), RED);
    b.setGem(pos(2, 0), GREEN);
    b.setGem(pos(2, 4), BLUE);
    n = clearSample(b, removed);
    check(n == 3 && b.getGem(pos(2, 0)) == GREEN &&
          b.getGem(pos(2, 4)) == BLUE, "Ordinary 3 stops at endpoints");

    b = blank;
    for(int k = 0; k < 3; k++)
    {
        b.setGem(pos(1, 1 + k), BLUE);
        b.setGem(pos(1 + k, 1), BLUE);
    }
    n = clearSample(b, removed);
    check(n == 5 && sameBoard(b, blank), "L has no bomb");

    b = blank;
    for(int k = 0; k < 3; k++)
    {
        b.setGem(pos(1, 1 + k), BLUE);
        b.setGem(pos(1 + k, 2), BLUE);
    }
    n = clearSample(b, removed);
    expected = blank;
    expected.setGem(pos(1, 2), BOMB);
    check(n == 5 && removed[BLUE] == 5 && sameBoard(b, expected), "T creates bomb, count center once");
    e.dropGem(b);
    check(b.getGem(pos(7, 2)) == BOMB && b.getGem(pos(1, 2)) == EMPTY, "New bomb falls");

    // 横四连与 T 交点重叠。第 6 列旧炸弹炸到交点，新炸弹仍须保留。
    b = blank;
    for(int j = 0; j < COL; j++)
        b.setGem(pos(2, j), j >= 2 && j <= 5 ? RED : BLUE);
    b.setGem(pos(2, 6), BOMB);
    b.setGem(pos(1, 5), RED);
    b.setGem(pos(3, 5), RED);
    b.setGem(pos(1, 7), GREEN);
    b.setGem(pos(1, 4), YELLOW);
    expected = blank;
    expected.setGem(pos(2, 5), BOMB);
    expected.setGem(pos(1, 4), YELLOW);
    n = clearSample(b, removed);
    check(n == 10 && removed[RED] == 6 && removed[BLUE] == 3 && removed[GREEN] == 1 &&
          sameBoard(b, expected), "Row hits old bomb, new T bomb survives the same round");

    // 延长后的清除范围不能用来判断交点。
    b = blank;
    for(int k = 0; k < 4; k++) b.setGem(pos(3, k), BLUE);
    for(int i = 2; i <= 4; i++) b.setGem(pos(i, 6), BLUE);
    n = clearSample(b, removed);
    check(n == 7 && sameBoard(b, blank), "Extended row cannot invent an intersection");

    b = blank;
    for(int k = 0; k < 8; k++)
    {
        b.setGem(pos(2, k), GREEN);
        b.setGem(pos(k, 4), GREEN);
    }
    n = clearSample(b, removed);
    expected = blank;
    expected.setGem(pos(2, 4), BOMB);
    check(n == 15 && removed[GREEN] == 15 && sameBoard(b, expected), "Full row and column overlap once");

    // 满盘极端样例。除四个角是双端点外，其他交点均可生成炸弹。
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++)
        {
            b.setGem(pos(i, j), RED);
            bool corner = (i == 0 || i == ROW - 1) && (j == 0 || j == COL - 1);
            expected.setGem(pos(i, j), corner ? EMPTY : BOMB);
        }
    n = clearSample(b, removed);
    check(n == 64 && removed[RED] == 64 && sameBoard(b, expected), "Multiple intersections and 64-cell limit");

    makeDeadBoard(b);
    expected = b;
    n = e.explodeBomb(b, pos(-1, 0), removed);
    check(n == 0 && removed[RED] == 0 && sameBoard(b, expected), "Reject out-of-bounds click");
    n = e.explodeBomb(b, pos(3, 3), removed);
    check(n == 0 && sameBoard(b, expected), "Reject ordinary gem click");

    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++)
        {
            makeDeadBoard(b);
            b.setGem(pos(i, j), BOMB);
            expected = b;
            int number = -1;
            for(int r = 0; r < ROW; r++)
                for(int c = 0; c < COL; c++)
                    if(abs(r - i) <= 1 && abs(c - j) <= 1)
                    {
                        expected.setGem(pos(r, c), EMPTY);
                        number++;
                    }
            n = e.explodeBomb(b, pos(i, j), removed);
            if(n != number || !sameBoard(b, expected))
            {
                check(false, "Single bomb at all 64 positions");
                return;
            }
        }
    check(true, "Single bomb at all 64 positions: corner 3, edge 5, center 8");

    makeDeadBoard(b);
    for(int j = 2; j <= 4; j++) b.setGem(pos(3, j), BOMB);
    b.setGem(pos(7, 7), BOMB);
    expected = b;
    int colors[COLOR_NUM + 1] = {};
    for(int i = 2; i <= 4; i++)
        for(int j = 1; j <= 5; j++)
        {
            GemType gem = b.getGem(pos(i, j));
            if(gem >= RED && gem <= GREEN) colors[gem]++;
            expected.setGem(pos(i, j), EMPTY);
        }
    n = e.explodeBomb(b, pos(3, 2), removed);
    check(n == 12 && sameBoard(b, expected), "A -> B -> C, leave distant bomb alone");
    check(removed[RED] == colors[RED] && removed[YELLOW] == colors[YELLOW] &&
          removed[BLUE] == colors[BLUE] && removed[GREEN] == colors[GREEN], "Overlapping blasts count colors once");

    makeDeadBoard(b);
    b.setGem(pos(0, 0), BOMB);
    b.setGem(pos(1, 1), BOMB);
    n = e.explodeBomb(b, pos(0, 0), removed);
    check(n == 7 && b.getGem(pos(2, 2)) == EMPTY, "Diagonal chain");

    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++) b.setGem(pos(i, j), BOMB);
    n = e.explodeBomb(b, pos(3, 3), removed);
    check(n == 0 && sameBoard(b, blank), "64 bombs terminate and award no color points");
}


// 用真实的交换产生炸弹，避免为了测试给 Game 增加改棋盘的后门。
bool finishAction(Game &g)
{
    for(int i = 0; i < 1000 && g.getPhase() != WAIT_INPUT; i++) g.nextStep();
    return g.getPhase() == WAIT_INPUT && isStable(g.getBoard());
}

Level bombLevel(int steps)
{
    Level level = firstLevel();
    level.maxSteps = steps;
    for(int k = RED; k <= GREEN; k++) level.target[k] = 10000;
    return level;
}

// 找到一次产生炸弹的交换，且点击后棋盘不再有炸弹。
bool findBombCase(unsigned int &seed, Position &a, Position &b, Position &p)
{
    Match m;
    for(seed = 1; seed <= 200; seed++)
    {
        srand(seed);
        Game g(bombLevel(1));
        const Board &board = g.getBoard();
        for(int i = 0; i < ROW; i++)
            for(int j = 0; j < COL; j++)
                for(int d = 0; d < 2; d++)
                {
                    a = pos(i, j);
                    b = pos(i + d, j + 1 - d);
                    if(!m.canSwap(board, a, b)) continue;
                    Board copy = board;
                    copy.swapGem(a, b);
                    SqList lines;
                    m.findMatch(copy, lines);
                    if(lines.getLength() < 2) continue;
                    srand(seed);
                    Game sample(bombLevel(1));
                    if(!sample.moveGem(a, b) || !finishAction(sample)) return false;
                    if(!m.hasBomb(sample.getBoard())) continue;
                    for(int r = 0; r < ROW; r++)
                        for(int c = 0; c < COL; c++)
                        {
                            p = pos(r, c);
                            if(sample.getGem(p) != BOMB) continue;
                            if(!sample.clickBomb(p) || !finishAction(sample)) return false;
                            if(!m.hasBomb(sample.getBoard())) return true;
                            // 若仍有炸弹，换下一次开局或走法。
                            r = ROW;
                            break;
                        }
                }
    }
    return false;
}

void testBombGame()
{
    unsigned int seed;
    Position a, b, p;
    if(!findBombCase(seed, a, b, p))
    {
        check(false, "No playable bomb example found. Check creation and clicks.");
        return;
    }
    printf("Seed %u: (%d,%d) -> (%d,%d), click X at (%d,%d)\n",
           seed, a.row, a.col, b.row, b.col, p.row, p.col);
    srand(seed);
    Game g(bombLevel(1));
    Board start = g.getBoard();
    check(!g.clickBomb(pos(0, 0)) && !g.clickBomb(pos(-1, 0)) &&
          sameBoard(start, g.getBoard()) && g.getStep() == 1, "Reject invalid click in Game");
    check(g.moveGem(a, b) && !g.clickBomb(p) && finishAction(g) &&
          g.getStep() == 0 && g.getStatus() == BOMB_ONLY &&
          g.getGem(p) == BOMB, "Last swap creates a clickable bomb");
    printBoard(g.getBoard());
    Board before = g.getBoard();
    check(!g.moveGem(a, b) && sameBoard(before, g.getBoard()), "Zero steps block swaps");
    int score = g.getScore();
    int left[COLOR_NUM + 1] = {};
    for(int i = RED; i <= GREEN; i++) left[i] = g.getTarget((GemType)i);
    check(g.clickBomb(p) && g.getStep() == 0 && g.getPhase() == ELIMINATING &&
          g.getChain() == 0 && sameBoard(before, g.getBoard()), "Accept free click, postpone explosion");
    check(!g.clickBomb(p) && !g.moveGem(a,b), "Block repeated input");
    g.nextStep();
    int count = 0;
    GemType color = EMPTY;
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++)
        {
            Position q = pos(i, j);
            GemType gem = before.getGem(q);
            if(gem >= RED && gem <= GREEN && g.getGem(q) == EMPTY)
            {
                count++;
                color = gem;
                left[gem]--;
            }
        }
    bool correct = true;
    for(int i = RED; i <= GREEN; i++)
        if(g.getTarget((GemType)i) != left[i]) correct = false;
    check(count > 0 && g.getPhase() == FALLING && g.getStep() == 0 &&
          g.getChain() == 1 && g.getScore() == score + 10 * count && correct,
          "Bomb score and remaining goals");
    check(finishAction(g) && g.getStatus() == LOSE && !g.clickBomb(p),
          "No bombs or steps and goals unfinished");
    if(color == EMPTY) return;

    // 同一开局同一走法，只改目标，使最后一次免费爆炸恰好能通关。
    Level win = bombLevel(1);
    for(int i = RED; i <= GREEN; i++) win.target[i] = 0;
    win.target[color] = 10000 - left[color];
    srand(seed);
    g.startGame(win);
    check(g.moveGem(a,b) && finishAction(g) && g.getStatus() == BOMB_ONLY &&
          g.clickBomb(p) && finishAction(g) && g.getStatus() == WIN &&
          g.getStep() == 0 && !g.clickBomb(p), "Free click at zero steps wins");

    srand(seed);
    g.startGame(bombLevel(5));
    check(g.moveGem(a,b) && finishAction(g) && g.getStep() == 4 &&
          g.clickBomb(p) && finishAction(g) && g.getStep() == 4, "Free click also works during PLAYING");
    srand(seed);
    g.startGame(bombLevel(5));
    bool pending = g.moveGem(a,b) && finishAction(g) && g.clickBomb(p);
    g.restart();
    check(pending && g.getStep() == 5 && g.getScore() == 0 && verifyTurn(g, false),
          "Restart cancels pending bomb");
}

// 第八阶段。只用于核对计划中的原始五关，改过关卡参数时同步更新这里。
bool standardLevel(const Game &g, int id)
{
    const int config[MAX_LEVEL][5] = {
        {20, 0, 0, 10, 10},
        {18, 15, 15, 0, 0},
        {18, 12, 0, 12, 12},
        {16, 15, 15, 15, 15},
        {15, 20, 20, 20, 20}
    };
    if(id < 1 || id > MAX_LEVEL || g.getLevelId() != id) return false;
    if(g.getStep() != config[id-1][0] || g.getScore() != 0 ||
       g.getChain() != 0 || g.getStatus() != PLAYING ||
       g.getPhase() != WAIT_INPUT || g.isAllClear()) return false;
    for(int k = RED; k <= GREEN; k++)
        if(g.getTarget((GemType)k) != config[id-1][k]) return false;
    Match m;
    return isStable(g.getBoard()) && m.hasValidMove(g.getBoard());
}

void testLevelFile()
{
    srand(2026);
    Game game(firstLevel());
    check(!game.nextLevel() && !game.isAllClear(), "Single-level compatibility");
    if(!loadCampaign(game))
    {
        check(false, "Open and parse five levels");
        return;
    }
    check(standardLevel(game, 1), "Level 1: 20 steps, B=10 G=10");
    check(!game.nextLevel() && standardLevel(game, 1), "No skipping levels");

    Position a, b;
    if(!findTestPair(game.getBoard(), true, a, b) || !game.moveGem(a,b))
    {
        check(false, "Start a legal action");
        return;
    }
    check(!game.nextLevel() && game.getPhase() == SWAPPING, "No advancing during animation");
    if(!finishAction(game))
    {
        check(false, "Action settles");
        return;
    }
    Board before = game.getBoard();
    int prevScore = game.getScore();
    int prevSteps = game.getStep();
    check(!game.loadLevels("missing__gemcrush__file.txt") &&
          sameBoard(before, game.getBoard()) && game.getStep() == prevSteps &&
          game.getScore() == prevScore && game.getLevelId() == 1,
          "Missing file keeps the current game");
    game.restart();
    check(standardLevel(game, 1), "Retry restores level");
    Level single = firstLevel();
    single.id = 5;
    single.maxSteps = 1;
    single.target[BLUE] = 10000;
    game.startGame(single);
    check(game.getLevelId() == 5 && game.getStep() == 1 &&
          !game.isAllClear() && !game.nextLevel(), "Custom single level still supported");
    check(loadCampaign(game) && standardLevel(game, 1), "Reload starts at level 1");
}

// 测试专用。重复采用第一个合法操作，实际调用 moveGem、clickBomb、nextStep。
// 不修改棋盘，不直接设置胜负，不会在普通游玩菜单中给出任何提示。
bool takeTestAction(Game &g)
{
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++)
        {
            Position p = pos(i, j);
            if(g.getGem(p) == BOMB)
                return g.clickBomb(p) && finishAction(g);
        }
    Position a, b;
    return findTestPair(g.getBoard(), true, a, b) &&
           g.moveGem(a, b) && finishAction(g);
}

void testCampaign()
{
    srand(2026);
    Game game(firstLevel());
    if(!loadCampaign(game))
    {
        check(false, "Open and parse five levels");
        return;
    }
    for(int id = 1; id <= MAX_LEVEL; id++)
    {
        printf("\nLevel %d  Steps=%d R=%d Y=%d B=%d G=%d\n", game.getLevelId(),
               game.getStep(), game.getTarget(RED), game.getTarget(YELLOW),
               game.getTarget(BLUE), game.getTarget(GREEN));
        check(standardLevel(game, id), "Correct level data and fresh board");

        int attempts = 0;
        while(game.getStatus() != WIN && attempts < 100)
        {
            attempts++;
            int actions = 0;
            while(game.getStatus() == PLAYING || game.getStatus() == BOMB_ONLY)
            {
                if(++actions > 300 || !takeTestAction(game))
                {
                    check(false, "Every action settles");
                    return;
                }
            }
            if(game.getStatus() == LOSE)
            {
                if(game.nextLevel())
                {
                    check(false, "Loss must not advance");
                    return;
                }
                game.restart();
                if(!standardLevel(game, id))
                {
                    check(false, "Loss retry resets same level");
                    return;
                }
            }
        }
        if(game.getStatus() != WIN)
        {
            check(false, "Test move sequence did not win within 100 tries");
            return;
        }
        printf("Cleared level %d in %d attempt(s). Score %d, steps left %d.\n",
               id, attempts, game.getScore(), game.getStep());
        bool done = true;
        for(int k = RED; k <= GREEN; k++)
            if(game.getTarget((GemType)k) != 0) done = false;
        check(done && game.getPhase() == WAIT_INPUT &&
              game.isAllClear() == (id == MAX_LEVEL), "Win and final-level flag");
        if(id < MAX_LEVEL)
        {
            bool advanced = game.nextLevel();
            check(advanced && game.getLevelId() == id + 1, "Advance exactly one level");
            if(!advanced) return;
        }
    }
    Board before = game.getBoard();
    int score = game.getScore();
    check(!game.nextLevel() && game.isAllClear() && game.getScore() == score &&
          sameBoard(before, game.getBoard()), "No level 6, keep final result");
    game.restart();
    check(standardLevel(game, MAX_LEVEL), "Replay level 5");
}

int main()
{
    srand((unsigned int)time(NULL));
    while(true)
    {
        printf("\n========== GemCrush ==========\n");
        printf("1. Data structure demo\n");
        printf("2. Board demo (raw swaps)\n");
        printf("3. Manual swap (fixed board)\n");
        printf("4. Find matches\n");
        printf("5. Swap rules\n");
        printf("6. Special shapes\n");
        printf("7. Dead board and bombs\n");
        printf("8. Run all Match tests (4-7)\n");
        printf("9. Manual swap (random board)\n");
        printf("10. One round step by step\n");
        printf("11. Run all Eliminate tests\n");
        printf("12. Play campaign (levels 1-5)\n");
        printf("13. Run all Game tests\n");
        printf("14. Replay one cascade\n");
        printf("15. Three-bomb BFS demo\n");
        printf("16. Special clear and bomb tests\n");
        printf("17. Zero-step bomb tests\n");
        printf("18. Level file and restart tests\n");
        printf("19. Play through all five levels (test)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        char input[80], extra;
        int choice;
        if(!fgets(input, sizeof(input), stdin)) return 0;
        if(sscanf(input, "%2d %c", &choice, &extra) != 1)
        {
            printf("Invalid choice!\n");
            continue;
        }

        total = passed = 0;
        switch(choice)
        {
            case 1:
                testSqList();
                testSqStack();
                testCirQueue();
                testQueueCircle();
                testBoundary();
                break;
            case 2: testBoard(); break;
            case 3: testPlay(true); break;
            case 4: testLines(); break;
            case 5: testSwaps(); break;
            case 6: testSpecial(); break;
            case 7: testMoves(); break;
            case 8:
                testLines();
                testSwaps();
                testSpecial();
                testMoves();
                break;
            case 9: testPlay(false); break;
            case 10: demoEliminate(); break;
            case 11: testEliminate(); break;
            case 12: playGame(); break;
            case 13: testGame(); srand((unsigned int)time(NULL)); break;
            case 14: check(cascadeDemo(true), "Cascade replay"); srand((unsigned int)time(NULL)); break;
            case 15: demoBomb(); break;
            case 16: testSpecialClear(); break;
            case 17: testBombGame(); srand((unsigned int)time(NULL)); break;
            case 18: testLevelFile(); srand((unsigned int)time(NULL)); break;
            case 19: testCampaign(); srand((unsigned int)time(NULL)); break;
            case 0: printf("Goodbye!\n"); return 0;
            default: printf("Invalid choice!\n");
        }
        if(total > 0)
            printf("\nResult: %d/%d PASS, %d FAIL\n", passed, total, total - passed);
    }
}

