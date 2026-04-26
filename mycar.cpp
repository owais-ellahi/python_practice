#include "raylib.h"
#include <vector>
#include <string>
#include <cmath>

using namespace std;

// ================================
// WORLD SIZE — Badi Duniya
// ================================
#define WORLD_W   3000   // Duniya ki chaudai
#define WORLD_H   3000   // Duniya ki lambai
#define SCREEN_W   800
#define SCREEN_H   600

// ================================
// CAMERA — Player ke saath chalti hai
// ================================
// Raylib mein Camera2D built-in hai!

// ================================
// BUILDING — Duniya mein obstacles
// ================================
struct Building {
    Rectangle rect;   // Building ki position aur size
    Color color;      // Rang
};

// ================================
// TREE
// ================================
struct Tree {
    float x, y;       // Position
};

// ================================
// PLAYER CAR
// ================================
class PlayerCar {
public:
    float x, y;          // World mein position
    float speed;         // Speed
    float angle;         // Car kis taraf muh kar rahi hai (degrees)
    Color color;

    PlayerCar() {
        x = WORLD_W / 2;   // Duniya ke beech mein start karo
        y = WORLD_H / 2;
        speed = 0;
        angle = 0;
        color = RED;
    }

    void Update() {
        // ================================
        // GTA STYLE MOVEMENT
        // W = Aage, S = Peeche
        // A = Left turn, D = Right turn
        // ================================

        // Turn karo
        if (IsKeyDown(KEY_A)) angle -= 3.0f;
        if (IsKeyDown(KEY_D)) angle += 3.0f;

        // Speed control
        if (IsKeyDown(KEY_W)) {
            speed += 0.2f;                    // Accelerate
            if (speed > 8.0f) speed = 8.0f;  // Max speed
        } else if (IsKeyDown(KEY_S)) {
            speed -= 0.3f;                    // Brake / Reverse
            if (speed < -3.0f) speed = -3.0f;
        } else {
            // Koi button nahi daba — dheeray dheeray rukjao (friction)
            if (speed > 0) speed -= 0.1f;
            if (speed < 0) speed += 0.1f;
            if (fabs(speed) < 0.1f) speed = 0; // Bilkul rok do
        }

        // Angle ke hisaab se move karo (trigonometry)
        float radians = angle * DEG2RAD;  // Degrees ko radians mein
        float newX = x + cos(radians) * speed;
        float newY = y + sin(radians) * speed;

        // World boundary check — duniya se bahar mat jao
        if (newX > 20 && newX < WORLD_W - 20) x = newX;
        if (newY > 20 && newY < WORLD_H - 20) y = newY;
    }

    // Car ki rectangle (collision ke liye)
    Rectangle GetRect() {
        return {x - 25, y - 40, 50, 80};
    }

    void Draw() {
        // Rotated car draw karo
        Rectangle carRect = {x, y, 50, 80};
        Vector2 origin = {25, 40};  // Car ka center point

        // Car body (rotated)
        DrawRectanglePro(carRect, origin, angle + 90, color);

        // Windshield (rotated bhi)
        Rectangle windRect = {x, y - 10, 30, 25};
        DrawRectanglePro(windRect, {15, 30}, angle + 90, SKYBLUE);
    }
};

// ================================
// WORLD — Sari cheezein yahan hain
// ================================
class World {
public:
    vector<Building> buildings;
    vector<Tree> trees;

    World() {
        MakeBuildings();
        MakeTrees();
    }

