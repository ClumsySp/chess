#include "raylib.h"

#include "GameState.h"
#include <unordered_map>
#include <iostream>

#define WIDTH 904
#define HEIGHT 904
#define DIMENSION 8
#define SQ_SIZE (WIDTH / DIMENSION)

Color currentColor[] = {WHITE, GRAY};
GameState state;

std::unordered_map<std::string, Texture2D> Images;

void loadImages() {
    std::array<std::string, 12> pieces = {
            "wP", "wR", "wN", "wB", "wQ", "wK",
            "bP", "bR", "bN", "bB", "bQ", "bK"
    };
    for (const auto& piece : pieces) {
        Images[piece] = LoadTexture(("..\\res\\" + piece + ".png").c_str());
    }
}

void drawBoard() {
    for (int r = 0; r < DIMENSION; r++) {
        for (int c = 0; c < DIMENSION; c++) {
            DrawRectangle(r * SQ_SIZE, c * SQ_SIZE,
                          SQ_SIZE, SQ_SIZE,
                          currentColor[(r+c) % 2]);
        }
    }
}

void drawPieces() {
    int texW = Images["bQ"].width;

    for (int r = 0; r < DIMENSION; r++) {
        for (int c = 0; c < DIMENSION; c++) {
            std::string piece = state.board[c][r];
            if (piece != "--") {
                DrawTexture(Images[piece],
                            r * SQ_SIZE + (SQ_SIZE - texW) / 2,
                            c * SQ_SIZE + (SQ_SIZE - texW) / 2,
                            WHITE);
            }
        }
    }
}

int main() {
    InitWindow(WIDTH, HEIGHT, "Chess");
    SetTargetFPS(15);

    loadImages();

    while (!WindowShouldClose()) {
        BeginDrawing();

        drawBoard();
        drawPieces();
        ClearBackground(GRAY);

        EndDrawing();
    }
    CloseWindow();
}

