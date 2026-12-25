#include <list>
#include <vector>
#include <string.h>
#include <pthread.h>
#include <thread>
#include <cstring>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#include <GLES2/gl2platform.h>
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.h"
#include "KittyMemory/MemoryPatch.h"
#include "includes/Dobby/dobby.h"
#include "Data/Fonts/Roboto-Regular.h"
#include "Includes/Macros.h"
#include "ImGui/imgui.h"
#include "ImGui/imgui_internal.h"
#include "backends/imgui_impl_opengl3.h"
#include "backends/imgui_impl_android.h"

#define targetLibName OBFUSCATE("libil2cpp.so")

#include "Menu/Themes.h"
#include "ESP/include.h"
using namespace ImGui;

int glHeight, glWidth;
bool setup;
uintptr_t address;






#define HOOKAF(ret, func, ...) \
    ret (*orig##func)(__VA_ARGS__); \
    ret my##func(__VA_ARGS__)

HOOKAF(void, Input, void *thiz, void *ex_ab, void *ex_ac) {
    origInput(thiz, ex_ab, ex_ac);
    ImGui_ImplAndroid_HandleInputEvent((AInputEvent *)thiz);
    return;
}




 /*
int GetPlayerHealth(void *player) {
    return *(float *) ((uint32_t) player + 0x4C);
}
bool PlayerAlive(void *player) {
    return player != NULL && GetPlayerHealth(player) > 0;
}
bool IsPlayerDead(void *player) {
    return player == NULL && GetPlayerHealth(player) < 1;
}
*/



struct My_Patches {
    MemoryPatch Sh, antiban1, antiban2, antiban3,
    antiban4, antiban5, antiban6;
} hexPatches;

 bool ItemSpawnCommit = false;
 
int (*Screen_get_height)();
int (*Screen_get_width)();

struct Quaternion {
            float x;
            float y;
            float z;
            float w;
};
Vector3 (*WorldToScreenPoint)(void *instance, Vector3);
Vector3 (*Transform_get_position)(void *instance);
void (*get_position)(void *instance, Vector3 *_vectorInstance);
void *(*get_main)();
void *(*get_transform)(void *instance);
void *(*Instantiate)(void*, Vector3 pos, Quaternion rot);
void *(*get_gameObject)(void * t);
Vector3 (*get_forward)(void * t);
Quaternion (*get_rot)(void * t);



bool LoadScene;
bool ESP3D;
void (*_loadScene)(void *instance);
void loadScene(void *instance) {
    if (instance != NULL) {
        if (LoadScene) {
           // LoadScene(CreateMonoString("Lobby"));
        }
    }
    return _loadScene(instance);
}




void set_position(void* transform, Vector3 test) {

    if (transform) {
        static const auto set_position_injected = reinterpret_cast<uint64_t(__fastcall*)(void*, Vector3)>
        (getAbsoluteAddress("libil2cpp.so", 0xAE06E0));//set_position //Transform
        set_position_injected(transform, test);
    }
}


Vector3 getPosition(void *transform){
    return Transform_get_position(get_transform(transform));
}

void (*set_fieldOfView)(void *instance, float);
void (*set_localScale)(void *transform, Vector3);

static bool ESPLine = false;
static bool Esp = false;
static bool ESPBox = false;
static bool CrossF = false;
static bool HealthText = false;
static bool EspObject = false;
static bool EspDistance = false;
static bool enemytp;
static bool testt;
static bool freezepos;
static bool ESPName = false;
static float isEnemyPlayerSizex, isEnemyPlayerSizey, isEnemyPlayerSizez;
static float ThicknessLine = 2.0f;
static float eposx;
static float eposy;
static float eposz;
static bool esetscale;
static bool tes1 = false;
static bool tes2 = false;
bool freezeg;
bool fov;
float fieldofview;







void ImGui::ShowExampleGameWindows(bool* p_open){
    const ImGuiViewport* main_viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(ImVec2(main_viewport->WorkPos.x + 650, main_viewport->WorkPos.y + 20), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(600, 400), ImGuiCond_FirstUseEver);
    
    if(ImGui::Begin("made by charmhacker", p_open)){
        
        if (ImGui::CollapsingHeader("ESP")){
            ImGui::Checkbox("Enable ESP ", &Esp);
            ImGui::Checkbox("Enable Lines", &ESPLine);
            ImGui::Checkbox("Enable Boxes", &ESPBox);
			ImGui::Checkbox("Enable Crosshair", &CrossF);
            ImGui::DragFloat("Line Thickness", &ThicknessLine, 0.05f, 0.0f, 15.0f);
            
        }
        
        if (ImGui::CollapsingHeader("Player")){
			ImGui::Checkbox("Spawn Padlock Key", &ItemSpawnCommit);
			
        
            
        }
        if (ImGui::CollapsingHeader("Enemy (Granny)")){
		
            ImGui::Checkbox("Set Position", &enemytp);
			ImGui::DragFloat("Enemy Pos X", &eposx, 0.05f, -350.0f, 350.0f);
			ImGui::DragFloat("Enemy Pos Y", &eposy, 0.05f, -350.0f, 350.0f);
			ImGui::DragFloat("Enemy Pos Z", &eposz, 0.05f, -350.0f, 350.0f);
			ImGui::Checkbox("Set Size", &esetscale);
			ImGui::DragFloat("Enemy Size", &isEnemyPlayerSizex, 0.05f, 0.0f, 25.0f);
			
			
        }
        if (ImGui::CollapsingHeader("Camera")){
            ImGui::Checkbox("Set FOV", &fov);
			ImGui::DragFloat("FOV Value", &fieldofview, 0.05f, 0.0f, 180.0f);
            
        }
    }
	
	
	
	
	
	   for (int i = 0; i < players.size(); i++) {
            void *Player;
            if (i < players.size()) 
            Player = players[i];
	   Vector3 PlayerPos = getPosition(Player);
               
                Vector3 Head = Vector3(PlayerPos.x, PlayerPos.y + 1.6f,PlayerPos.z);
                Vector3 Bottom = Vector3(PlayerPos.x, PlayerPos.y,PlayerPos.z);

                auto HeadPosition = WorldToScreenPoint(get_main(), Head);
                auto BottomPosition = WorldToScreenPoint(get_main(), Bottom);
	
	
	
	if (fov) {
	        set_fieldOfView(get_main(), fieldofview);
	}
	
		if (esetscale) {
                set_localScale(get_transform(Player), Vector3(isEnemyPlayerSizex, isEnemyPlayerSizex, isEnemyPlayerSizex));
            }
			
			if (enemytp) {
				set_position(get_transform(Player), Vector3(PlayerPos.x = eposx, PlayerPos.y = eposy, PlayerPos.z = eposz));
				}
				
	if (CrossF){
                    DrawAddLine::DrawCrosshair(ImVec4(1, 0, 0, 1), Vector2((glWidth * 0.5f), (glHeight * 0.5f)),30.0f);
                }
   
   if (Esp){
    
		if (CrossF){
                    DrawAddLine::DrawCrosshair(ImVec4(1, 0, 0, 1), Vector2((glWidth * 0.5f), (glHeight * 0.5f)),25.0f);
                }
       
			
			
            if(Player != NULL && get_main() !=NULL) {
				 
           
                if (HeadPosition.z < 1.f) continue;
                if (BottomPosition.z < 1.f) continue;

                float boxHeight = abs(HeadPosition.y - BottomPosition.y);
                float boxWidth = boxHeight * 0.65f;
                Rect playerRect(HeadPosition.x - (boxWidth / 2), (glHeight - HeadPosition.y - 5.0f), boxWidth, boxHeight);
                
                if (ESPBox) {
                    DrawAddLine::DrawBox(playerRect, ImVec4(1, 0, 0, 1));
}
                if (ESPLine){
                    DrawAddLine::DrawLine(ImVec2(glWidth * 0.5f, glHeight * 0.0f),
                                          ImVec2(HeadPosition.x,
                                                 glHeight - HeadPosition.y),
                                          ImVec4(1, 0, 0, 1), ThicknessLine);
                }
              
                
               /* if (ESPName){
                    DrawAddLine::DrawText2(30.0f,
                                ImVec2(BottomPosition.x - (boxWidth / 2), glHeight - BottomPosition.y + 100.0f),
                                ImVec4(1, 0, 0, 1),
                                ("Enemy"));
                    
                    DrawAddLine::DrawHorizontalHealthBar(
                                    Vector2(isPlayerLocation.x - 50.0f, glHeight - isPlayerLocation.y - 120.0f),
                                    isBoxWidth,
                                    100.0f,
                                    GetPlayerHealth(Player));
                    }
                    
                    
                if(EspObject) {
                    std::string Allplayers;     
                    Allplayers += "All Players: ";
                    Allplayers += std::to_string((int32_t) players.size());
                    
                   
  
                    DrawAddLine::DrawText2(80.0f,
                                ImVec2(glWidth * 0.5f - 100.0f, glHeight * 0.0f + 80.0f),
                                ImVec4(1, 0, 0, 1),
                                Allplayers.c_str());    
                }
                if(EspDistance){
                    char extra[30];
                    //float DistanceTo = DrawAddLine::get_3D_Distance(MyPos.x, MyPos.y, MyPos.z, PlayerPos.x, PlayerPos.y, PlayerPos.z);                  
                    sprintf(extra, "%0.0f m", distance);
                    DrawAddLine::DrawText2(40.0f,
                                ImVec2(playerRect.x + (playerRect.width / 2), playerRect.y + playerRect.height + 50.5f),
                                ImVec4(1, 1, 1, 1),
                                extra);
                }*/
            }
        }
    }
    ImGui::End();
}



	
	
void SetupImgui() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float)glWidth, (float)glHeight);
    ImGui_ImplOpenGL3_Init("#version 100");
    ImFontConfig font_cfg;
    font_cfg.SizePixels = 48.0f;
    io.Fonts->AddFontFromMemoryTTF(Roboto_Regular, 43, 43.0f);
    ImGui::GetStyle().ScaleAllSizes(6.0f);
	ImGui::GetStyle().WindowRounding = 25.0f;
    
    ImGuiStyle& style = ImGui::GetStyle();

        
      //style.FrameBorderSize = 1.5f;
        
}


