#include "raylib.h" // nitWindow, DrawLine, GetMousePosition 
#include <math.h> // sqrt, pow
#include <stdio.h> // printf, scanf
#include <stdlib.h>
#include <string.h>  

#define MAX_INPUT 16
#define WIDTH 800
#define HEIGHT 600
#define SCALE 40

float parabola(float x, float a, float b, float c) {
    return a*x*x + b*x + c;
}

int main() {
    InitWindow(WIDTH, HEIGHT, "Gráfico de Parábola");
    SetTargetFPS(60);
        // valores predifinios poedm ser alterados ao editar
    char a_str[MAX_INPUT] = "1";
    char b_str[MAX_INPUT] = "-4";
    char c_str[MAX_INPUT] = "3";
    
    int editando = -1;  // -1 = nenhum, 0=a, 1=b, 2=c
    int frames = 0;
    float angulo = 0;
    
    // histórica das últimas 5 posições do mouse (só pra teste, não tem função real no programa)
    Vector2 mouse_history[5] = {0};
    int hist_index = 0;

    while (!WindowShouldClose()) {
        // UPDATE
        frames++;
        angulo += 0.01f;
        
        Vector2 mouse = GetMousePosition();
        mouse_history[hist_index] = mouse;
        hist_index = (hist_index + 1) % 5;
        
        // input handling pra mostrar a edição dos valores 
        int key = GetKeyPressed();  
        if (key) {
            char *target = NULL;
            if (editando == 0) target = a_str;
            else if (editando == 1) target = b_str;
            else if (editando == 2) target = c_str;
            
            if (target) {
                int len = strlen(target);
                if (key == KEY_BACKSPACE) {
                    if (len > 0) target[len-1] = '\0';
                }
                else if (key == KEY_ENTER) {
                    editando = -1;
                }
                else if (len < MAX_INPUT-1) {
                    // tratamento de númerod, entrsda
                    if ((key >= '0' && key <= '9') || key == '-' || key == '.') {
                        target[len] = (char)key;
                        target[len+1] = '\0';
                    }
                }
            }
        }
        
        // clique - sem usar "CheckCollisionPointRec" pq esqueci o nome da função
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (mouse.x >= 20 && mouse.x <= 120) {
                if (mouse.y >= 50 && mouse.y <= 80) editando = 0;
                else if (mouse.y >= 100 && mouse.y <= 130) editando = 1;
                else if (mouse.y >= 150 && mouse.y <= 180) editando = 2;
                else editando = -1;
            } else {
                editando = -1;
            }
        }

        float a = atof(a_str);
        float b = atof(b_str);
        float c = atof(c_str);
        float delta = b*b - 4*a*c;

        // DRAW
        BeginDrawing();
        ClearBackground(GetColor(0xf5f5f5ff));  
        
        // fundo quadriculado suave da impressão de planoi  cartesiano
        for (int i = 0; i < WIDTH; i += SCALE) {
            int x = i + (int)(sin(angulo) * 0);  // remover depois, só testando animação 
            DrawLine(x, 0, x, HEIGHT, GetColor(0xddddddff));
        }
        for (int i = 0; i < HEIGHT; i += SCALE) {
            DrawLine(0, i, WIDTH, i, GetColor(0xddddddff));
        }
        
        // eixos
        DrawLine(0, HEIGHT/2, WIDTH, HEIGHT/2, DARKGRAY);
        DrawLine(WIDTH/2, 0, WIDTH/2, HEIGHT, DARKGRAY);
        
        // setinhas nos eixos (só detalhe pra ficar legal) totalemtne estetico
        DrawTriangle(
            (Vector2){WIDTH-10, HEIGHT/2-5},
            (Vector2){WIDTH-10, HEIGHT/2+5},
            (Vector2){WIDTH-2, HEIGHT/2},
            DARKGRAY
        );
        DrawTriangle(
            (Vector2){WIDTH/2-5, 10},
            (Vector2){WIDTH/2+5, 10},
            (Vector2){WIDTH/2, 2},
            DARKGRAY
        );
        
        // plotar a função, ponto por ponto (sem usar DrawLineEx pq acho que fica mais feio)
        float x_anterior = -10;
        float y_anterior = parabola(x_anterior, a, b, c);
        
        for (float x = -9.99f; x < 10; x += 0.05f) {  // pra suavizar a curva
            float y = parabola(x, a, b, c);
            
            int x1 = WIDTH/2 + (int)(x_anterior * SCALE);
            int y1 = HEIGHT/2 - (int)(y_anterior * SCALE);
            int x2 = WIDTH/2 + (int)(x * SCALE);
            int y2 = HEIGHT/2 - (int)(y * SCALE);
            
            // desenha linha se estiver dentro da tela (mais ou menos)
            if (y1 > 0 && y1 < HEIGHT && y2 > 0 && y2 < HEIGHT) {
                DrawLine(x1, y1, x2, y2, RED);
            }
            
            x_anterior = x;
            y_anterior = y;
        }
        
        // caixas de input pra mostrar que ta editando os valores
        Color box_color = (Color){200, 200, 200, 255};
        Color active_color = (Color){180, 230, 180, 255};  // verdinho quando ativo
        
        DrawRectangle(20, 50, 100, 30, editando == 0 ? active_color : box_color);
        DrawRectangleLines(20, 50, 100, 30, DARKGRAY);
        DrawText("a:", 5, 55, 20, DARKGRAY);
        DrawText(a_str, 25, 55, 20, BLACK);
        
        DrawRectangle(20, 100, 100, 30, editando == 1 ? active_color : box_color);
        DrawRectangleLines(20, 100, 100, 30, DARKGRAY);
        DrawText("b:", 5, 105, 20, DARKGRAY);
        DrawText(b_str, 25, 105, 20, BLACK);
        
        DrawRectangle(20, 150, 100, 30, editando == 2 ? active_color : box_color);
        DrawRectangleLines(20, 150, 100, 30, DARKGRAY);
        DrawText("c:", 5, 155, 20, DARKGRAY);
        DrawText(c_str, 25, 155, 20, BLACK);
        
        // info das raízes
        if (a != 0) {
            if (delta >= 0) {
                float x1 = (-b + sqrt(delta)) / (2*a);
                float x2 = (-b - sqrt(delta)) / (2*a);
                
                int px1 = WIDTH/2 + (int)(x1 * SCALE);
                int px2 = WIDTH/2 + (int)(x2 * SCALE);
                
                // círculo branco com borda preta (mais visível)
                DrawCircle(px1, HEIGHT/2, 6, WHITE);
                DrawCircleLines(px1, HEIGHT/2, 6, BLUE);
                DrawCircle(px2, HEIGHT/2, 6, WHITE);
                DrawCircleLines(px2, HEIGHT/2, 6, BLUE);
                
                // mostra as raízes num cantinho
                DrawText(TextFormat("x' = %.2f", x1), 650, 50, 15, DARKBLUE);
                DrawText(TextFormat("x'' = %.2f", x2), 650, 70, 15, DARKBLUE);
                
                // vértices
                float xv = -b/(2*a);
                float yv = parabola(xv, a, b, c);
                int pxv = WIDTH/2 + (int)(xv * SCALE);
                int pyv = HEIGHT/2 - (int)(yv * SCALE);
                DrawCircle(pxv, pyv, 4, GREEN);
            } else {
                DrawText("Delta negativo :(", 650, 50, 15, RED);

                // mostrador do delta 
                DrawText(TextFormat("Δ = %.2f", delta), 650, 70, 15, MAROON);
            }
        }
        
        // um negocinho besta mostrando onde o mouse tá (para teste de projetos futuros)
        DrawText(TextFormat("mouse: %.0f,%.0f", mouse.x, mouse.y), 20, HEIGHT-40, 15, GRAY);
        
        // fps e contador de frames só pra testar
        DrawText(TextFormat("frame %d", frames), 20, HEIGHT-20, 10, LIGHTGRAY);
        
        // se ficar muito tempo parado, mostra uma dica
        if (frames % 300 == 0 && frames > 0) {
            DrawText("clique nos campos pra editar", 200, HEIGHT-30, 15, GRAY);
        }
        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}