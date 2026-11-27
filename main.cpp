#include "raylib.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {
constexpr int WORLD_W = 320;
constexpr int WORLD_H = 180;
constexpr int PANEL_H = 136;
constexpr int COLS = 12;
constexpr int ROWS = 2;
constexpr int PAGE_ITEMS = COLS * ROWS;
constexpr float SIM_STEP = 1.0f / 30.0f;

enum class Behavior : uint8_t { Solid, Powder, Liquid, Gas, Fire };
struct Material {
    std::string name;
    Color color;
    Behavior behavior;
    float density;
    uint8_t hardness;
    bool flammable;
};
struct Cell { uint16_t id = 0; uint8_t life = 0; };

std::vector<Material> MakeMaterials() {
    std::vector<Material> m;
    auto add = [&](const char* n, Color c, Behavior b, float d, int h, bool f=false) {
        m.push_back({n,c,b,d,(uint8_t)std::clamp(h,0,255),f});
    };
    add("Empty", BLANK, Behavior::Solid,0,0);
    add("Stone",{126,130,139,255},Behavior::Solid,3.2f,230);
    add("Wood",{151,99,55,255},Behavior::Solid,0.8f,90,true);
    add("Metal",{163,174,188,255},Behavior::Solid,7.8f,245);
    add("Sand",{220,194,126,255},Behavior::Powder,1.6f,35);
    add("Water",{38,158,229,255},Behavior::Liquid,1.0f,0);
    add("Fire",{255,119,25,255},Behavior::Fire,0.1f,0);
    add("Uranium",{104,195,77,255},Behavior::Solid,19.0f,220);
    add("Ice",{155,222,255,255},Behavior::Solid,0.9f,70);
    add("Glass",{174,220,235,230},Behavior::Solid,2.5f,40);
    add("Lava",{244,72,20,255},Behavior::Liquid,2.8f,0);
    add("Steam",{205,216,224,180},Behavior::Gas,0.1f,0);
    add("Smoke",{93,98,107,190},Behavior::Gas,0.1f,0);
    add("Oil",{83,68,40,255},Behavior::Liquid,0.8f,0,true);
    add("Coal",{48,50,55,255},Behavior::Powder,1.4f,45,true);
    add("Gold",{240,190,45,255},Behavior::Solid,19.3f,230);
    add("Copper",{184,105,62,255},Behavior::Solid,8.9f,170);
    add("Iron",{124,136,148,255},Behavior::Solid,7.8f,220);
    add("Rubber",{48,49,53,255},Behavior::Solid,1.1f,50,true);
    add("Plastic",{221,105,181,255},Behavior::Solid,1.0f,55,true);
    add("Concrete",{153,153,149,255},Behavior::Solid,2.4f,190);
    add("Brick",{174,80,62,255},Behavior::Solid,1.9f,140);
    add("Snow",{239,246,255,255},Behavior::Powder,0.3f,15);
    add("Salt",{235,235,224,255},Behavior::Powder,2.2f,35);
    add("Acid",{120,230,80,255},Behavior::Liquid,1.1f,0);
    add("Magma",{238,63,20,255},Behavior::Liquid,3.0f,0);
    add("Charcoal",{63,55,49,255},Behavior::Powder,0.7f,30,true);
    add("Grass",{63,169,65,255},Behavior::Solid,0.5f,18,true);
    add("Leaves",{53,142,50,255},Behavior::Powder,0.3f,12,true);
    add("Flower",{230,91,168,255},Behavior::Solid,0.2f,5,true);
    add("Mushroom",{190,103,76,255},Behavior::Solid,0.3f,10);
    add("Mud",{114,83,59,255},Behavior::Liquid,1.5f,0);
    add("Clay",{177,117,91,255},Behavior::Powder,1.8f,50);
    add("Crystal",{120,215,238,255},Behavior::Solid,2.6f,150);
    add("Diamond",{105,225,238,255},Behavior::Solid,3.5f,255);
    add("Quartz",{225,218,208,255},Behavior::Solid,2.6f,175);
    add("Paper",{238,229,197,255},Behavior::Solid,0.2f,5,true);
    add("Fabric",{103,152,207,255},Behavior::Solid,0.3f,8,true);
    add("Leather",{124,80,47,255},Behavior::Solid,0.7f,35,true);
    add("Wire",{198,176,95,255},Behavior::Solid,8.0f,90);
    add("Battery",{76,181,96,255},Behavior::Solid,2.0f,80);
    add("Lamp",{247,228,137,255},Behavior::Solid,1.0f,25);
    add("Pipe",{109,124,145,255},Behavior::Solid,4.0f,160);
    add("Barrel",{165,105,46,255},Behavior::Solid,1.0f,60,true);
    add("Vine",{52,152,64,255},Behavior::Solid,0.3f,8,true);
    add("Sponge",{239,197,66,255},Behavior::Solid,0.2f,12);
    add("Foam",{218,232,240,255},Behavior::Powder,0.1f,5);
    add("Obsidian",{56,49,72,255},Behavior::Solid,3.0f,245);
    add("Plank",{180,123,69,255},Behavior::Solid,0.7f,65,true);
    add("Pebbles",{143,141,135,255},Behavior::Powder,1.7f,40);
    add("Dust",{184,169,146,255},Behavior::Powder,0.2f,5);
    add("Cloud",{220,231,241,190},Behavior::Gas,0.05f,0);
    add("Oxygen",{177,216,247,150},Behavior::Gas,0.01f,0);
    add("Hydrogen",{188,227,251,140},Behavior::Gas,0.01f,0,true);
    add("Neon",{255,96,186,180},Behavior::Gas,0.02f,0);
    add("Spark",{255,230,95,255},Behavior::Fire,0.1f,0);
    add("ToxicGas",{132,199,68,180},Behavior::Gas,0.02f,0);
    add("Cement",{162,160,154,255},Behavior::Powder,2.0f,45);
    add("Asphalt",{67,67,71,255},Behavior::Solid,2.2f,130);
    add("CopperOre",{155,104,78,255},Behavior::Solid,3.5f,100);
    add("IronOre",{117,104,97,255},Behavior::Solid,3.8f,120);
    add("Plant",{66,178,84,255},Behavior::Solid,0.4f,8,true);
    add("Seed",{180,142,65,255},Behavior::Powder,0.3f,5);
    add("WaterPlant",{47,151,107,255},Behavior::Solid,0.5f,12);
    add("Wool",{231,224,207,255},Behavior::Solid,0.3f,10,true);
    add("Bone",{218,211,188,255},Behavior::Solid,1.8f,65);
    add("Duck",{255,215,42,255},Behavior::Solid,0.6f,18);
    add("Torch",{255,142,36,255},Behavior::Solid,0.8f,35,true);
    add("Candle",{243,224,172,255},Behavior::Solid,0.4f,10,true);
    add("SteamPipe",{160,177,188,255},Behavior::Solid,3.5f,160);
    add("WaterJet",{43,173,240,255},Behavior::Liquid,1.0f,0);
    add("OilBarrel",{115,78,37,255},Behavior::Solid,1.1f,45,true);
    add("Pumice",{171,165,151,255},Behavior::Solid,0.8f,30);
    add("CopperWire",{202,122,73,255},Behavior::Solid,3.0f,60);
    add("RubberBlock",{45,46,49,255},Behavior::Solid,1.2f,50);
    add("WoodChip",{194,145,91,255},Behavior::Powder,0.5f,12,true);
    add("RockShard",{139,142,150,255},Behavior::Powder,1.9f,30);
    add("Ash",{130,130,132,255},Behavior::Powder,0.2f,4);
    add("Vapor",{193,208,218,150},Behavior::Gas,0.03f,0);
    add("AcidVapor",{154,220,106,170},Behavior::Gas,0.02f,0);
    add("MoltenMetal",{255,145,57,255},Behavior::Liquid,6.5f,0);
    add("WaterIce",{140,205,246,255},Behavior::Solid,0.9f,65);
    add("Bouncy",{235,75,110,255},Behavior::Solid,0.8f,45);
    add("Light",{255,246,161,255},Behavior::Gas,0.0f,0);
    add("Void",{24,25,33,255},Behavior::Solid,100.0f,255);
    return m;
}

