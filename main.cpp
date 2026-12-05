#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <vector>

/*
  GorillaVR Online - connected one-file gameplay prototype
  --------------------------------------------------------
  This is a portable C++17 prototype of the game's connected systems.
  It is NOT yet a rendered VR/Quest app and does NOT provide real internet
  multiplayer, Meta purchases, or unrestricted native C++ execution.
  The safe in-game code console currently understands the small command
  language documented in README.txt. A real Quest build needs an engine,
  OpenXR/controller integration, networking, assets, and Meta SDK setup.
*/

namespace gvr {

struct Vec3 {
    float x=0, y=0, z=0;
    Vec3 operator+(const Vec3& b) const { return {x+b.x,y+b.y,z+b.z}; }
    Vec3 operator-(const Vec3& b) const { return {x-b.x,y-b.y,z-b.z}; }
};

static std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
static std::string trim(const std::string& s) {
    const auto a=s.find_first_not_of(" \t\r\n");
    if(a==std::string::npos) return {};
    const auto b=s.find_last_not_of(" \t\r\n");
    return s.substr(a,b-a+1);
}
static std::vector<std::string> words(const std::string& line) {
    std::istringstream in(line); std::vector<std::string> out; std::string w;
    while(in>>w) out.push_back(w); return out;
}
static float number(const std::string& s, float fallback=0) {
    try { return std::stof(s); } catch(...) { return fallback; }
}

struct Gorilla {
    std::string name="Player";
    std::string fur="Brown";
    Vec3 position{0,1,0}, leftHand{-0.3f,1,0.2f}, rightHand{0.3f,1,0.2f};
    bool leftAnchored=false, rightAnchored=false;
    std::vector<std::string> worn;
    void reset() { position={0,1,0}; leftHand={-0.3f,1,0.2f}; rightHand={0.3f,1,0.2f}; leftAnchored=rightAnchored=false; }
};

struct WorldObject {
    int id=0;
    std::string name="Cube", color="White", kind="Object";
    Vec3 position{0,0,0}, scale{1,1,1};
    float rotation=0;
};

struct World {
    std::string name="My World";
    std::vector<WorldObject> objects;
    int nextId=1;
    bool running=false;
    WorldObject* find(int id) {
        for(auto& o:objects) if(o.id==id) return &o;
        return nullptr;
    }
    WorldObject& spawn(const std::string& name, Vec3 p, const std::string& kind="Object") {
        objects.push_back({nextId++,name,"White",kind,p,{1,1,1},0});
        return objects.back();
    }
};

struct Cosmetic {
    std::string name, type, color;
    bool custom=false;
    int price=0;
};
struct Pass {
    std::string sku, name, description, price;
};

class Wallet {
    int seeds=100;
public:
    int balance() const { return seeds; }
    void earn(int amount, const std::string& reason) {
        if(amount<=0) return;
        seeds+=amount;
        std::cout << "[Banana Seeds] +"<<amount<<" for "<<reason<<". Balance: "<<seeds<<"\n";
    }
    bool spend(int amount, const std::string& reason) {
        if(amount<0 || seeds<amount) { std::cout<<"Not enough Banana Seeds. You have "<<seeds<<".\n"; return false; }
        seeds-=amount;
        std::cout<<"Spent "<<amount<<" Banana Seeds on "<<reason<<". Balance: "<<seeds<<"\n";
        return true;
    }
};

class RoomSystem {
    std::string code;
    std::string roomName;
    bool inRoom=false;
    std::mt19937 rng{static_cast<unsigned>(std::time(nullptr))};
public:
    void create(const std::string& name) {
        std::uniform_int_distribution<int> d(1000,9999);
        code=std::to_string(d(rng)); roomName=name.empty()?"Gorilla Hangout":name; inRoom=true;
        std::cout<<"Created local room '"<<roomName<<"'. Join code: "<<code<<"\n";
        std::cout<<"Prototype note: this code is local to this running program; no internet connection yet.\n";
    }
    void join(const std::string& c) {
        if(c.size()!=4 || !std::all_of(c.begin(),c.end(),::isdigit)) { std::cout<<"Room codes must be four digits.\n"; return; }
        if(inRoom && c==code) std::cout<<"You are already in this local room.\n";
        else std::cout<<"No matching room in this local prototype. Real online joining needs a server.\n";
    }
    void status() const { if(inRoom) std::cout<<"Room: "<<roomName<<" | Code: "<<code<<"\n"; else std::cout<<"You are in the public-hub prototype.\n"; }
    void leave(){ inRoom=false; code.clear(); roomName.clear(); std::cout<<"Returned to the hub.\n"; }
};

class WristComputer {
    bool open=false;
    std::vector<std::string> buffer;
public:
    void toggle(){ open=!open; std::cout<<"Wrist computer "<<(open?"opened":"closed")<<".\n"; }
    bool isOpen() const { return open; }
    void show() const {
        std::cout<<"\n========== GORILLAVR WRIST COMPUTER ==========\n";
        std::cout<<"CODE EDITOR | main.gvr\n";
        if(buffer.empty()) std::cout<<"(empty - use 'type <command>' to enter a line)\n";
        for(std::size_t i=0;i<buffer.size();++i) std::cout<<std::setw(2)<<i+1<<" | "<<buffer[i]<<"\n";
        std::cout<<"----------------------------------------------\n";
        std::cout<<"VIRTUAL KEYBOARD: letters / numbers / symbols\n";
        std::cout<<"[TYPE] [BACKSPACE] [CLEAR] [SAVE] [RUN]  <-- RUN is on the keyboard\n";
        std::cout<<"COPY and PASTE controls are intentionally absent.\n";
        std::cout<<"==============================================\n";
    }
    void type(const std::string& line){ if(!open){std::cout<<"Open the wrist computer first.\n";return;} buffer.push_back(line); }
    void backspace(){ if(!buffer.empty()) buffer.pop_back(); }
    void clear(){ buffer.clear(); }
    const std::vector<std::string>& code() const { return buffer; }
    void save(const std::string& path) const {
        std::ofstream f(path); for(const auto& l:buffer) f<<l<<"\n";
        std::cout<<(f?"Saved wrist code to ":"Could not save ")<<path<<"\n";
    }
};

class SafeCodeRuntime {
    World& world;
    Gorilla& player;
    Wallet& wallet;
public:
    SafeCodeRuntime(World& w, Gorilla& p, Wallet& b):world(w),player(p),wallet(b){}
    void run(const std::vector<std::string>& lines) {
        if(lines.empty()){ std::cout<<"Editor is empty.\n"; return; }
        std::cout<<"[RUN] Starting safe GorillaVR script...\n";
        int executed=0;
        for(std::string raw:lines) {
            std::string line=trim(raw);
            if(line.empty() || line[0]=='#' || line.rfind("//",0)==0) continue;
            auto t=words(line); if(t.empty()) continue;
            const std::string cmd=lower(t[0]);
            if(cmd=="spawn" && t.size()>=5) {
                auto& o=world.spawn(t[1],{number(t[2]),number(t[3]),number(t[4])});
                std::cout<<"  spawned "<<o.name<<" (id "<<o.id<<")\n";
            } else if(cmd=="color" && t.size()>=3) {
                int id=static_cast<int>(number(t[1])); auto* o=world.find(id);
                if(!o) std::cout<<"  error: object id not found: "<<id<<"\n";
                else {o->color=t[2]; std::cout<<"  colored object "<<id<<" "<<t[2]<<"\n";}
            } else if(cmd=="move" && t.size()>=5) {
                int id=static_cast<int>(number(t[1])); auto* o=world.find(id);
                if(!o) std::cout<<"  error: object id not found: "<<id<<"\n";
                else {o->position={number(t[2]),number(t[3]),number(t[4])}; std::cout<<"  moved object "<<id<<"\n";}
            } else if(cmd=="say" && t.size()>=2) {
                std::cout<<"  "<<line.substr(line.find_first_of(" \t")+1)<<"\n";
            } else if(cmd=="playercolor" && t.size()>=2) {
                player.fur=t[1]; std::cout<<"  gorilla fur changed to "<<player.fur<<"\n";
            } else if(cmd=="help") {
                std::cout<<"  Commands: spawn NAME X Y Z | color ID COLOR | move ID X Y Z | say TEXT | playercolor COLOR\n";
            } else if(cmd=="give-seeds" || cmd=="grant-seeds" || cmd=="buy-pass" || cmd=="unlock-pass") {
                std::cout<<"  blocked: scripts cannot grant currency or unlock paid entitlements.\n";
            } else {
                std::cout<<"  error: unknown or invalid command: "<<line<<"\n";
            }
            ++executed;
        }
        std::cout<<"[RUN] Finished. "<<executed<<" line(s) checked.\n";
    }
};

class LessonSystem {
    std::set<int> completed;
    Wallet& wallet;
public:
    explicit LessonSystem(Wallet& w):wallet(w){}
    void list() const {
        std::cout<<"FREE C++ LEARNING PATH\n";
        std::cout<<"  1. Your first instruction\n  2. Objects and positions\n  3. Colors and customization\n  4. Conditions and game rules\n  5. Build a simple tool\n";
        std::cout<<"Completed: "<<completed.size()<<"/5\n";
    }
    void complete(int n) {
        if(n<1||n>5){std::cout<<"Choose lesson 1-5.\n";return;}
        if(completed.insert(n).second) wallet.earn(100,"completing a free C++ lesson");
        else std::cout<<"That lesson is already completed.\n";
    }
};

class CosmeticStudio {
    Wallet& wallet;
    std::vector<Cosmetic> owned;
public:
    explicit CosmeticStudio(Wallet& w):wallet(w){}
    void list() const {
        std::cout<<"COSMETIC COLLECTION\n";
        if(owned.empty()) std::cout<<"  No custom cosmetics yet.\n";
        for(const auto& c:owned) std::cout<<"  "<<c.name<<" | "<<c.type<<" | "<<c.color<<" | custom\n";
        std::cout<<"Custom cosmetic creation costs exactly 50 Banana Seeds.\n";
    }
    void create(const std::string& name,const std::string& type,const std::string& color) {
        if(name.empty()||type.empty()||color.empty()){std::cout<<"Usage: cosmetic-create NAME TYPE COLOR\n";return;}
        if(!wallet.spend(50,"creating custom cosmetic '"+name+"'")) return;
        owned.push_back({name,type,color,true,50});
        std::cout<<"Created cosmetic '"<<name<<"'. It is saved in this session's collection.\n";
    }
};

class ToolStudio {
    std::vector<std::string> tools;
public:
    void create(const std::string& name,const std::string& behavior) {
        if(name.empty()||behavior.empty()){std::cout<<"Usage: tool-create NAME BEHAVIOR\n";return;}
        tools.push_back(name+" ("+behavior+")");
        std::cout<<"Created free prototype tool: "<<tools.back()<<"\n";
    }
    void list() const { std::cout<<"YOUR FREE CODE-MADE TOOLS\n"; if(tools.empty()) std::cout<<"  None yet.\n"; for(auto& t:tools) std::cout<<"  "<<t<<"\n"; }
};

class Shop {
    const std::vector<Pass> passes{
        {"GOLDEN_GORILLA","Golden Gorilla Pass","Golden fur and a special nameplate","$4.99 suggested"},
        {"VIP_CREATOR","VIP Creator Pass","Optional creator cosmetics and workshop decoration","$7.99 suggested"},
        {"WORLD_THEMES","World Theme Pack","Optional decorative world themes","$5.99 suggested"}
    };
public:
    void show() const {
        std::cout<<"OPTIONAL GAME PASSES (preview only)\n";
        for(const auto& p:passes) std::cout<<"  "<<p.sku<<" | "<<p.name<<" | "<<p.price<<"\n    "<<p.description<<"\n";
        std::cout<<"No real purchases are connected in this prototype. Prices are placeholders, not published offers.\n";
        std::cout<<"World building, lessons, scripting, and making tools remain free.\n";
    }
};

class WorldBuilder {
    World& world;
public:
    explicit WorldBuilder(World& w):world(w){}
    void create(const std::string& name){world=World{}; world.name=name.empty()?"My World":name; std::cout<<"Created free world: "<<world.name<<"\n";}
    void list() const {
        std::cout<<"WORLD: "<<world.name<<" | Objects: "<<world.objects.size()<<"\n";
        for(const auto& o:world.objects) std::cout<<"  #"<<o.id<<" "<<o.name<<" ["<<o.kind<<"] color="<<o.color<<" pos=("<<o.position.x<<","<<o.position.y<<","<<o.position.z<<")\n";
    }
    void save(const std::string& path) const {
        std::ofstream f(path);
        if(!f){std::cout<<"Could not save world.\n";return;}
        f<<"GVRWORLD 1\n"<<std::quoted(world.name)<<"\n"<<world.objects.size()<<"\n";
        for(const auto& o:world.objects) f<<o.id<<" "<<std::quoted(o.name)<<" "<<std::quoted(o.color)<<" "<<std::quoted(o.kind)<<" "<<o.position.x<<" "<<o.position.y<<" "<<o.position.z<<" "<<o.scale.x<<" "<<o.scale.y<<" "<<o.scale.z<<" "<<o.rotation<<"\n";
        std::cout<<"Saved world to "<<path<<"\n";
    }
    void load(const std::string& path) {
        std::ifstream f(path); std::string magic; int version=0; std::size_t count=0;
        if(!(f>>magic>>version) || magic!="GVRWORLD"){std::cout<<"Not a GorillaVR world file.\n";return;}
        World temp; f>>std::quoted(temp.name)>>count;
        for(std::size_t i=0;i<count;++i){WorldObject o; f>>o.id>>std::quoted(o.name)>>std::quoted(o.color)>>std::quoted(o.kind)>>o.position.x>>o.position.y>>o.position.z>>o.scale.x>>o.scale.y>>o.scale.z>>o.rotation; if(!f){std::cout<<"World file is damaged.\n";return;} temp.objects.push_back(o); temp.nextId=std::max(temp.nextId,o.id+1);}
        world=temp; std::cout<<"Loaded world '"<<world.name<<"' with "<<world.objects.size()<<" object(s).\n";
    }
};

class Game {
    Gorilla player;
    World world;
    Wallet wallet;
    RoomSystem rooms;
    WristComputer wrist;
    SafeCodeRuntime runtime{world,player,wallet};
    LessonSystem lessons{wallet};
    CosmeticStudio cosmetics{wallet};
    ToolStudio tools;
    Shop shop;
    WorldBuilder builder{world};
    bool quit=false;

