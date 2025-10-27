#include <iostream>
#include <windows.h>
#include <conio.h>

struct Node
{
    int X;
    int Y;
    Node* next;
    Node(int x, int y) : X(x), Y(y), next(nullptr) {};
};

struct Apple
{
    int X;
    int Y;
    Apple() : X((rand() % 18) + 1), Y((rand() % 18) + 1) {};
};

struct Snake
{
    Node* head;
    Node* tail;
    int length = 1;
    Snake() : head(nullptr), tail(nullptr) {};
    void EatApple()
    {
        length++;
        Node* newNode = new Node(tail->X, tail->Y);
        tail->next = newNode;
        tail = newNode;
    }
    void Move(int newX, int newY)
    {

        if (length > 1)
        {
            Node* current = head;
            Node* prev = nullptr;
            while (current->next != nullptr) 
            {
                prev = current;
                current = current->next;
            }
            tail = prev;
            tail->next = nullptr;
            delete current;
            Node* newHead = new Node(newX, newY);
            newHead->next = head;
            head = newHead;
        }
        else 
        {
            head->X = newX;
            head->Y = newY;
        }
    }
};

volatile int mapX = 20;
volatile int mapY = 20;

void UpdateMap(Snake* snake, char direction, Apple* apple)
{
    system("cls");
    int newHeadX = snake->head->X;
    int newHeadY = snake->head->Y;
    switch (direction)
    {
        case 'w': 
        {
            newHeadX--; break; 
        }
        case 'a': 
        {
            newHeadY--; break;
        }
        case 's': 
        { 
            newHeadX++; break; 
        }
        case 'd': 
        {
            newHeadY++; break;
        }
    }
    if (newHeadX == apple->X && newHeadY == apple->Y) 
    {
        snake->EatApple();
        bool appleOnSnake;
        do 
        {
            apple->X = (rand() % 18) + 1;
            apple->Y = (rand() % 18) + 1;
            appleOnSnake = false;
            Node* current = snake->head;
            while (current != nullptr) 
            {
                if (current->X == apple->X && current->Y == apple->Y) 
                {
                    appleOnSnake = true;
                    break;
                }
                current = current->next;
            }
        } while (appleOnSnake);
    }
    else 
    {
        snake->Move(newHeadX, newHeadY);
    }
    for (int i = 0; i < mapX; i++)
    {
        for (int j = 0; j < mapY; j++)
        {
            if (i == 0 || j == 0 || i == mapX - 1 || j == mapY - 1)
            {
                std::cout << "# ";
            }
            else if (i == apple->X && j == apple->Y)
            {
                std::cout << "+ ";
            }
            else
            {
                bool isSnake = false;
                Node* currentNode = snake->head;
                while (currentNode != nullptr)
                {
                    if (currentNode->X == i && currentNode->Y == j)
                    {
                        if (currentNode == snake->head)
                        {
                            std::cout << "0 ";
                        }
                        else
                        {
                            std::cout << "* ";
                        }
                        isSnake = true;
                        break;
                    }
                    currentNode = currentNode->next;
                }
                if (!isSnake)
                {
                    std::cout << "  ";
                }
            }
        }
        std::cout << std::endl;
    }
}

int main()
{
    bool game = true;
    char direction = 'd';
    srand(time(NULL));
    Snake* snake = new Snake;
    snake->head = new Node(10, 10);
    snake->tail = snake->head;
    Apple* apple = new Apple();
    while (game)
    {
        UpdateMap(snake, direction, apple);
        if (_kbhit())
        {
            char dr = _getch();
            if ((dr == 'w' && direction != 's') || (dr == 's' && direction != 'w') || (dr == 'a' && direction != 'd') || (dr == 'd' && direction != 'a')) 
            {
                direction = dr;
            }
        }
        if (snake->head->X <= 0 || snake->head->X >= mapX - 1 || snake->head->Y <= 0 || snake->head->Y >= mapY - 1)
        {
            game = false;
            std::cout << "\nGame over";
        }
        Node* current = snake->head->next;
        int checked = 0;
        while (current != nullptr)
        {
            checked++;

            if (checked > 2 && snake->length >= 4 && snake->head->X == current->X && snake->head->Y == current->Y)
            {
                game = false;
                std::cout << "\nGame over";
            }
            current = current->next;
        }
        Sleep(100);
    }
    delete snake;
    delete apple;

    return 0;
}