class World {
public:
    int w=WORLD_W, h=WORLD_H;
    std::vector<Cell> cells;
    std::vector<uint8_t> updated;
    std::mt19937 rng{std::random_device{}()};
    std::vector<Material>& mats;
    int fireId=6, waterId=5, steamId=11, smokeId=12, woodId=2, stoneId=1;
    explicit World(std::vector<Material>& materials):cells(w*h),updated(w*h),mats(materials){}
    bool inside(int x,int y) const { return x>=0&&y>=0&&x<w&&y<h; }
    int index(int x,int y) const { return y*w+x; }
    Cell& at(int x,int y) { return cells[index(x,y)]; }
    const Cell& at(int x,int y) const { return cells[index(x,y)]; }
    int randomSign(){return (rng()&1)?1:-1;}
    bool canSwap(int x,int y,int nx,int ny) const {
        if(!inside(nx,ny)) return false;
        const Cell& a=at(x,y); const Cell& b=at(nx,ny);
        if(!a.id||!b.id) return !b.id;
        const Material& ma=mats[a.id]; const Material& mb=mats[b.id];
        if(ma.behavior==Behavior::Liquid||ma.behavior==Behavior::Powder||ma.behavior==Behavior::Gas||ma.behavior==Behavior::Fire){
            return (mb.behavior==Behavior::Liquid||mb.behavior==Behavior::Powder||mb.behavior==Behavior::Gas) && ma.density>mb.density;
        }
        return false;
    }
    bool moveCell(int x,int y,int nx,int ny){
        if(!canSwap(x,y,nx,ny)) return false;
        int a=index(x,y),b=index(nx,ny); std::swap(cells[a],cells[b]); updated[b]=1; return true;
    }
    void igniteAround(int x,int y){
        for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx){
            if(dx==0&&dy==0) continue;
            int nx=x+dx, ny=y+dy;
            if(!inside(nx,ny)) continue;
            Cell& c=at(nx,ny); if(c.id&&mats[c.id].flammable&&((rng()%100)<12)){c={(uint16_t)fireId,(uint8_t)(35+rng()%45)};}
        }
    }
    void step(){
        std::fill(updated.begin(),updated.end(),0);
        for(int y=h-1;y>=0;--y){
            int dir=randomSign();
            for(int k=0;k<w;++k){int x=(dir>0?k:w-1-k);int i=index(x,y);if(updated[i])continue;
                Cell c=cells[i];if(!c.id)continue; const Material& m=mats[c.id];
                if(m.behavior==Behavior::Powder){
                    if(moveCell(x,y,x,y+1))continue;
                    int d=randomSign(); if(moveCell(x,y,x+d,y+1)||moveCell(x,y,x-d,y+1))continue;
                }else if(m.behavior==Behavior::Liquid){
                    if(c.id==fireId){} // fire is handled below if material table ever changes
                    if(moveCell(x,y,x,y+1))continue;
                    int d=randomSign(); if(moveCell(x,y,x+d,y+1)||moveCell(x,y,x-d,y+1))continue;
                    int spread=1+(c.id==waterId?2:0); for(int s=0;s<spread;++s){if(moveCell(x,y,x+d,y)||moveCell(x,y,x-d,y))break;}
                }else if(m.behavior==Behavior::Gas){
                    int d=randomSign(); if(moveCell(x,y,x,y-1)||moveCell(x,y,x+d,y-1)||moveCell(x,y,x-d,y-1)||moveCell(x,y,x+d,y))continue;
                }else if(m.behavior==Behavior::Fire){
                    Cell& own=at(x,y); if(own.life==0){own={};continue;} --own.life;
                    igniteAround(x,y);
                    if(inside(x,y+1)&&at(x,y+1).id==waterId){at(x,y+1)={};own={(uint16_t)steamId,0};continue;}
                    int d=randomSign(); if(moveCell(x,y,x,y-1)||moveCell(x,y,x+d,y-1)||moveCell(x,y,x-d,y-1)){continue;}
                }
                // Simple material reactions: water cools fire/lava; acid dissolves nearby soft cells.
                if(c.id==waterId){for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx){int nx=x+dx,ny=y+dy;if(!inside(nx,ny))continue;Cell& n=at(nx,ny);if(n.id==fireId)n={};}}
                if(m.name=="Acid"&&(rng()%5==0)){int nx=x+randomSign(),ny=y+randomSign();if(inside(nx,ny)){Cell& n=at(nx,ny);if(n.id&&mats[n.id].hardness<150)n={};}}
            }
        }
    }
    void paint(int cx,int cy,int radius,uint16_t id,bool erase=false){
        for(int y=std::max(0,cy-radius);y<std::min(h,cy+radius+1);++y)for(int x=std::max(0,cx-radius);x<std::min(w,cx+radius+1);++x){
            int dx=x-cx,dy=y-cy;if(dx*dx+dy*dy>radius*radius)continue;Cell& c=at(x,y);if(erase)c={};else if(id>0&&c.id==0)c={id,(uint8_t)(id==fireId?45:0)};
        }
    }
    void breakAt(int cx,int cy,int radius){
        for(int y=std::max(0,cy-radius);y<std::min(h,cy+radius+1);++y)for(int x=std::max(0,cx-radius);x<std::min(w,cx+radius+1);++x){
            int dx=x-cx,dy=y-cy;if(dx*dx+dy*dy>radius*radius)continue;Cell& c=at(x,y);if(!c.id)continue;
            if(mats[c.id].hardness>245&&radius<8)continue;
            uint16_t old=c.id;c={};if(old==stoneId||old==woodId){int count=3+(rng()%5);uint16_t fragment=old==stoneId?uint16_t(76):uint16_t(75);
                for(int n=0;n<count;++n){int fx=x+randomSign()*(int)(rng()%3),fy=y+(int)(rng()%3);if(inside(fx,fy)&&at(fx,fy).id==0)at(fx,fy)={fragment,0};}
            }
        }
    }
    void clear(){std::fill(cells.begin(),cells.end(),Cell{});}
    bool save(const std::string& path) const {std::ofstream f(path);if(!f)return false;f<<w<<' '<<h<<'\n';for(const Cell& c:cells)f<<c.id<<' '<<(int)c.life<<'\n';return bool(f);}
    bool load(const std::string& path){std::ifstream f(path);if(!f)return false;int nw,nh;if(!(f>>nw>>nh)||nw!=w||nh!=h)return false;std::vector<Cell> temp(cells.size());for(Cell& c:temp){int id,life;if(!(f>>id>>life)||id<0||id>=(int)mats.size())return false;c.id=(uint16_t)id;c.life=(uint8_t)std::clamp(life,0,255);}cells.swap(temp);return true;}
};

