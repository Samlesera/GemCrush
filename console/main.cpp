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
    check(sameBoard(board, expected), "Clear exactly the matched cells");
    match.findMatch(board, list);
    n = e.clearGem(board, list, removed);
    check(n == 0 && sameBoard(board, expected), "No match leaves board alone");
    check(removed[BLUE] == 0 && removed[GREEN] == 0, "Reset totals each round");

    // 最坏情况。每个格子都同时属于横线和竖线。
    for(int i = 0; i < ROW; i++)
        for(int j = 0; j < COL; j++) board.setGem(pos(i, j), RED);
    match.findMatch(board, list);
    n = e.clearGem(board, list, removed);
    Board blank;
    check(n == MAX_SIZE && removed[RED] == MAX_SIZE &&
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

void showGame(const Game &game)
{
    printBoard(game.getBoard());
    printf("Steps: %d  Score: %d  Chain: %d  Blue left: %d  Green left: %d\n",
           game.getStep(), game.getScore(), game.getChain(),
           game.getTarget(BLUE), game.getTarget(GREEN));
    if(game.getStatus() == WIN) printf("You win!\n");
    if(game.getStatus() == LOSE) printf("No moves left. You lose.\n");
}

// 所有输入均在控制台解释。Game 只接收两个坐标。
void playGame()
{
    Game game(firstLevel());
    while(true)
    {
        showGame(game);
        if(game.getStatus() != PLAYING) return;
        printf("Row col W/A/S/D (example: 0 1 S), R restart, Q menu: ");
        char input[80], direction, extra;
        if(!fgets(input, sizeof(input), stdin)) return;
        if(input[0] == 'q' || input[0] == 'Q') return;
        if(input[0] == 'r' || input[0] == 'R')
        {
            game.restart();
            continue;
        }
        Position a;
        if(sscanf(input, "%3d %3d %c %c", &a.row, &a.col, &direction, &extra) != 3)
        {
            printf("Invalid input.\n");
            continue;
        }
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
            printf("Invalid move. No step used.\n");
            continue;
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
                        if(game.getGem(p) == EMPTY && old >= RED && old <= GREEN)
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
            if(beforeSteps == 1) return game.getStatus() == LOSE;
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
          game.getStep() == 20 && game.getScore() == 0 &&
          game.getPhase() == WAIT_INPUT && sameBoard(before, game.getBoard()),
          "Invalid move is free");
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
        printf("12. Play level 1 (Game)\n");
        printf("13. Run all Game tests\n");
        printf("14. Replay one cascade\n");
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
            case 0: printf("Goodbye!\n"); return 0;
            default: printf("Invalid choice!\n");
        }
        if(total > 0)
            printf("\nResult: %d/%d PASS, %d FAIL\n", passed, total, total - passed);
    }
}