EGLBoolean (*old_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH, &glWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &glHeight);
    if (!setup) {
        SetupImgui();
        setup = true;
    }
    ImGuiIO &io = ImGui::GetIO();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(glWidth, glHeight);
    ImGui::NewFrame();
    ImGui::ShowExampleGameWindows();
    ImGui::Render();
    ImGui::EndFrame();
    glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return old_eglSwapBuffers(dpy, surface);
}




void *hack_thread(void *) {
    /*
    do {
        sleep(10);
    } while (!isLibraryLoaded("libil2cpp.so"));
    */
    ProcMap il2cppMap;
    do {
        il2cppMap = KittyMemory::getLibraryMap(libName);
        sleep(1);
    } while (!isLibraryLoaded(libName));
    
    
    
    Screen_get_height = (int (*)())
                getAbsoluteAddress("libil2cpp.so", 0x95BA38);//Screen
    Screen_get_width = (int (*)()) 
                getAbsoluteAddress("libil2cpp.so", 0x95B9F0);//Screen
    
                
    WorldToScreenPoint = (Vector3(*)(void*, Vector3)) 
                getAbsoluteAddress("libil2cpp.so", 0x962E1C);//Camera WorldToScreenPoint(Vector3 position)
    Transform_get_position = (Vector3 (*)(void*)) 
                getAbsoluteAddress("libil2cpp.so", 0xAE0608);//Transform get_position
    get_position = (void (*)(void *, Vector3*)) 
                getAbsoluteAddress("libil2cpp.so", 0xAE0688);//Transform get_position_Injected
    get_transform = (void *(*)(void*)) 
                getAbsoluteAddress("libil2cpp.so", 0x96528C);//Component get_transform
    get_main = (void*(*)()) 
                getAbsoluteAddress("libil2cpp.so", 0x963478);//Camera get_main
    
				set_localScale = (void (*) (void *, Vector3))getAbsoluteAddress("libil2cpp.so", 0xAE167C);
				set_fieldOfView = (void (*) (void *, float))getAbsoluteAddress("libil2cpp.so", 0x961A84);
				
                
    MSHookFunction((void *)getAbsoluteAddress("libil2cpp.so", 0x59F5DC),
                                            (void *) &Player_update,
                                            (void **) &old_Player_update);
    
											
											
											
											 
											
					
											
                                            
        /*
        MemoryPatch::createWithHex("libil2cpp.so", 
                0x821E28, 
               "FA 04 44 E3 1E FF 2F E1").Modify();
               0x674E10 0x66CC78
            
     01 00 A0 E3 1E FF 2F E1 = True or number 1
     02 00 A0 E3 1E FF 2F E1 = Number 2
     07 00 A0 E3 1E FF 2F E1 = Number 7
     0A 00 A0 E3 1E FF 2F E1 = Number 10
     0F 00 A0 E3 1E FF 2F E1 = Number 15
     10 00 A0 E3 1E FF 2F E1 = Number 16
     11 00 A0 E3 1E FF 2F E1 = Number 17
     01 00 A0 E3 1E FF 2F E1 = 1/True
     00 00 A0 E3 1E FF 2F E1 = 0/False
     FA 04 44 E3 1E FF 2F E1 = FLOAT/2000
     c6 02 44 e3 1e ff 2f e1 = FLOAT/99
     20 02 44 E3 1E FF 2F E1 = FLOAT/40
     C8 02 44 E3 1E FF 2F E1 = FLOAT/100
     C0 0F 43 E3 1E FF 2F E1 = FLOAT/1.5
     37 00 A0 E3 1E FF 2F E1 = 50 INT
     FF 00 A0 E3 1E FF 2F E1 = 255 INT
     E7 03 00 E3 1E FF 2F E1 = 999 INT
     DC 0F 0F E3 1E FF 2F E1 = 65500/INT
     FF 09 0C E3 00 10 A0 E3 9A 0B 43 E3 1E FF 2F E1 = 999,999,999 FLOAT
     */
     
    pthread_exit(nullptr);
    return nullptr;
}

void *imgui_go(void *) {
    address = findLibrary("libil2cpp.so");
    auto addr = (uintptr_t)dlsym(RTLD_NEXT, "eglSwapBuffers");
    DobbyHook((void *)addr, (void *)hook_eglSwapBuffers, (void **)&old_eglSwapBuffers);
    pthread_exit(nullptr);
    return nullptr;
}

__attribute__((constructor))
void lib_main() {
    pthread_t ptid;
    pthread_create(&ptid, NULL, imgui_go, NULL);
    pthread_t hacks;
    pthread_create(&hacks, NULL, hack_thread, NULL);
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void * reserved) {
    JNIEnv *env;
    vm->GetEnv((void **) &env, JNI_VERSION_1_6);
    void *sym_input = DobbySymbolResolver(("/system/lib/libinput.so"), ("_ZN7android13InputConsumer21initializeMotionEventEPNS_11MotionEventEPKNS_12InputMessageE"));
    if (NULL != sym_input) {
        DobbyHook((void *)sym_input, (void *) myInput, (void **)&origInput);
    }
    return JNI_VERSION_1_6;
}
