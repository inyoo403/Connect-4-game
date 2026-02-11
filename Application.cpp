#include "Application.h"
#include "imgui/imgui.h"
#include "classes/TicTacToe.h"
#include "classes/Checkers.h"
#include "classes/Othello.h"
#include "classes/Connect4.h"

namespace ClassGame {
        //
        // our global variables
        //
        Game *game = nullptr;
        bool gameOver = false;
        int gameWinner = -1;
        bool selectingConnect4Mode = false;

        //
        // game starting point
        // this is called by the main render loop in main.cpp
        //
        void GameStartUp() 
        {
            game = nullptr;
        }

        //
        // game render loop
        // this is called by the main render loop in main.cpp
        //
        void RenderGame() 
        {
                ImGui::DockSpaceOverViewport();

                //ImGui::ShowDemoWindow();

                ImGui::Begin("Settings");

                if (gameOver) {
                    ImGui::Text("Game Over!");
                    ImGui::Text("Winner: %d", gameWinner);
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
                if (!game && !selectingConnect4Mode) {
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
                } else if (!game && selectingConnect4Mode) {
                    ImGui::Text("Select Connect-4 Mode:");
                    ImGui::Separator();
                    if (ImGui::Button("vs AI")) {
                        Connect4* c4 = new Connect4();
                        c4->setUseAI(true);
                        game = c4;
                        game->setUpBoard();
                        selectingConnect4Mode = false;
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
                } else if (!gameOver) {
                    ImGui::Text("Current Player Number: %d", game->getCurrentPlayer()->playerNumber());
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

        //
        // end turn is called by the game code at the end of each turn
        // this is where we check for a winner
        //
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
