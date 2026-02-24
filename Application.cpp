#include "Application.h"
#include "imgui/imgui.h"
#include "classes/TicTacToe.h"
#include "classes/Checkers.h"
#include "classes/Othello.h"
#include "classes/Connect4.h"

namespace ClassGame {
        Game *game = nullptr;
        bool gameOver = false;
        int gameWinner = -1;
        bool selectingConnect4Mode = false;
        bool selectingAIPlayer = false;

        // called once at startup to initialize
        void GameStartUp() 
        {
            game = nullptr;
        }

        // called every frame - renders menu, game board, and handles AI updates
        void RenderGame() 
        {
                ImGui::DockSpaceOverViewport();
                ImGui::Begin("Settings");

                if (gameOver) {
                    ImGui::Text("Game Over!");
                    if (gameWinner >= 0) {
                        ImGui::Text("Winner: Player %d", gameWinner + 1);
                    } else {
                        ImGui::Text("Result: Draw!");
                    }
                    if (ImGui::Button("Reset Game")) {
                        game->stopGame();
                        game->setUpBoard();
                        gameOver = false;
                        gameWinner = -1;
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Back to Menu##gameover")) {
                        game->stopGame();
                        delete game;
                        game = nullptr;
                        gameOver = false;
                        gameWinner = -1;
                    }
                }

                if (!game && !selectingConnect4Mode && !selectingAIPlayer) {
                    if (ImGui::Button("Start Tic-Tac-Toe")) {
                        game = new TicTacToe();
                        game->setUpBoard();
                    }
                    if (ImGui::Button("Start Checkers")) {
                        game = new Checkers();
                        game->setUpBoard();
                    }
                    if (ImGui::Button("Start Othello")) {
                        game = new Othello();
                        game->setUpBoard();
                    }
                    if (ImGui::Button("Start Connect-4")) {
                        selectingConnect4Mode = true;
                    }
                }
                else if (!game && selectingConnect4Mode && !selectingAIPlayer) {
                    ImGui::Text("Select Connect-4 Mode:");
                    ImGui::Separator();
                    if (ImGui::Button("vs AI")) {
                        selectingConnect4Mode = false;
                        selectingAIPlayer = true;
                    }
                    if (ImGui::Button("vs Player (2P)")) {
                        Connect4* c4 = new Connect4();
                        c4->setUseAI(false);
                        game = c4;
                        game->setUpBoard();
                        selectingConnect4Mode = false;
                    }
                    ImGui::Separator();
                    if (ImGui::Button("Back")) {
                        selectingConnect4Mode = false;
                    }
                }
                else if (!game && selectingAIPlayer) {
                    ImGui::Text("Select AI Player:");
                    ImGui::Separator();
                    ImGui::TextWrapped("Choose which player the AI will control.");
                    ImGui::Spacing();
                    if (ImGui::Button("AI plays as Player 1 (Red)")) {
                        Connect4* c4 = new Connect4();
                        c4->setUseAI(true);
                        c4->setAIPlayerIndex(0);
                        game = c4;
                        game->setUpBoard();
                        selectingAIPlayer = false;
                    }
                    if (ImGui::Button("AI plays as Player 2 (Yellow)")) {
                        Connect4* c4 = new Connect4();
                        c4->setUseAI(true);
                        c4->setAIPlayerIndex(1);
                        game = c4;
                        game->setUpBoard();
                        selectingAIPlayer = false;
                    }
                    ImGui::Separator();
                    if (ImGui::Button("Back##aiselect")) {
                        selectingAIPlayer = false;
                        selectingConnect4Mode = true;
                    }
                }
                else if (!gameOver && game) {
                    ImGui::Text("Current Player Number: %d", game->getCurrentPlayer()->playerNumber() + 1);
                    ImGui::Text("Current Board State: %s", game->stateString().c_str());
                    ImGui::Separator();
                    if (ImGui::Button("Back to Menu")) {
                        game->stopGame();
                        delete game;
                        game = nullptr;
                        gameOver = false;
                        gameWinner = -1;
                    }
                }
                ImGui::End();

                ImGui::Begin("GameWindow");
                if (game) {
                    if (game->gameHasAI() && (game->getCurrentPlayer()->isAIPlayer() || game->_gameOptions.AIvsAI))
                    {
                        game->updateAI();
                    }
                    game->drawFrame();
                }
                ImGui::End();
        }

        // called at the end of each turn - checks for winner or draw
        void EndOfTurn() 
        {
            Player *winner = game->checkForWinner();
            if (winner)
            {
                gameOver = true;
                gameWinner = winner->playerNumber();
            }
            if (game->checkForDraw()) {
                gameOver = true;
                gameWinner = -1;
            }
        }
}
