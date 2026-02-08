#include <iostream>
#include <stdio.h>
#include <string>
#include <unistd.h>
#include <stdint.h>
#include <inttypes.h>
#include <vector>
#include <map>
#include <chrono>
#include <fstream>
#include <thread>
#include <pthread.h>
#include <dirent.h>
#include <libgen.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/uio.h>
#include <fcntl.h>
#include <jni.h>
#include <android/log.h>
#include <elf.h>
#include <dlfcn.h>
#include <sys/system_properties.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include "Includes/Obfuscate.h"
#include "imgui.h"
#include "imgui_additional.h"
#include "backends/imgui_impl_android.h"
#include "backends/imgui_impl_opengl3.h"
#include "android_native_app_glue.h"
#include "fonts/GoogleSans.h"
#include "Icon.h"
#include "Iconcpp.h"

#include "struct/Vector3.hpp"
#include "struct/Vector2.h"
#include "struct/Color.h"
#include "struct/Rect.h"
#include "struct/Quaternion.h"
#include "struct/MonoString.h"

#include "unity/fake_dlfcn.h"
#include "unity/Il2Cpp.h"
#include "unity/Tools.h"
#include "unity/Unity.h"

#include "config/Setup.h"

#include "feature/GameClass.h"
#include "feature/ToString.h"
#include "feature/RoomInfo.h"
#include "feature/DrawESP.h"
#include "feature/UnlockSkin.h"
#include "feature/protection.h"
#include "Tools/Jni_Stuff.h"
#include "Tools/ImGuiStuff.h"

//SOURCE BY
//@SVCXSTOREE
//@XPLOITMOD

//JOIN CHANNEL TELEGRAM : https://t.me/XploitStoree
//SUBSCRIBE CHANNEL YOUTUBE : https://www.youtube.com/@XPLOITMOD

//TYPEE MOD : IMGUI INTERNAL


