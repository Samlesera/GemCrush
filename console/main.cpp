#include <stdio.h>
#include "../core/DataStructure.h"

void testSqList()
{
    printf("===== SeqList Test =====\n");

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

void testSqStack()
{
    printf("\n===== SeqStack Test =====\n");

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

int main()
{
    testSqList();

    testSqStack();

    testCirQueue();

    testQueueCircle();

    testBoundary();

    return 0;
}

