
#include "raylib.h"
#include "Blackjack.h"
#include "Button.h"
#include "CardRenderer.h"
#include "CardAnimation.h"

void DrawCenteredText(const char* text,
                      int y, int size, Color color)
{
    int width = MeasureText(text, size);

    DrawText(text,
             (GetScreenWidth() - width) / 2,
             y, size, color);
}

int main()
{
    InitWindow(800, 600, "Blackjack");
    SetTargetFPS(60);

    Blackjack game;

    Button hitButton(100, 500, 180, 55, "HIT");
    Button standButton(310, 500, 180, 55, "STAND");
    Button restartButton(520, 500, 180, 55, "NEW ROUND");

    float dealerTimer = 0.0f;
    float dealerDelay = 0.7f;

    CardAnimation animation;
    Card animatedCard;

    bool animatingDealer = false;

    Vector2 deckPosition = {690, 110};

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        animation.Update(dt);

        // Player input
        if (game.GetState() == GameState::PLAYER_TURN &&
            !animation.IsPlaying())
        {
            if (hitButton.IsClicked() ||
                IsKeyPressed(KEY_SPACE))
            {
                game.Hit();

                const auto& cards =
                    game.GetPlayer().GetCards();

                animatedCard = cards.back();
                animatingDealer = false;

                int count = (int)cards.size();

                animation.Play(
                    deckPosition,
                    GetCardPosition(count, count - 1, 330)
                );
            }
            else if (standButton.IsClicked() ||
                     IsKeyPressed(KEY_S))
            {
                game.Stand();
            }
        }

        // Dealer turn
        if (game.GetState() == GameState::DEALER_TURN &&
            !animation.IsPlaying())
        {
            dealerTimer += dt;

            if (dealerTimer >= dealerDelay)
            {
                int before =
                    game.GetDealer().GetCards().size();

                game.DealerTurn();

                const auto& cards =
                    game.GetDealer().GetCards();

                int after = (int)cards.size();

                if (after > before)
                {
                    animatedCard = cards.back();
                    animatingDealer = true;

                    animation.Play(
                        deckPosition,
                        GetCardPosition(after, after - 1, 110)
                    );
                }

                dealerTimer = 0.0f;
            }
        }
        else
        {
            dealerTimer = 0.0f;
        }

        // Restart
        if (game.GetState() == GameState::ROUND_OVER &&
            !animation.IsPlaying())
        {
            if (restartButton.IsClicked() ||
                IsKeyPressed(KEY_R))
            {
                game.StartRound();
                dealerTimer = 0.0f;
            }
        }

        bool playerTurn =
            game.GetState() == GameState::PLAYER_TURN;

        bool roundOver =
            game.GetState() == GameState::ROUND_OVER;

        bool isAnimating = animation.IsPlaying();

        BeginDrawing();

        ClearBackground(Color{16, 74, 50, 255});

        DrawRectangleLinesEx(
            Rectangle{15, 15, 770, 570},
            2, GOLD
        );

        DrawCenteredText("BLACKJACK", 25, 35, GOLD);
        // Session statistics
        DrawText(
            TextFormat("Wins: %d", game.GetWins()),
            30, 80, 20, GREEN
        );

        DrawText(
            TextFormat("Losses: %d", game.GetLosses()),
            30, 105, 20, RED
        );

        DrawText(
            TextFormat("Draws: %d", game.GetDraws()),
            30, 130, 20, WHITE
        );

        DrawText(
            TextFormat("Rounds: %d", game.GetRounds()),
            30, 165, 20, WHITE
        );

        DrawText(
            TextFormat("Win Rate: %.1f%%", game.GetWinRate()),
            30, 190, 20, GOLD
        );

        // Draw deck
        DrawHiddenCard(deckPosition.x + 6,
                       deckPosition.y + 6);

        DrawHiddenCard(deckPosition.x + 3,
                       deckPosition.y + 3);

        DrawHiddenCard(deckPosition.x,
                       deckPosition.y);

        // Dealer
        if (playerTurn)
        {
            DrawCenteredText("Dealer: ?", 80, 25, WHITE);
        }
        else
        {
            DrawCenteredText(
                TextFormat("Dealer: %d",
                    game.GetDealer().GetValue()),
                80, 25, WHITE
            );
        }

        DrawHand(
            game.GetDealer(), 110, playerTurn,
            isAnimating && animatingDealer
        );

        // Status
        if (isAnimating)
        {
            DrawCenteredText(
                "Dealing...", 250, 25, GOLD
            );
        }
        else if (roundOver)
        {
            DrawCenteredText(
                game.GetResult().c_str(),
                250, 30, YELLOW
            );
        }
        else if (playerTurn)
        {
            DrawCenteredText(
                "Your turn", 250, 25, WHITE
            );
        }
        else
        {
            DrawCenteredText(
                "Dealer's turn", 250, 25, GOLD
            );
        }

        // Player
        DrawCenteredText(
            TextFormat("Player: %d",
                game.GetPlayer().GetValue()),
            300, 25, WHITE
        );

        DrawHand(
            game.GetPlayer(), 330, false,
            isAnimating && !animatingDealer
        );

        // Draw moving card
        if (isAnimating)
        {
            Vector2 pos = animation.GetPosition();

            DrawCard(animatedCard, pos.x, pos.y);
        }

        // Buttons
        hitButton.Draw(playerTurn && !isAnimating);
        standButton.Draw(playerTurn && !isAnimating);
        restartButton.Draw(roundOver && !isAnimating);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
