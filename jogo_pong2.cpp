
#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cmath>

using namespace std;

const int WIDTH = 60;
const int HEIGHT = 99;
const int WIN_SCORE = 10;

const float FRAME_TIME = 1.0f / 60.0f;

const float PLAYER_SPEED = 45.0f;
const float AI_SPEED = 15.0f;
const float BALL_SPEED = 99.0f;

float player1Y = HEIGHT / 5.0f - 2;
float player2Y = HEIGHT / 5.0f - 2;

float ballX = WIDTH / 2.0f;
float ballY = HEIGHT / 2.0f;

float ballDX = 1.0f;
float ballDY = 0.65f;

int score1 = 0;
int score2 = 0;

bool running = true;
bool paused = false;

HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

void gotoXY(int x, int y) {
    COORD position;
    position.X = x;
    position.Y = y;

    SetConsoleCursorPosition(consoleHandle, position);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursor;
    cursor.dwSize = 100;
    cursor.bVisible = false;

    SetConsoleCursorInfo(consoleHandle, &cursor);
}

void setupConsole() {
    system("mode con cols=65 lines=32");
    hideCursor();
}

void draw() {
    gotoXY(0, 0);

    cout << "===================== PONG =====================\n";
    cout << " PLAYER: " << score1
         << "                 IA: " << score2 << "   \n";

    for (int y = 0; y < HEIGHT; y++) {
        cout << "|";

        for (int x = 0; x < WIDTH; x++) {

            if (x == (int)ballX && y == (int)ballY)
                cout << "O";

            else if (x == 2 &&
                     y >= (int)player1Y &&
                     y < (int)player1Y + 4)
                cout << "#";

            else if (x == WIDTH - 3 &&
                     y >= (int)player2Y &&
                     y < (int)player2Y + 4)
                cout << "#";

            else if (x == WIDTH / 2)
                cout << ":";

            else
                cout << " ";
        }

        cout << "|\n";
    }

    cout << "============================================================\n";
    cout << " W / S: MOVIMENTAR | P: PAUSAR | R: REINICIAR | ESC: SAIR\n";

    if (paused)
        cout << "\n                  JOGO PAUSADO!";
    else
        cout << "                                      ";

    cout.flush();
}

void resetBall() {
    ballX = WIDTH / 2.0f;
    ballY = HEIGHT / 2.0f;

    ballDX = (rand() % 2 == 0) ? 1.0f : -1.0f;
    ballDY = (rand() % 2 == 0) ? 0.65f : -0.65f;

    Sleep(400);
}

void resetGame() {
    score1 = 0;
    score2 = 0;

    player1Y = HEIGHT / 2.0f - 2;
    player2Y = HEIGHT / 2.0f - 2;

    resetBall();

    paused = false;
}

void playerMovement(float dt) {

    if (GetAsyncKeyState('W') & 0x8000)
        player1Y -= PLAYER_SPEED * dt;

    if (GetAsyncKeyState('S') & 0x8000)
        player1Y += PLAYER_SPEED * dt;

    player1Y = max(0.0f, min(player1Y, HEIGHT - 4.0f));
}

void updateAI(float dt) {

    float center = player2Y + 2.0f;
    float difference = ballY - center;

    if (difference > 1.0f)
        player2Y += AI_SPEED * dt;

    else if (difference < -1.0f)
        player2Y -= AI_SPEED * dt;

    player2Y = max(0.0f, min(player2Y, HEIGHT - 4.0f));
}

void input() {

    if (GetAsyncKeyState('P') & 1)
        paused = !paused;

    if (GetAsyncKeyState('R') & 1)
        resetGame();

    if (GetAsyncKeyState(VK_ESCAPE) & 1)
        running = false;
}

void updateBall(float dt) {

    ballX += ballDX * BALL_SPEED * dt;
    ballY += ballDY * BALL_SPEED * dt;

    // PAREDES
    if (ballY <= 1) {
        ballY = 1;
        ballDY = fabs(ballDY);
    }

    if (ballY >= HEIGHT - 2) {
        ballY = HEIGHT - 2;
        ballDY = -fabs(ballDY);
    }

    // JOGADOR
    if (ballDX < 0 &&
        ballX <= 3 &&
        ballX >= 2 &&
        ballY >= player1Y - 0.5f &&
        ballY <= player1Y + 4.5f) {

        ballDX = fabs(ballDX);
    }

    // IA
    if (ballDX > 0 &&
        ballX >= WIDTH - 4 &&
        ballX <= WIDTH - 3 &&
        ballY >= player2Y - 0.5f &&
        ballY <= player2Y + 4.5f) {

        ballDX = -fabs(ballDX);
    }

    // PONTO IA
    if (ballX <= 0) {
        score2--;
        resetBall();
    }

    // PONTO JOGADOR
    if (ballX >= WIDTH - 1) {
        score1++;
        resetBall();
    }
}

bool gameOver() {
    return score1 >= WIN_SCORE || score2 >= WIN_SCORE;
}

void showWinner() {

    system("cls");

    cout << "\n\n";
    cout << "====================================\n";
    cout << "             GAME OVER              \n";
    cout << "====================================\n\n";

    if (score1 >= WIN_SCORE)
        cout << "          JOGADOR VENCEU!\n";
    else
        cout << "          A IA VENCEU!\n";

    cout << "\n       RESULTADO FINAL\n";
    cout << "          " << score1 << " - " << score2 << "\n";

    cout << "\n====================================\n";
    cout << " R - JOGAR NOVAMENTE\n";
    cout << " ESC - SAIR\n";

    while (true) {

        if (GetAsyncKeyState('R') & 1) {
            resetGame();
            return;
        }

        if (GetAsyncKeyState(VK_ESCAPE) & 1) {
            running = false;
            return;
        }

        Sleep(20);
    }
}

void showMenu() {

    system("cls");

    cout << "\n\n";
    cout << "====================================\n";
    cout << "              P O N G               \n";
    cout << "====================================\n\n";

    cout << "          1 - JOGAR\n";
    cout << "          2 - SAIR\n\n";

    cout << "====================================\n";
    cout << "       MODO: JOGADOR VS IA\n";

    while (true) {

        if (GetAsyncKeyState('1') & 1)
            return;

        if (GetAsyncKeyState('2') & 1) {
            running = false;
            return;
        }

        Sleep(20);
    }
}

int main() {

    srand((unsigned)time(0));

    setupConsole();

    showMenu();

    if (!running)
        return 0;

    LARGE_INTEGER frequency, previous, current;

    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&previous);

    float accumulator = 0.0f;

    while (running) {

        QueryPerformanceCounter(&current);

        float dt = (float)(current.QuadPart - previous.QuadPart)
                   / frequency.QuadPart;

        previous = current;

        dt = min(dt, 0.05f);

        input();

        if (!paused) {
            playerMovement(dt);
            updateAI(dt);
            updateBall(dt);
        }

        if (gameOver()) {
            showWinner();
            continue;
        }

        draw();

        Sleep(1);
    }

    system("cls");
    cout << "Obrigado por jogar PONG!\n";

    return 0;
}
