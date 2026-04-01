#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

struct Snake {
    int x;
    int y;
    Snake* prev;

    Snake(int xPos, int yPos) : x(xPos), y(yPos), prev(nullptr) {}
};

class SnakeClass {
private:
    Snake* head;
    int appleX, appleY;
public:
    SnakeClass() : head(nullptr), appleX(0), appleY(0) {}

    void add() {
        if (head == nullptr) {
            head = new Snake(5, 5);
            return;
        }
        Snake* s = head;
        while (s->prev != nullptr) {
            s = s->prev;
        }
        s->prev = new Snake(s->x - 1, s->y);
    }

    void moveSnake(int px, int py) {
        if (px == 0 && py == 0)
        {
            return;
        }

        Snake* s = head;
        int X = s->x;
        int Y = s->y;
        s->x += px;
        s->y += py;

        s = s->prev;
        while (s != nullptr) {
            int tempX = s->x;
            int tempY = s->y;
            s->x = X;
            s->y = Y;
            X = tempX;
            Y = tempY;
            s = s->prev;
        }
    }

    void generateApple() {
        appleX = rand() % 25;
        appleY = rand() % 10;

        Snake* s = head;
        while (s != nullptr) {
            if (s->x == appleX && s->y == appleY) {
                generateApple();
                return;
            }
            s = s->prev;
        }
    }

    void game()
    {
        int px = 0, py = 0;
        add();
        generateApple();
        bool while_ = true;
        while (while_) {
            if (_kbhit()) {
                char button = _getch();
                switch (button) {
                case 'w':
                    px = 0;
                    py = -1;
                    break;
                case 'a':
                    px = -1;
                    py = 0;
                    break;
                case 's':
                    px = 0;
                    py = 1;
                    break;
                case 'd':
                    px = 1;
                    py = 0;
                    break;
                default: return;
                }
            }

            Snake* s = head;
            if (s->x == 0 || s->x == 24 || s->y < 0 || s->y == 9) {
                while_ = false;
            }
            else {
                moveSnake(px, py);
            }
            char mas[10][25];
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 25; j++) {
                    mas[i][j] = '.';
                }
            }

            mas[appleY][appleX] = 'o';

            if (head->x == appleX && head->y == appleY) {
                add();
                generateApple();
            }

            while (s != nullptr) {
                if (s->y >= 0 && s->y < 10 && s->x >= 0 && s->x < 25) {
                    mas[s->y][s->x] = '@';
                }
                s = s->prev;
            }


            if (while_ == true) {
                system("cls");
                for (int i = 0; i < 10; i++) {
                    for (int j = 0; j < 25; j++) {
                        cout << mas[i][j];
                    }
                    cout << endl;
                }
                Sleep(150);
            }
            else {
                break;
            }
        }
        system("cls");
        cout << "Вы разбились!";
    }
};

int main()
{
    setlocale(LC_ALL, "Russian");
    SnakeClass s = SnakeClass();
    s.game();
    return 0;
}
