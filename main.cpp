#define THIRTEEN_IMPLEMENTATION
#include "thirteen.h"
#include <vector>
#include <math.h>
#include <algorithm>
#include <string>

// --- ARCHITECTURE: THE ROAD SEGMENT ---
struct Segment {
    int index;
    float curve;
    uint32_t color;
};

std::vector<Segment> road;
const int SEG_L = 200; // Segment Length
float playerX = 0;
float playerZ = 0;
float playerSpeed = 0;

// --- TRACK DESIGNER ---
void BuildTrack() {
    for (int i = 0; i < 5000; i++) {
        Segment s;
        s.index = i;
        // Design: Straight, then Right, then Hard Left
        if (i > 100 && i < 300) s.curve = 0.4f;
        else if (i > 500 && i < 700) s.curve = -1.2f;
        else s.curve = 0;

        s.color = (i / 3) % 2 == 0 ? 0xFF333333 : 0xFF424242;
        road.push_back(s);
    }
}

// --- RENDERING ENGINE ---
void Render(int w, int h) {
    uint8_t* pixels = Thirteen::GetPixels();
    int horizon = h / 2;
    
    int startSeg = (int)(playerZ / SEG_L);
    float xOffset = 0;
    float dx = 0;

    // Background Sky
    for(int i=0; i < w * horizon * 4; i+=4) {
        pixels[i]=135; pixels[i+1]=206; pixels[i+2]=235;
    }

    // Road Rendering (Bottom to Top)
    for (int y = h - 1; y >= horizon; y--) {
        float dy = (float)y - horizon;
        if (dy == 0) dy = 1;
        float z = 1500.0f / dy; 

        int segIdx = (startSeg + (int)(z / SEG_L)) % road.size();
        Segment& s = road[segIdx];

        // Cumulative Curve math
        dx += s.curve * 0.01f;
        xOffset += dx;

        float xMid = (w / 2.0f) + xOffset - (playerX * (2000.0f / z));
        float rW = 2000.0f / z;

        for (int x = 0; x < w; x++) {
            int idx = (y * w + x) * 4;
            float dist = abs(x - xMid);
            if (dist < rW) {
                pixels[idx] = (s.color >> 16) & 0xFF;
                pixels[idx+1] = (s.color >> 8) & 0xFF;
                pixels[idx+2] = s.color & 0xFF;
            } else {
                pixels[idx+1] = (s.index % 6 < 3) ? 120 : 160; // Grass
            }
        }
    }
}

int main() {
    if (!Thirteen::Init(640, 480, "OutRun Clone - CleverBoy")) return 1;
    BuildTrack();

    while (Thirteen::Update()) {
        if (Thirteen::IsKeyDown(SDL_SCANCODE_LEFT))  playerX -= 0.05f;
        if (Thirteen::IsKeyDown(SDL_SCANCODE_RIGHT)) playerX += 0.05f;
        if (Thirteen::IsKeyDown(SDL_SCANCODE_UP))    playerSpeed = std::min(playerSpeed + 2.0f, 150.0f);
        else                                        playerSpeed = std::max(playerSpeed - 1.0f, 0.0f);

        playerZ += playerSpeed;
        Render(Thirteen::GetWidth(), Thirteen::GetHeight());
    }
    return 0;
}