    void help() const {
        std::cout<<"\nGORILLAVR ONLINE - COMMANDS\n"
        <<"  help                         Show commands\n"
        <<"  wrist                        Open/close wrist computer\n"
        <<"  screen                       Show wrist editor and keyboard\n"
        <<"  type <line>                  Type a line on the wrist keyboard\n"
        <<"  backspace | clear            Edit code (no copy/paste)\n"
        <<"  run                          RUN key on the virtual keyboard\n"
        <<"  code-save [file]             Save editor text\n"
        <<"  spawn NAME X Y Z             Spawn an object in your free world\n"
        <<"  list                         List world objects\n"
        <<"  world-new [name]             Create a free world\n"
        <<"  world-save [file]            Save world\n"
        <<"  world-load [file]            Load world\n"
        <<"  grab left|right X Y Z        Anchor a gorilla hand (movement prototype)\n"
        <<"  hand left|right X Y Z        Move a hand; anchored hand pulls body\n"
        <<"  release left|right           Release a hand\n"
        <<"  player | resetplayer         Show/reset gorilla\n"
        <<"  lessons | lesson-done N      Free C++ lessons; earn 100 seeds\n"
        <<"  seeds                        Show Banana Seed balance\n"
        <<"  cosmetic-create NAME TYPE COLOR  Create cosmetic for 50 seeds\n"
        <<"  cosmetics                    List custom cosmetics\n"
        <<"  tool-create NAME BEHAVIOR    Create a free prototype tool\n"
        <<"  tools                        List tools\n"
        <<"  shop                         Preview optional game passes\n"
        <<"  private [name] | join CODE | room | hub\n"
        <<"  quit                         Exit\n\n"
        <<"Wrist script commands: spawn NAME X Y Z; color ID COLOR; move ID X Y Z; say TEXT; playercolor COLOR; help\n"
        <<"Note: this is a connected C++ gameplay prototype, not yet rendered VR or internet multiplayer.\n";
    }
    void hand(const std::vector<std::string>& t,bool anchor) {
        if(t.size()<5){std::cout<<"Usage: grab|hand left|right X Y Z\n";return;}
        bool left=lower(t[1])=="left"; Vec3 target{number(t[2]),number(t[3]),number(t[4])};
        Vec3& h=left?player.leftHand:player.rightHand;
        bool& a=left?player.leftAnchored:player.rightAnchored;
        if(anchor){h=target;a=true;std::cout<<(left?"Left":"Right")<<" hand anchored.\n";}
        else {Vec3 delta=target-h; h=target;if(a) player.position=player.position-delta; std::cout<<"Hand moved. Gorilla position: ("<<player.position.x<<","<<player.position.y<<","<<player.position.z<<")\n";}
    }
public:
    void run() {
        std::cout<<"============================================\n"
                 <<"       GORILLAVR ONLINE - ONE FILE BUILD\n"
                 <<"============================================\n"
                 <<"Welcome, "<<player.name<<"! Your wrist computer is equipped.\n"
                 <<"Type 'help' to see everything. Worlds, lessons, and tool creation are free.\n";
        std::string line;
        while(!quit && std::cout<<"\n> " && std::getline(std::cin,line)) dispatch(line);
    }
    void dispatch(const std::string& line) {
        auto t=words(line); if(t.empty()) return;
        std::string c=lower(t[0]);
        auto rest=[&](std::size_t from){std::size_t p=line.find_first_of(" \t"); if(p==std::string::npos)return std::string{}; std::string s=trim(line.substr(p+1)); return s;};
        if(c=="help") help();
        else if(c=="quit"||c=="exit") quit=true;
        else if(c=="wrist") wrist.toggle();
        else if(c=="screen") { if(!wrist.isOpen()) wrist.toggle(); wrist.show(); }
        else if(c=="type") wrist.type(rest(1));
        else if(c=="backspace") wrist.backspace();
        else if(c=="clear") wrist.clear();
        else if(c=="run") { if(!wrist.isOpen()) std::cout<<"Open wrist first.\n"; else runtime.run(wrist.code()); }
        else if(c=="code-save") wrist.save(t.size()>1?t[1]:"wrist-code.gvr");
        else if(c=="spawn"&&t.size()>=5) {auto& o=world.spawn(t[1],{number(t[2]),number(t[3]),number(t[4])});std::cout<<"Spawned "<<o.name<<" as #"<<o.id<<" in "<<world.name<<".\n";}
        else if(c=="list") builder.list();
        else if(c=="world-new") builder.create(rest(1));
        else if(c=="world-save") builder.save(t.size()>1?t[1]:"my-world.gvr");
        else if(c=="world-load") builder.load(t.size()>1?t[1]:"my-world.gvr");
        else if(c=="grab") hand(t,true);
        else if(c=="hand") hand(t,false);
        else if(c=="release"&&t.size()>1){if(lower(t[1])=="left")player.leftAnchored=false;else player.rightAnchored=false;std::cout<<"Hand released.\n";}
        else if(c=="player") std::cout<<"Gorilla "<<player.name<<" fur="<<player.fur<<" position=("<<player.position.x<<","<<player.position.y<<","<<player.position.z<<")\n";
        else if(c=="resetplayer"){player.reset();std::cout<<"Gorilla reset.\n";}
        else if(c=="lessons") lessons.list();
        else if(c=="lesson-done"&&t.size()>1) lessons.complete(static_cast<int>(number(t[1])));
        else if(c=="seeds") std::cout<<"Banana Seeds: "<<wallet.balance()<<"\n";
        else if(c=="cosmetic-create"&&t.size()>=4) cosmetics.create(t[1],t[2],t[3]);
        else if(c=="cosmetics") cosmetics.list();
        else if(c=="tool-create"&&t.size()>=3) tools.create(t[1],rest(1).substr(t[1].size()+1));
        else if(c=="tools") tools.list();
        else if(c=="shop") shop.show();
        else if(c=="private") rooms.create(rest(1));
        else if(c=="join"&&t.size()>1) rooms.join(t[1]);
        else if(c=="room") rooms.status();
        else if(c=="hub") rooms.leave();
        else std::cout<<"Unknown command. Type 'help'.\n";
    }
};

} // namespace gvr

int main() {
    gvr::Game game;
    game.run();
    return 0;
}