Color Darken(Color c,int amount=25){return Color{(unsigned char)std::max(0,(int)c.r-amount),(unsigned char)std::max(0,(int)c.g-amount),(unsigned char)std::max(0,(int)c.b-amount),c.a};}
}

int main(){
    SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_VSYNC_HINT|FLAG_MSAA_4X_HINT);
    InitWindow(1280,800,"PhysicsSandbox2D — C++ Sandbox"); if(!IsWindowReady())return 1;
    SetTargetFPS(60);
    auto materials=MakeMaterials(); World world(materials);
    Image image=GenImageColor(WORLD_W,WORLD_H,{22,29,44,255}); Texture2D worldTexture=LoadTextureFromImage(image); UnloadImage(image); SetTextureFilter(worldTexture,TEXTURE_FILTER_POINT);
    std::vector<Color> pixels(WORLD_W*WORLD_H,{22,29,44,255});
    int selected=1,page=0,brush=4;bool paused=false,grabActive=false;Cell grabbed{};float accumulator=0;float zoom=1.0f;Vector2 cameraOffset{0,0};
    auto pageCount=[&](){return std::max(1,(int)((materials.size()-1+PAGE_ITEMS-1)/PAGE_ITEMS));};
    auto setPage=[&](int p){page=std::clamp(p,0,pageCount()-1);};
    while(!WindowShouldClose()){
        const int sw=GetScreenWidth(),sh=GetScreenHeight();const int panelY=sh-PANEL_H;const int tileW=std::max(1,sw/COLS),tileH=PANEL_H/ROWS;
        Vector2 mouse=GetMousePosition();bool overPanel=mouse.y>=panelY;
        if(IsKeyPressed(KEY_SPACE))paused=!paused;
        if(IsKeyPressed(KEY_PAGE_DOWN)||IsKeyPressed(KEY_RIGHT))setPage(page+1);
        if(IsKeyPressed(KEY_PAGE_UP)||IsKeyPressed(KEY_LEFT))setPage(page-1);
        if(IsKeyPressed(KEY_MINUS)) brush=std::max(1,brush-1);
        if(IsKeyPressed(KEY_EQUAL)||IsKeyPressed(KEY_KP_ADD)) brush=std::min(30,brush+1);
        if(IsKeyPressed(KEY_C))world.clear();
        if(IsKeyPressed(KEY_F5)) world.save("sandbox_save.txt");
        if(IsKeyPressed(KEY_F9)) world.load("sandbox_save.txt");
        if(overPanel&&IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&!CheckCollisionPointRec(mouse,Rectangle{8,(float)panelY+4,32,(float)PANEL_H-8})&&!CheckCollisionPointRec(mouse,Rectangle{(float)sw-40,(float)panelY+4,32,(float)PANEL_H-8})){
            int col=std::clamp((int)(mouse.x/tileW),0,COLS-1),row=std::clamp((int)((mouse.y-panelY)/tileH),0,ROWS-1);
            int id=page*PAGE_ITEMS+row*COLS+col+1;if(id<(int)materials.size())selected=id;
        }
        Rectangle prevBtn{8,(float)panelY+4,32,(float)PANEL_H-8},nextBtn{(float)sw-40,(float)panelY+4,32,(float)PANEL_H-8};
        if(overPanel&&IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){if(CheckCollisionPointRec(mouse,prevBtn))setPage(page-1);if(CheckCollisionPointRec(mouse,nextBtn))setPage(page+1);}
        if(!overPanel){float wheel=GetMouseWheelMove();if(wheel!=0){if(IsKeyDown(KEY_LEFT_CONTROL)||IsKeyDown(KEY_RIGHT_CONTROL))setPage(page+(wheel>0?-1:1));else brush=std::clamp(brush+(wheel>0?1:-1),1,30);}}
        float worldScale=std::min((float)sw/WORLD_W,(float)(panelY-44)/WORLD_H)*zoom;
        worldScale=std::max(1.0f,worldScale);
        float worldDrawW=WORLD_W*worldScale,worldDrawH=WORLD_H*worldScale;
        Rectangle dest{(sw-worldDrawW)*0.5f+cameraOffset.x,44+(panelY-44-worldDrawH)*0.5f+cameraOffset.y,worldDrawW,worldDrawH};
        auto screenToGrid=[&](Vector2 p){return Vector2{(p.x-dest.x)/worldScale,(p.y-dest.y)/worldScale};};
        Vector2 gp=screenToGrid(mouse);int gx=(int)std::floor(gp.x),gy=(int)std::floor(gp.y);bool inWorld=gx>=0&&gy>=0&&gx<WORLD_W&&gy<WORLD_H&&!overPanel&&mouse.y>44;
        if(inWorld&&IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            if(world.at(gx,gy).id){grabbed=world.at(gx,gy);world.at(gx,gy)={};grabActive=true;}
            else world.paint(gx,gy,brush,(uint16_t)selected);
        }
        if(inWorld&&IsMouseButtonDown(MOUSE_BUTTON_LEFT)&&!grabActive)world.paint(gx,gy,brush,(uint16_t)selected);
        if(grabActive&&inWorld){if(world.at(gx,gy).id==0){world.at(gx,gy)=grabbed;}else if(world.at(gx,gy).id!=grabbed.id){std::swap(world.at(gx,gy),grabbed);}}
        if(grabActive&&IsMouseButtonReleased(MOUSE_BUTTON_LEFT))grabActive=false;
        if(inWorld&&IsMouseButtonDown(MOUSE_BUTTON_RIGHT))world.breakAt(gx,gy,brush+2);
        if(!paused){accumulator+=GetFrameTime();while(accumulator>=SIM_STEP){world.step();accumulator-=SIM_STEP;}}
        // Build one small pixel buffer and upload once per frame (far cheaper than drawing every cell).
        for(int i=0;i<WORLD_W*WORLD_H;++i){uint16_t id=world.cells[i].id;if(id==0)pixels[i]={23,30,45,255};else{Color c=materials[id].color;if(id==7){c.r=(unsigned char)std::min(255,(int)c.r+20);c.g=(unsigned char)std::min(255,(int)c.g+25);}pixels[i]=c;}}
        UpdateTexture(worldTexture,pixels.data());
        BeginDrawing();ClearBackground({18,23,36,255});
        DrawRectangle(0,0,sw,44,{17,20,30,255});DrawText("PHYSICS SANDBOX 2D  /  C++",14,10,20,RAYWHITE);
        DrawText(TextFormat("%s  |  Brush %d  |  %d materials  |  %s",materials[selected].name.c_str(),brush,(int)materials.size()-1,paused?"PAUSED":"RUNNING"),sw/2-180,13,15,{203,210,222,255});
        DrawTexturePro(worldTexture,{0,0,(float)WORLD_W,(float)WORLD_H},dest,{0,0},0,WHITE);
        DrawRectangleLinesEx(dest,1,{85,98,121,255});
        if(inWorld){float r=brush*worldScale;DrawCircleLines((int)(dest.x+(gx+0.5f)*worldScale),(int)(dest.y+(gy+0.5f)*worldScale),(int)r,{255,255,255,190});}
        DrawRectangle(0,panelY,sw,PANEL_H,{26,28,35,255});DrawLine(0,panelY,sw,panelY,{115,120,132,255});
        for(int n=0;n<PAGE_ITEMS;++n){int id=page*PAGE_ITEMS+n+1;if(id>=(int)materials.size())break;int col=n%COLS,row=n/COLS;int x=col*tileW,y=panelY+row*tileH;Rectangle tile{(float)x,(float)y,(float)tileW,(float)tileH};
            DrawRectangleRec(tile,{239,240,243,255});DrawRectangleLinesEx(tile,1,{95,99,107,255});Color c=materials[id].color;
            int box=std::min(26,tileH-22);DrawRectangle(x+(tileW-box)/2,y+5,box,box,c);DrawRectangleLines(x+(tileW-box)/2,y+5,box,box,Darken(c));
            std::string label=materials[id].name;if(label.size()>10)label=label.substr(0,9)+".";int fs=std::min(11,std::max(8,tileW/8));DrawText(label.c_str(),x+3,y+tileH-15,fs,{25,28,34,255});
            if(id==selected)DrawRectangleLinesEx({(float)x+2,(float)y+2,(float)tileW-4,(float)tileH-4},3,{255,184,44,255});
        }
        DrawRectangleRec(prevBtn,{45,49,59,255});DrawText("<",prevBtn.x+10,prevBtn.y+tileH-2,26,RAYWHITE);
        DrawRectangleRec(nextBtn,{45,49,59,255});DrawText(">",nextBtn.x+9,nextBtn.y+tileH-2,26,RAYWHITE);
        DrawText(TextFormat("PAGE %d / %d",page+1,pageCount()),sw/2-45,panelY+PANEL_H-18,13,{200,205,215,255});
        DrawText("LMB: paint/grab  RMB: break  Wheel: brush  Ctrl+wheel: page  SPACE: pause  C: clear  F5/F9: save/load",12,48,13,{222,228,237,255});
        DrawFPS(sw-80,10);EndDrawing();
    }
    UnloadTexture(worldTexture);CloseWindow();return 0;
}
