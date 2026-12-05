// GorillaVR Online v0.4 - unified playable core prototype
// C++17, dependency-free. This is the project/editor logic prototype, not yet a Quest APK.
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace gvr {
struct Vec3 { float x=0, y=0, z=0; };
struct Color { int r=150, g=150, b=150; };
struct Object { int id=0; std::string name="Cube"; Vec3 position{}; Vec3 rotation{}; Vec3 scale{1,1,1}; Color color{}; bool physics=true; };

class GorillaAvatar {
public:
    std::string fur="brown";
    float armLength=1.25f;
    float handSize=0.34f;
    bool visibleLegs=false;
    std::string bodyType="gorilla";
    void print() const {
        std::cout << "Avatar: GORILLA | fur=" << fur << " | long arms=" << armLength
                  << " | knuckle hands=" << handSize << " | visible legs=" << (visibleLegs?"yes":"no") << "\n";
    }
};

class World {
public:
    std::string name="Starter Forest";
    std::vector<Object> objects;
    int nextId=1;
    Object& spawn(const std::string& type, Vec3 p={}) {
        Object o; o.id=nextId++; o.name=type; o.position=p;
        if(type=="Sphere") o.color={80,160,240};
        else if(type=="Tree") { o.scale={1.0f,3.0f,1.0f}; o.color={60,145,75}; }
        else if(type=="Platform") { o.scale={3.0f,.25f,3.0f}; o.color={130,105,80}; }
        objects.push_back(o); return objects.back();
    }
    Object* find(int id) { for(auto& o:objects) if(o.id==id) return &o; return nullptr; }
};

class Editor {
    World& world;
public:
    int selected=0;
    explicit Editor(World& w):world(w){}
    void select(int id) { if(world.find(id)) { selected=id; std::cout<<"Selected object #"<<id<<"\n"; } else std::cout<<"Object not found.\n"; }
    void move(Vec3 d) { if(auto* o=world.find(selected)){o->position.x+=d.x;o->position.y+=d.y;o->position.z+=d.z;std::cout<<"Moved #"<<selected<<"\n";} else std::cout<<"Select an object first.\n"; }
    void rotate(Vec3 d) { if(auto* o=world.find(selected)){o->rotation.x+=d.x;o->rotation.y+=d.y;o->rotation.z+=d.z;std::cout<<"Rotated #"<<selected<<"\n";} else std::cout<<"Select an object first.\n"; }
    void resize(Vec3 s) { if(auto* o=world.find(selected)){o->scale.x*=s.x;o->scale.y*=s.y;o->scale.z*=s.z;std::cout<<"Resized #"<<selected<<"\n";} else std::cout<<"Select an object first.\n"; }
    void paint(Color c) { if(auto* o=world.find(selected)){o->color=c;std::cout<<"Painted #"<<selected<<"\n";} else std::cout<<"Select an object first.\n"; }
};

struct Block { std::string action; std::string argument; };
class VisualCode {
public:
    std::vector<Block> blocks;
    void add(std::string action,std::string arg) { blocks.push_back({std::move(action),std::move(arg)}); }
    void show() const { if(blocks.empty()) std::cout<<"(no blocks yet)\n"; for(size_t i=0;i<blocks.size();++i) std::cout<<i+1<<". WHEN "<<blocks[i].action<<" -> "<<blocks[i].argument<<"\n"; }
};

class RoomSystem {
public:
    std::string room="Public Hub";
    bool isPrivate=false;
    std::vector<std::string> friends;
    void hub(){room="Public Hub";isPrivate=false;std::cout<<"Joined local hub preview. Online networking is not connected yet.\n";}
    void privateRoom(const std::string& n){room=n.empty()?"My Private Room":n;isPrivate=true;std::cout<<"Created private-room preview: "<<room<<". Invite codes need a server integration.\n";}
    void addFriend(const std::string& n){if(!n.empty() && std::find(friends.begin(),friends.end(),n)==friends.end()) friends.push_back(n);}
    void status()const{std::cout<<"Room: "<<room<<" ("<<(isPrivate?"private":"hub")<<") | friends saved: "<<friends.size()<<" | network: offline prototype\n";}
};

static void save(const World& w,const GorillaAvatar& a,const VisualCode& code,const std::string& path){
    std::ofstream f(path); if(!f){std::cout<<"Could not write file.\n";return;}
    f<<"GORILLAVR_PROJECT 1\n"<<std::quoted(w.name)<<"\n"<<std::quoted(a.fur)<<" "<<a.armLength<<" "<<a.handSize<<"\n";
    f<<w.objects.size()<<"\n";
    for(const auto&o:w.objects) f<<o.id<<" "<<std::quoted(o.name)<<" "<<o.position.x<<" "<<o.position.y<<" "<<o.position.z<<" "<<o.rotation.x<<" "<<o.rotation.y<<" "<<o.rotation.z<<" "<<o.scale.x<<" "<<o.scale.y<<" "<<o.scale.z<<" "<<o.color.r<<" "<<o.color.g<<" "<<o.color.b<<" "<<o.physics<<"\n";
    f<<code.blocks.size()<<"\n"; for(const auto&b:code.blocks) f<<std::quoted(b.action)<<" "<<std::quoted(b.argument)<<"\n";
    std::cout<<"Saved project to "<<path<<"\n";
}
static bool load(World& w,GorillaAvatar& a,VisualCode& code,const std::string& path){
    std::ifstream f(path); if(!f){std::cout<<"Could not open project file.\n";return false;}
    std::string magic; int version; f>>magic>>version; if(magic!="GORILLAVR_PROJECT"||version!=1){std::cout<<"Unsupported project file.\n";return false;}
    f>>std::quoted(w.name)>>std::quoted(a.fur)>>a.armLength>>a.handSize;
    size_t n=0; f>>n; w.objects.clear(); w.nextId=1;
    for(size_t i=0;i<n;++i){Object o; f>>o.id>>std::quoted(o.name)>>o.position.x>>o.position.y>>o.position.z>>o.rotation.x>>o.rotation.y>>o.rotation.z>>o.scale.x>>o.scale.y>>o.scale.z>>o.color.r>>o.color.g>>o.color.b>>o.physics;w.objects.push_back(o);w.nextId=std::max(w.nextId,o.id+1);}
    size_t m=0; f>>m; code.blocks.clear(); for(size_t i=0;i<m;++i){Block b;f>>std::quoted(b.action)>>std::quoted(b.argument);code.blocks.push_back(b);}
    std::cout<<"Loaded project: "<<w.name<<" ("<<w.objects.size()<<" objects)\n";return true;
}

static void help(){
 std::cout<<"\n--- GorillaVR Online v0.4 ---\n"
 <<"help | avatar | room | hub | private <name> | friend <name>\n"
 <<"spawn <Cube|Sphere|Tree|Platform> [x y z] | list | select <id>\n"
 <<"move <x y z> | rotate <x y z> | resize <x y z> | paint <r g b>\n"
 <<"block <event> <action> | blocks | code <command> | play | stop\n"
 <<"save <file.gvr> | load <file.gvr> | quit\n"
 <<"Text code commands: say <text>, spawn <type>, clear (objects)\n\n";
}

int run(){
 World world; GorillaAvatar avatar; Editor editor(world); VisualCode visual; RoomSystem rooms;
 world.spawn("Platform",{0,0,0}); world.spawn("Tree",{2,0,2});
 bool playing=false; std::cout<<"GorillaVR Online v0.4 - unified engine prototype\nGorilla avatars only. No human avatar system.\nType help for commands.\n";
 std::string line;
 while(std::cout<<(playing?"[PLAY] ":"[EDIT] ")<<"> " && std::getline(std::cin,line)){
  std::istringstream in(line); std::string cmd; in>>cmd; if(cmd.empty())continue;
  if(cmd=="quit"||cmd=="exit")break;
  else if(cmd=="help")help();
  else if(cmd=="avatar")avatar.print();
  else if(cmd=="room")rooms.status();
  else if(cmd=="hub")rooms.hub();
  else if(cmd=="private"){std::string n;std::getline(in>>std::ws,n);rooms.privateRoom(n);}
  else if(cmd=="friend"){std::string n;std::getline(in>>std::ws,n);rooms.addFriend(n);std::cout<<"Friend saved locally.\n";}
  else if(cmd=="spawn"){std::string t;Vec3 p;in>>t>>p.x>>p.y>>p.z;auto&o=world.spawn(t.empty()?"Cube":t,p);std::cout<<"Spawned "<<o.name<<" #"<<o.id<<"\n";}
  else if(cmd=="list"){for(const auto&o:world.objects)std::cout<<"#"<<o.id<<" "<<o.name<<" pos("<<o.position.x<<","<<o.position.y<<","<<o.position.z<<") scale("<<o.scale.x<<","<<o.scale.y<<","<<o.scale.z<<")\n";}
  else if(cmd=="select"){int id;in>>id;editor.select(id);}
  else if(cmd=="move"||cmd=="rotate"||cmd=="resize"){Vec3 v;in>>v.x>>v.y>>v.z;if(cmd=="move")editor.move(v);else if(cmd=="rotate")editor.rotate(v);else editor.resize(v);}
  else if(cmd=="paint"){Color c;in>>c.r>>c.g>>c.b;c.r=std::clamp(c.r,0,255);c.g=std::clamp(c.g,0,255);c.b=std::clamp(c.b,0,255);editor.paint(c);}
  else if(cmd=="block"){std::string e,a;in>>e;std::getline(in>>std::ws,a);if(!e.empty()&&!a.empty()){visual.add(e,a);std::cout<<"Added visual logic block.\n";}else std::cout<<"Usage: block <event> <action>\n";}
  else if(cmd=="blocks")visual.show();
  else if(cmd=="code"){std::string sub;in>>sub;if(sub=="say"){std::string msg;std::getline(in>>std::ws,msg);std::cout<<"[GAME] "<<msg<<"\n";}else if(sub=="spawn"){std::string t;in>>t;auto&o=world.spawn(t.empty()?"Cube":t);std::cout<<"[CODE] spawned "<<o.name<<" #"<<o.id<<"\n";}else if(sub=="clear"){world.objects.clear();std::cout<<"[CODE] scene cleared\n";}else std::cout<<"Unknown text command. Try: code say hello\n";}
  else if(cmd=="play"){playing=true;std::cout<<"Play test started. Use stop to return to editor.\n";}
  else if(cmd=="stop"){playing=false;std::cout<<"Returned to editor.\n";}
  else if(cmd=="save"){std::string p;in>>p;save(world,avatar,visual,p.empty()?"MyWorld.gvr":p);}
  else if(cmd=="load"){std::string p;in>>p;load(world,avatar,visual,p.empty()?"MyWorld.gvr":p);}
  else std::cout<<"Unknown command. Type help.\n";
 }
 std::cout<<"Thanks for building in GorillaVR!\n";return 0;
}
}
int main(){return gvr::run();}
