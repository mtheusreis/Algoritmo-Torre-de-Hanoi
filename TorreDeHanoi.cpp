#include <iostream>
#include "raylib.h"
#include "raymath.h"
#include <vector>

typedef struct disco
{
    int height;
    int width;
} DISCO;

typedef struct movimento
{
    int disco;
    int origem;
    int destino;
} MOVIMENTO;

void hanoi(int n, int a, int b, int c, std::vector<MOVIMENTO> &movimento)
{
    MOVIMENTO move;
    if (n == 1)
    {
        move.disco = n - 1;
        move.origem = a;
        move.destino = c;
        movimento.push_back(move);
        return;
    }
    hanoi(n - 1, a, c, b, movimento);
    move.disco = n - 1;
    move.origem = a;
    move.destino = c;
    movimento.push_back(move);
    hanoi(n - 1, b, a, c, movimento);
}

void start(std::vector<MOVIMENTO> &m, std::vector<int> es[], std::vector<DISCO> &discos, int qtdDiscos)
{
    m.clear();
    discos.clear();
    for (int i = 0; i < 3; i++)
    {
        es[i].clear();
    }

    int discHeight = 30;
    int discWidth = 60;
    int step = 30;

    for (int i = 0; i < qtdDiscos; i++)
    {
        DISCO disco;
        disco.width = discWidth + (i * step);
        disco.height = discHeight;
        discos.push_back(disco);
    }

    for (int i = qtdDiscos - 1; i >= 0; i--)
    {
        es[0].push_back(i);
    }

    hanoi(qtdDiscos, 0, 1, 2, m);
}

int main()
{
    const int width = 1200;
    const int height = 750;

    int qtdDiscos = 5;
    int discHeight = 30;
    float timeMove = 0.3f;

    InitWindow(width, height, "Torre de Hanoi");

    std::vector<DISCO> discos;
    std::vector<Color> color = {RED, BLUE, PURPLE, GREEN, YELLOW, ORANGE};
    std::vector<float> hastes;
    std::vector<MOVIMENTO> movimentos;
    std::vector<int> estadoHastes[3];

    start(movimentos, estadoHastes, discos, qtdDiscos);

    float espacamento = (width - 60.0f) / 3.0f;
    for (int i = 0; i < 3; i++)
    {
        float h = 30.0f + (espacamento * (0.5f + i));
        hastes.push_back(h);
    }

    size_t passos = 0;
    float lastTimer = (float)GetTime();

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        float atualTimer = (float)GetTime();

        if (passos < movimentos.size() && (atualTimer - lastTimer >= timeMove))
        {
            MOVIMENTO m = movimentos[passos];

            int discoMovido = estadoHastes[m.origem].back();
            estadoHastes[m.origem].pop_back();

            estadoHastes[m.destino].push_back(discoMovido);

            passos++;
            lastTimer = atualTimer;
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            start(movimentos, estadoHastes, discos, qtdDiscos);
            passos = 0;
            lastTimer = (float)GetTime();
        }

        if (IsKeyPressed(KEY_M))
        {
            qtdDiscos++;
        }

        if (IsKeyPressed(KEY_N))
        {
            qtdDiscos--;
        }

        if (IsKeyDown(KEY_Y))
        {
            timeMove += (float)timeMove * 0.10;
        }

        if (IsKeyDown(KEY_R))
        {
            timeMove -= (float)timeMove * 0.10;
            if (timeMove < 0.00001)
                timeMove = 0.00001;
        }

        BeginDrawing();
        ClearBackground(WHITE);

        DrawText("Torre de Hanoi - Resolução", 10, 10, 20, BLACK);
        DrawText(TextFormat("Movimentos: %d / %d | Discos: %d | Tempo/mv: %f", (int)passos, (int)movimentos.size(), qtdDiscos, timeMove), 10, 36, 18, DARKGRAY);

        DrawRectangle(30, height - 100, width - 60, 20, BROWN);

        DrawRectangle(hastes[0] - 10, 100, 20, height - 200, LIGHTGRAY);
        DrawRectangle(hastes[1] - 10, 100, 20, height - 200, LIGHTGRAY);
        DrawRectangle(hastes[2] - 10, 100, 20, height - 200, LIGHTGRAY);

        for (int h = 0; h < 3; h++)
        {
            for (size_t nivel = 0; nivel < estadoHastes[h].size(); nivel++)
            {
                int idDisco = estadoHastes[h][nivel];
                DISCO d = discos[idDisco];

                float posX = hastes[h] - (d.width / 2.0f);
                float posY = height - (100 + discHeight) - (nivel * discHeight);

                Color corDisco = color[idDisco % color.size()];

                DrawRectangle(posX, posY, d.width, d.height, corDisco);
            }
        }

        EndDrawing();
    }

    CloseWindow();
    
    return 0;
}