    void MakeBuildings() {
        // ================================
        // Manually buildings banao alag alag jagah
        // ================================

        // Top left area — city block
        buildings.push_back({{100,  100,  200, 150}, DARKGRAY});
        buildings.push_back({{350,  100,  180, 200}, GRAY});
        buildings.push_back({{100,  300,  150, 180}, BROWN});

        // Top right area
        buildings.push_back({{2000, 100,  200, 200}, DARKGRAY});
        buildings.push_back({{2300, 150,  250, 180}, GRAY});
        buildings.push_back({{2600, 100,  180, 220}, BROWN});

        // Bottom left
        buildings.push_back({{100,  2500, 200, 180}, DARKGRAY});
        buildings.push_back({{350,  2600, 150, 200}, GRAY});

        // Bottom right
        buildings.push_back({{2500, 2500, 200, 200}, DARKGRAY});
        buildings.push_back({{2200, 2600, 180, 150}, BROWN});

        // Beech mein kuch buildings
        buildings.push_back({{1200, 800,  200, 200}, DARKBLUE});
        buildings.push_back({{1600, 800,  180, 250}, DARKPURPLE});
        buildings.push_back({{1200, 1200, 250, 180}, DARKGREEN});
        buildings.push_back({{1600, 1300, 200, 200}, MAROON});

        // Gas station
        buildings.push_back({{800,  1400, 120, 100}, YELLOW});

        // Shop
        buildings.push_back({{1000, 600,  150, 120}, ORANGE});
    }

    void MakeTrees() {
        // Trees duniya mein scattered hain
        // Road ke kinaron pe aur parks mein
        float treeSpots[][2] = {
            {500,  200},  {700,  300},  {900,  200},
            {500,  500},  {200,  800},  {400,  1000},
            {2500, 500},  {2700, 400},  {2800, 700},
            {200,  2000}, {400,  2200}, {300,  2400},
            {2600, 2000}, {2800, 2200}, {2700, 2400},
            {1500, 400},  {1500, 500},  {1500, 600},  // Park
            {1400, 400},  {1600, 400},
            {700,  1600}, {800,  1800}, {700,  2000},
            {1800, 600},  {1900, 800},  {2000, 700},
        };

        for (auto& spot : treeSpots) {
            trees.push_back({spot[0], spot[1]});
        }
    }

    // ================================
    // ROADS — Simple rectangles
    // ================================
    void DrawRoads() {
        // Main horizontal road (beech mein)
        DrawRectangle(0, WORLD_H/2 - 40, WORLD_W, 80, GRAY);

        // Main vertical road (beech mein)
        DrawRectangle(WORLD_W/2 - 40, 0, 80, WORLD_H, GRAY);

        // Road markings — horizontal
        for (int x = 0; x < WORLD_W; x += 120) {
            DrawRectangle(x, WORLD_H/2 - 5, 60, 10, YELLOW);
        }

        // Road markings — vertical
        for (int y = 0; y < WORLD_H; y += 120) {
            DrawRectangle(WORLD_W/2 - 5, y, 10, 60, YELLOW);
        }

        // Side roads
        DrawRectangle(0, 800, WORLD_W/2 - 40, 60, GRAY);
        DrawRectangle(WORLD_W/2 + 40, 2000, WORLD_W, 60, GRAY);
        DrawRectangle(700, 0, 60, WORLD_H/2, GRAY);
        DrawRectangle(2200, WORLD_H/2, 60, WORLD_H/2, GRAY);
    }

    void Draw() {
        // Grass background
        DrawRectangle(0, 0, WORLD_W, WORLD_H, DARKGREEN);

        // Roads
        DrawRoads();

        // Buildings
        for (auto& b : buildings) {
            DrawRectangleRec(b.rect, b.color);
            // Building ke upar dark outline
            DrawRectangleLinesEx(b.rect, 3, BLACK);

            // Windows banao building pe
            for (int wx = b.rect.x + 15; wx < b.rect.x + b.rect.width - 20; wx += 30) {
                for (int wy = b.rect.y + 15; wy < b.rect.y + b.rect.height - 20; wy += 30) {
                    DrawRectangle(wx, wy, 15, 15, YELLOW);
                }
            }
        }

        // Trees
        for (auto& t : trees) {
            DrawCircle(t.x, t.y, 20, DARKGREEN);  // Patta
            DrawCircle(t.x, t.y, 12, GREEN);       // Andar
            DrawRectangle(t.x - 4, t.y + 15, 8, 20, BROWN);  // Tana
        }
    }