EGLBoolean (*orig_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
EGLBoolean _eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
	
	eglQuerySurface(dpy, surface, EGL_WIDTH, &glWidth);
	eglQuerySurface(dpy, surface, EGL_HEIGHT, &glHeight);
	
	if (glWidth <= 0 || glHeight <= 0) {
		return eglSwapBuffers(dpy, surface);
	}
    
    if (!g_Initialized) {
          ImGui::CreateContext();
          ImGuiStyle* style  = &ImGui::GetStyle();
	      style->WindowTitleAlign = ImVec2(0, 0.50);
	      style->FrameRounding = 6;
	      style->FrameBorderSize = 1;
	      style->WindowRounding = 5.3f;
	      style->ScrollbarRounding = 0;
	      style->FramePadding = ImVec2(8, 6);
	      style->ScaleAllSizes(2.0f);
	      style->ScrollbarSize /= 1;
	
          ImGui::StyleColorsLight();

        ImGuiIO* io = &ImGui::GetIO();
        io->IniFilename = nullptr;

        ImGui_ImplAndroid_Init();
        ImGui_ImplOpenGL3_Init("#version 300 es");

        ImFontConfig font_cfg;
        io->Fonts->AddFontFromMemoryCompressedTTF(GoogleSans_compressed_data, GoogleSans_compressed_size, 27.0f/*(float) get_dpi() / 14.0f*/, &font_cfg);

        g_Initialized = true;
    }

    ImGuiIO* io = &ImGui::GetIO();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(get_width(), get_height());
    ImGui::NewFrame();

    //DrawEsp
    DrawESP(ImGui::GetBackgroundDrawList(), get_width(), get_height(), get_dpi());
	
	//UnlockSkin
    UnlockSkin();

	//DrawMenu
     ImGui::SetNextWindowSize(ImVec2((float) get_width() * 0.35f, (float) get_height() * 0.75f), ImGuiCond_Once);
       if (ImGui::Begin("YOUR MOD NAME", 0, ImGuiWindowFlags_NoBringToFrontOnFocus)) { 
           if (ImGui::BeginTabBar("Tab", ImGuiTabBarFlags_FittingPolicyScroll)) {
            //TAP ESP
            if (ImGui::BeginTabItem("VISUAL")) {
                ImGui::BeginGroupPanel(" ", ImVec2(0.0f, 0.0f));
                ImGui::BeginGroupPanel("Player", ImVec2(0.0f, 0.0f));      
                ImGui::Checkbox("ESP Line", &Config.ESP.Player.Line);
                ImGui::Checkbox("ESP Box", &Config.ESP.Player.Box);
                ImGui::Checkbox("ESP Health", &Config.ESP.Player.Health);
                ImGui::Checkbox("ESP Name", &Config.ESP.Player.Name);
                ImGui::Checkbox("ESP Distance", &Config.ESP.Player.Distance);
                ImGui::Checkbox("ESP Hero", &Config.ESP.Player.Hero);
                ImGui::Checkbox("ESP Alert", &Config.ESP.Player.Alert);
                ImGui::Checkbox("Visible Check", &Config.ESP.Player.Visible);
                ImGui::Spacing();
                ImGui::EndGroupPanel();

                ImGui::SameLine();

                ImGui::BeginGroupPanel("", ImVec2(0.0f, 0.0f));

                ImGui::BeginGroupPanel("Monster", ImVec2(0.0f, 0.0f));
                ImGui::Checkbox("Monster Box", &Config.ESP.Monster.Box);
                ImGui::Checkbox("Monster Health", &Config.ESP.Monster.Health);
                ImGui::Checkbox("Monster Name", &Config.ESP.Monster.Name);
                ImGui::Checkbox("Monster Alert", &Config.ESP.Monster.Alert);
                ImGui::Spacing();
                ImGui::EndGroupPanel();

                ImGui::BeginGroupPanel("Additional", ImVec2(0.0f, 0.0f));
				ImGui::Checkbox("Unlock All Skins", &Config.Visual.UnlockSkin);
				ImGui::Checkbox("FullSight", &FullSight);
                ImGui::Text("Drone View:");
                ImGui::SliderFloat("##DroneView", &SetFieldOfView, 0, 30, "%.1f");
                ImGui::Spacing();
                ImGui::EndGroupPanel();

                ImGui::Spacing();
                ImGui::EndGroupPanel();

                ImGui::Spacing();
                ImGui::EndGroupPanel();

                ImGui::EndTabItem();
            }
			if (ImGui::BeginTabItem(OBFUSCATE("HOME"))) {
                static int e = 0;
                ImGui::BeginGroupPanel("Choose Themes", ImVec2(0.0f, 0.0f));
                ImGui::Spacing();
                ImGui::RadioButton(" CLASSIC ", &e, 1);
                ImGui::SameLine();
                ImGui::RadioButton(" DARK ", &e, 2);
                ImGui::SameLine();
                ImGui::RadioButton(" LIGHT ", &e, 3);
                switch (e) {
                    case 1: ImGui::StyleColorsClassic(); break;
                    case 2: ImGui::StyleColorsDark(); break;
                    case 3: ImGui::StyleColorsLight(); break;
                }
                ImGui::Spacing();
                ImGui::EndGroupPanel();
                ImGui::EndTabItem();
            }
            //TAP ROOM INFO
            if (ImGui::BeginTabItem("ROOM INFO")) {
                RoomInfoList();
                ImGui::TextColored(ImVec4(0.0f, 0.8f, 1.0f, 1.0f), "Team");
                if (ImGui::BeginTable("##Team", 6, ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersInner)) {
                    ImGui::TableSetupColumn("Name", 0, 150);
                    ImGui::TableSetupColumn("User ID", 0, 160);
                    ImGui::TableSetupColumn("Squad", 0, 190);
                    ImGui::TableSetupColumn("Rank", 0, 180);
                    ImGui::TableSetupColumn("Hero", 0, 130);
                    ImGui::TableSetupColumn("Spell", 0, 120);
                    ImGui::TableHeadersRow();
                    for (int row = 0; row < 5; row++) {
                        ImGui::TableNextRow();
                        for (int column = 0; column < 6; column++) {
                            ImGui::TableSetColumnIndex(column);
                            char buf[32];
                            if (column == 0) {
                                sprintf(buf, "%s", RoomInfo.PlayerB[row].Name.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 1) {
                                sprintf(buf, "%s", RoomInfo.PlayerB[row].UserID.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 2) {
                                sprintf(buf, "%s", RoomInfo.PlayerB[row].Squad.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 3) {
                                sprintf(buf, "%s", RoomInfo.PlayerB[row].Rank.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 4) {
                                sprintf(buf, "%s", RoomInfo.PlayerB[row].Hero.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 5) {
                                sprintf(buf, "%s", RoomInfo.PlayerB[row].Spell.c_str());
                                ImGui::TextUnformatted(buf);
                            }
                        }
                    }
                    ImGui::EndTable();
                }
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "Enemy");
                if (ImGui::BeginTable("##Enemy", 6, ImGuiTableFlags_BordersOuter | ImGuiTableFlags_BordersInner)) {
                    ImGui::TableSetupColumn("Name", 0, 150);
                    ImGui::TableSetupColumn("User ID", 0, 160);
                    ImGui::TableSetupColumn("Squad", 0, 190);
                    ImGui::TableSetupColumn("Rank", 0, 180);
                    ImGui::TableSetupColumn("Hero", 0, 130);
                    ImGui::TableSetupColumn("Spell", 0, 120);
                    ImGui::TableHeadersRow();
                    for (int row = 0; row < 5; row++) {
                        ImGui::TableNextRow();
                        for (int column = 0; column < 6; column++) {
                            ImGui::TableSetColumnIndex(column);
                            char buf[32];
                            if (column == 0) {
                                sprintf(buf, "%s", RoomInfo.PlayerR[row].Name.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 1) {
                                sprintf(buf, "%s", RoomInfo.PlayerR[row].UserID.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 2) {
                                sprintf(buf, "%s", RoomInfo.PlayerR[row].Squad.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 3) {
                                sprintf(buf, "%s", RoomInfo.PlayerR[row].Rank.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 4) {
                                sprintf(buf, "%s", RoomInfo.PlayerR[row].Hero.c_str());
                                ImGui::TextUnformatted(buf);
                            } else if (column == 5) {
                                sprintf(buf, "%s", RoomInfo.PlayerR[row].Spell.c_str());
                                ImGui::TextUnformatted(buf);
                            }
                        }
                    }
                    ImGui::EndTable();
                }
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }

    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    if (clearMousePos) {
        io->MousePos = ImVec2(-1, -1);
        clearMousePos = false;
    }
    return orig_eglSwapBuffers(dpy, surface);
}


void *main_thread(void *) {
    while (!m_IL2CPP) {
        m_IL2CPP = Tools::GetBaseAddress(m_IL2CPPLIB);
        sleep(1);
    }

    while (!m_ANDROID) {
        m_ANDROID = dlopen_ex("libandroid.so", RTLD_NOW);
        sleep(1);
    }
 
    while (!m_INPUT) {
        m_INPUT = dlopen_ex("libinput.so", RTLD_NOW);
        sleep(1);
    }


     while (!m_EGL) {
        m_EGL = dlopen_ex("libEGL.so", RTLD_NOW);
        sleep(1);
    }

    Il2CppAttach(m_IL2CPPLIB);
    sleep(5);

	//Touch
    DobbyHook((void *) dlsym_ex(m_INPUT, "_ZN7android13InputConsumer21initializeMotionEventEPNS_11MotionEventEPKNS_12InputMessageE"), (void *) myInput, (void **) &origInput);
    DobbyHook((void *) dlsym_ex(m_ANDROID, "ANativeWindow_getWidth"), (void *) _ANativeWindow_getWidth, (void **) &orig_ANativeWindow_getWidth);
    DobbyHook((void *) dlsym_ex(m_ANDROID, "ANativeWindow_getHeight"), (void *) _ANativeWindow_getHeight, (void **) &orig_ANativeWindow_getHeight);
    DobbyHook((void *) dlsym_ex(m_EGL, "eglSwapBuffers"), (void *) _eglSwapBuffers, (void **) &orig_eglSwapBuffers);

	//UnlockSkin
    DobbyHook((void *) SystemData_GetHeroSkin, (void *) GetHeroSkin, (void **) &oGetHeroSkin);
    DobbyHook((void *) SystemData_GetMCLimitSkin, (void *) GetMCLimitSkin, (void **) &oGetMCLimitSkin);
    DobbyHook((void *) SystemData_GetHeroHolyStatue, (void *) GetHeroHolyStatue, (void **) &oGetHeroHolyStatue);
    DobbyHook((void *) SystemData_IsCanUseSkin, (void *) IsCanUseSkin, (void **) &oIsCanUseSkin);
    DobbyHook((void *) SystemData_IsHaveSkin, (void *) IsHaveSkin, (void **) &oIsHaveSkin);
    DobbyHook((void *) SystemData_IsHaveSkinForever, (void *) IsHaveSkinForever, (void **) &oIsHaveSkinForever);
    DobbyHook((void *) SystemData_IsHaveStatue, (void *) IsHaveStatue, (void **) &oIsHaveStatue);
    DobbyHook((void *) SystemData_IsHaveStatueForever, (void *) IsHaveStatueForever, (void **) &oIsHaveStatueForever);
    DobbyHook((void *) SystemData_IsForbidStatue, (void *) IsForbidStatue, (void **) &oIsForbidStatue);
    DobbyHook((void *) SystemData_IsForbidSkin, (void *) IsForbidSkin, (void **) &oIsForbidSkin);
    DobbyHook((void *) SystemData_IsForbidARSkin, (void *) IsForbidARSkin, (void **) &oIsForbidARSkin);
    DobbyHook((void *) UIChooseHero_SendSelectSkin, (void *) SendSelectSkin,(void **) &oSendSelectSkin);
    DobbyHook((void *) UIRankHero_BatttleSelectSkin, (void *) BatttleSelectSkin2,(void **) &oBatttleSelectSkin2);
    DobbyHook((void *) UIRankHero_ChangeShow_SendUseSkin, (void *) SendUseSkin, (void **) &oSendUseSkin);
    DobbyHook((void *) BattleReceiveMessage_SetPlayerData, (void *) SetPlayerData, (void **) &oSetPlayerData);
    DobbyHook((void *) BattleReceiveMessage_SetPlayerData_, (void *) SetPlayerData_, (void **) &oSetPlayerData_);
    DobbyHook((void *) BattleReceiveMessage_AddPlayerInfo, (void *) AddPlayerInfo, (void **) &oAddPlayerInfo);
    DobbyHook((void *) BattleReceiveMessage_AddPlayerInfo_, (void *) AddPlayerInfo_, (void **) &oAddPlayerInfo_);
    DobbyHook((void *) GameServerConfig_SendRawData, (void *) SendRawData, (void **) &oSendRawData);
    
	//Bypass Dns
	DobbyHook(Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), "System/Net", OBFUSCATE("Dns"), OBFUSCATE("GetHostByName_internal"), 4), (void *) oDns_GetHostByName_internal, (void **) &Dns_GetHostByName_internal);
    DobbyHook(Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), "System/Net", OBFUSCATE("Dns"), OBFUSCATE("GetHostByAddr_internal"), 4), (void *) oDns_GetHostByAddr_internal, (void **) &Dns_GetHostByAddr_internal);
    DobbyHook(Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), "System/Net", OBFUSCATE("Dns"), OBFUSCATE("hostent_to_IPHostEntry"), 3), (void *) oDns_hostent_to_IPHostEntry, (void **) &Dns_hostent_to_IPHostEntry);
    DobbyHook(Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), "System/Net", OBFUSCATE("Dns"), OBFUSCATE("GetHostByAddressFromString"), 2), (void *) oDns_GetHostByAddressFromString, (void **) &Dns_GetHostByAddressFromString);
    DobbyHook(Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), "System/Net", OBFUSCATE("Dns"), OBFUSCATE("GetHostEntry"), 1), (void *) oDns_GetHostEntry, (void **) &Dns_GetHostEntry);
    DobbyHook(Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), "System/Net", OBFUSCATE("Dns"), OBFUSCATE("GetHostEntry"), 1), (void *) oDns_GetHostEntry, (void **) &Dns_GetHostEntry);
    DobbyHook(Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), "System/Net", OBFUSCATE("Dns"), OBFUSCATE("GetHostAddresses"), 1), (void *) oDns_GetHostAddresses, (void **) &Dns_GetHostAddresses);
    DobbyHook(Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), "System/Net", OBFUSCATE("Dns"), OBFUSCATE("GetHostByName"), 1), (void *) oDns_GetHostByName, (void **) &Dns_GetHostByName);
    DobbyHook((void *) (uintptr_t)Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), "System/Runtime/Remoting", OBFUSCATE("ServerIdentity"), OBFUSCATE("DisposeServerObject")), (void *) DisposeServerObject, (void **) &oDisposeServerObject);
    DobbyHook((void *) (uintptr_t)Il2CppGetMethodOffset("Assembly-CSharp.dll", "", "GameMain", "PlugInTesting", 0), (void *) PlugInTesting, (void **) &oPlugInTesting);
    DobbyHook((void *) (uintptr_t)Il2CppGetMethodOffset("Assembly-CSharp.dll", "", "APKSignature", "IsSignatureSame", 0), (void *) IsSignatureSame, (void **) &oIsSignatureSame);
    DobbyHook((void *) (uintptr_t)Il2CppGetMethodOffset("Assembly-CSharp.dll", "", "GameReceiveMessage", "SendGameReport", 0), (void *) SendGameReport, (void **) &oSendGameReport); 
   
    DobbyHook((void *) DobbySymbolResolver(OBFUSCATE("/system/lib/libEGL.so"), OBFUSCATE("eglSwapBuffers")), (void *) _eglSwapBuffers, (void **) &orig_eglSwapBuffers);
	
    FullSightHook();
	UnlockSkin();
    pthread_t t;
    return 0;
}

__attribute__((constructor))
void lib_main() {
    pthread_t ptid;
    pthread_create(&ptid, NULL, main_thread, NULL);
}

JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM *vm, void *reserved) {
	jvm = vm;
    JNIEnv *env;
    if (vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK) {
        return JNI_ERR;
    }
    return JNI_VERSION_1_6;
}