    // Collision check player ke saath
    bool CollidesWithBuilding(Rectangle playerRect) {
        for (auto& b : buildings) {
            if (CheckCollisionRecs(playerRect, b.rect)) {
                return true;
            }
        }
        return false;
    }
};

// ================================
// MINIMAP — Chota map corner mein
// ================================
void DrawMinimap(PlayerCar& player) {
    int mapX = SCREEN_W - 160;
    int mapY = 10;
    int mapW = 150;
    int mapH = 150;

    // Map background
    DrawRectangle(mapX, mapY, mapW, mapH, Fade(BLACK, 0.7f));
    DrawRectangleLines(mapX, mapY, mapW, mapH, WHITE);

    // Player ka dot minimap pe
    float dotX = mapX + (player.x / WORLD_W) * mapW;
    float dotY = mapY + (player.y / WORLD_H) * mapH;
    DrawCircle(dotX, dotY, 4, RED);

    DrawText("MAP", mapX + 55, mapY + 135, 12, WHITE);
}

// ================================
// HUD — Screen pe info
// ================================
void DrawHUD(PlayerCar& player, int score) {
    // Speed meter
    float displaySpeed = fabs(player.speed) * 20; // 0-160 kmh
    DrawText(("Speed: " + to_string((int)displaySpeed) + " km/h").c_str(),
             10, 10, 20, WHITE);

    // Score
    DrawText(("Score: " + to_string(score)).c_str(), 10, 35, 20, WHITE);

    // Controls reminder
    DrawText("W/S = Aage Peeche  |  A/D = Turn  |  ESC = Quit",
             10, SCREEN_H - 25, 16, LIGHTGRAY);

    // Position (debug ke liye)
    DrawText(("Pos: " + to_string((int)player.x) + ", " +
              to_string((int)player.y)).c_str(),
             10, 60, 16, GRAY);
}

// ================================
// MAIN
// ================================
int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Open World Car Game");
    SetTargetFPS(60);

    // Player
    PlayerCar player;

    // World
    World world;

    // Camera setup
    Camera2D camera = {0};
    camera.target   = {player.x, player.y};  // Camera player ko dekhe
    camera.offset   = {SCREEN_W/2.0f, SCREEN_H/2.0f};  // Screen ke beech mein
    camera.rotation = 0.0f;
    camera.zoom     = 1.0f;                   // Zoom level

    int score = 0;
    float scoreTimer = 0;

    while (!WindowShouldClose()) {

        float dt = GetFrameTime(); // Delta time

        // ================================
        // UPDATE
        // ================================
        float oldX = player.x, oldY = player.y;
        player.Update();

        // Building collision — agar takraye to wapas jao
        if (world.CollidesWithBuilding(player.GetRect())) {
            player.x = oldX;
            player.y = oldY;
            player.speed = -player.speed * 0.3f; // Bounce back
        }

        // Camera player ke saath chalti rahe
        camera.target = {player.x, player.y};

        // Zoom — Q se zoom in, E se zoom out
        if (IsKeyDown(KEY_Q)) camera.zoom += 0.02f;
        if (IsKeyDown(KEY_E)) camera.zoom -= 0.02f;
        if (camera.zoom > 2.0f) camera.zoom = 2.0f;
        if (camera.zoom < 0.3f) camera.zoom = 0.3f;

        // Score — chalne se badhta hai
        scoreTimer += dt;
        if (scoreTimer > 1.0f && fabs(player.speed) > 1.0f) {
            score += (int)(fabs(player.speed) * 2);
            scoreTimer = 0;
        }

        // ================================
        // DRAW
        // ================================
        BeginDrawing();
        ClearBackground(BLACK);

        // World draw karo camera ke saath
        BeginMode2D(camera);
            world.Draw();   // Pehle world
            player.Draw();  // Phir player upar
        EndMode2D();

        // HUD aur Minimap — camera ke baad (screen pe fixed rahe)
        DrawHUD(player, score);
        DrawMinimap(player);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
