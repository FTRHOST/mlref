#pragma once

struct sConfig {
    struct sESP {
        struct sPlayer {
            bool Line;
            bool Box;
            bool Health;
            bool Name;
            bool Distance;
            bool Hero;
            bool CoolDown;
            bool Alert;
            bool Visible;
        };
        sPlayer Player{0};

        struct sMonster {
            bool Box;
            bool Health;
            bool Name;
            bool Alert;
        };
        sMonster Monster{0};
    };
    sESP ESP{0};

    struct sVisual {
        bool UnlockSkin;
        bool MaphackIcon;
		bool HealthBar;
    };
    sVisual Visual{0};
};
sConfig Config{0};

//MapHeck
bool FullSight = false;

bool (*oFullSight)(void *thiz, void *oneArgs);
bool _FullSight(void *thiz, void *oneArgs) {
 if (thiz != NULL && FullSight) {
  return (bool) true;
 }
 return oFullSight(thiz, oneArgs);
}

void FullSightHook() {
 Tools::Hook((void *) Il2CppGetMethodOffset(OBFUSCATE("Assembly-CSharp.dll"), OBFUSCATE(""), OBFUSCATE("ShowEntity"), OBFUSCATE("CanSight"), 1), (void *) _FullSight, (void **) &oFullSight);
}

bool isOutsideScreen(ImVec2 pos, ImVec2 screen) {
    if (pos.y < 0) {
        return true;
    }
    if (pos.x > screen.x) {
        return true;
    }
    if (pos.y > screen.y) {
        return true;
    }
    return pos.x < 0;
}

ImVec2 pushToScreenBorder(ImVec2 Pos, ImVec2 screen, int offset) {
    int x = (int) Pos.x;
    int y = (int) Pos.y;
    if (Pos.y < 0) {
        // top
        y = -offset;
    }
    if (Pos.x > screen.x) {
        // right
        x = (int) screen.x + offset;
    }
    if (Pos.y > screen.y) {
        // bottom
        y = (int) screen.y + offset;
    }
    if (Pos.x < 0) {
        // left
        x = -offset;
    }
    return ImVec2(x, y);
}

void DrawCircleHealth(ImVec2 position, int health, int max_health, float radius) {
    float a_max = ((3.14159265359f * 2.0f));
    ImU32 healthColor = IM_COL32(45, 180, 45, 255);
    if (health <= (max_health * 0.6)) {
        healthColor = IM_COL32(180, 180, 45, 255);
    }
    if (health < (max_health * 0.3)) {
        healthColor = IM_COL32(180, 45, 45, 255);
    }
    ImGui::GetForegroundDrawList()->PathArcTo(position, radius, (-(a_max / 4.0f)) + (a_max / max_health) * (max_health - health), a_max - (a_max / 4.0f));
    ImGui::GetForegroundDrawList()->PathStroke(healthColor, ImDrawFlags_None, 4);
}

static float SetFieldOfView = 0, GetFieldOfView = 0;

void DroneView() {
    if (GetFieldOfView == 0) {
        GetFieldOfView = get_fieldOfView();
    }
    if (SetFieldOfView > 0 && GetFieldOfView != 0) {
        set_fieldOfView((float)GetFieldOfView + SetFieldOfView);
    }
    if (SetFieldOfView == 0 && GetFieldOfView != 0) {
        set_fieldOfView((float)GetFieldOfView);
    }
}



//Draw ESP
void DrawESP(ImDrawList *draw, int screenWidth, int screenHeight, float screenDPi) {
    void *BattleBridge_Instance, *BattleManager_Instance, *LogicBattleManager_Instance;
    Il2CppGetStaticFieldValue("Assembly-CSharp.dll", "", "BattleData", "m_BattleBridge", &BattleBridge_Instance);
    if (BattleBridge_Instance) {
        auto _bStartBattle = *(bool *) ((uintptr_t)BattleBridge_Instance + BattleBridge_bStartBattle);
        if (_bStartBattle) {
            DroneView();
            Il2CppGetStaticFieldValue("Assembly-CSharp.dll", "", "BattleManager", "Instance", &BattleManager_Instance);
            if (BattleManager_Instance) {
                auto m_LocalPlayerShow = *(uintptr_t *) ((uintptr_t)BattleManager_Instance + BattleManager_m_LocalPlayerShow);
                if (m_LocalPlayerShow) {
                    auto selfPos = *(Vector3 *) ((uintptr_t)m_LocalPlayerShow + ShowEntity__Position);
                    if (selfPos != Vector3::zero()) {
                        auto SelfPosW2S = WorldToScreen(selfPos);
                        auto SelfPosVec2 = ImVec2(screenWidth - SelfPosW2S.x, SelfPosW2S.y);
                        if (SelfPosW2S.z > 0) {
                            SelfPosVec2 = ImVec2(SelfPosW2S.x, screenHeight - SelfPosW2S.y);
                        }
                        monoList<void **> *m_ShowPlayers = *(monoList<void **> **) ((uintptr_t)BattleManager_Instance + BattleManager_m_ShowPlayers);
                        if (m_ShowPlayers) {
                            for (int i = 0; i < m_ShowPlayers->getSize(); i++) {
                                auto Pawn = m_ShowPlayers->getItems()[i];
                                if (!Pawn) continue;
                                auto m_bSameCampType = *(bool *) ((uintptr_t)Pawn + EntityBase_m_bSameCampType);
                                if (m_bSameCampType) continue;
                                auto m_bDeath = *(bool *) ((uintptr_t)Pawn + EntityBase_m_bDeath);
                                if (m_bDeath) continue;
                                auto canSight = *(bool *) ((uintptr_t)Pawn + EntityBase_canSight);
                                auto CurHP = *(int *) ((uintptr_t)Pawn + EntityBase_m_Hp);
                                auto MaxHP = *(int *) ((uintptr_t)Pawn + EntityBase_m_HpMax);
                                auto _Position = *(Vector3 *) ((uintptr_t)Pawn + ShowEntity__Position);

                                auto *m_RoleName = *(MonoString **) ((uintptr_t)Pawn + ShowEntity_m_RoleName);
                                auto *m_HeroName = *(MonoString **) ((uintptr_t)Pawn + ShowPlayer_m_HeroName);

                                auto HeroID = *(int *) ((uintptr_t)Pawn + EntityBase_m_ID);

                                int Distance = (int) Vector3::Distance(selfPos, _Position);
                                auto RootPosW2S = WorldToScreen(_Position);
                                auto RootPosVec2 = Vector2(screenWidth - RootPosW2S.x, RootPosW2S.y);
                                if (RootPosW2S.z > 0) {
                                    RootPosVec2 = Vector2(RootPosW2S.x, screenHeight - RootPosW2S.y);
                                }
                                auto HeadPosVec2 = Vector2(RootPosVec2.x, RootPosVec2.y - (screenHeight / 6.35));

                                if (Config.ESP.Player.Visible) {
                                    if (canSight && !isOutsideScreen(ImVec2(RootPosVec2.x, RootPosVec2.y), ImVec2(screenWidth, screenHeight)))
                                        continue;
                                }
                                if (Config.ESP.Player.Line) {
                                    draw->AddLine(SelfPosVec2, ImVec2(RootPosVec2.x, RootPosVec2.y), IM_COL32(255, 255, 255, 255), 1.7f);
                                }
                                if (Config.ESP.Player.Box) {
                                    float boxHeight = abs(HeadPosVec2.y - RootPosVec2.y + 25);
                                    float boxWidth = boxHeight * 0.70f;
                                    ImVec2 vStart = {HeadPosVec2.x - (boxWidth / 2), HeadPosVec2.y + 25};
                                    ImVec2 vEnd = {vStart.x + boxWidth, vStart.y + boxHeight};
                                    draw->AddRect(vStart, vEnd, IM_COL32(255, 255, 255, 255), 0, 240, 1.7f);
                                }
                                if (Config.ESP.Player.Health) {
                                    float boxHeight = abs(HeadPosVec2.y - RootPosVec2.y + 25);
                                    float boxWidth = boxHeight * 0.70f;
                                    float PercentHP = ((float)CurHP * boxHeight) / (float)MaxHP;
                                    draw->AddRectFilled(ImVec2(RootPosVec2.x + (boxWidth / 2) + 5, RootPosVec2.y), ImVec2(RootPosVec2.x + (boxWidth / 2) + 15, RootPosVec2.y - PercentHP), IM_COL32(0, 255, 0, 255));
                                    draw->AddRect(ImVec2(RootPosVec2.x + (boxWidth / 2) + 5, RootPosVec2.y), ImVec2(RootPosVec2.x + (boxWidth / 2) + 15, HeadPosVec2.y + 25), IM_COL32(0, 0, 0, 255), 0, 240, 0.5);
                                }
                                if (Config.ESP.Player.Name || Config.ESP.Player.Hero) {
                                    if (Config.ESP.Player.Name && Config.ESP.Player.Hero) {
                                        if (m_RoleName && m_HeroName) {
                                            std::string strName = "[" + m_HeroName->toString() + "] " + m_RoleName->toString();
                                            auto textSize = ImGui::CalcTextSize2(strName.c_str(), 0, ((float) screenHeight / 39.0f));
                                            draw->AddText(NULL, ((float) screenHeight / 39.0f), {RootPosVec2.x - (textSize.x / 2), RootPosVec2.y + 5}, IM_COL32(255, 255, 255, 255), strName.c_str());
                                        }
                                    } else if (Config.ESP.Player.Name) {
                                        if (m_RoleName) {
                                            std::string strName = m_RoleName->toString();
                                            auto textSize = ImGui::CalcTextSize2(strName.c_str(), 0, ((float) screenHeight / 39.0f));
                                            draw->AddText(NULL, ((float) screenHeight / 39.0f), {RootPosVec2.x - (textSize.x / 2), RootPosVec2.y + 5}, IM_COL32(255, 255, 255, 255), strName.c_str());
                                        }
                                    } else if (Config.ESP.Player.Hero) {
                                        if (m_HeroName) {
                                            std::string strName = "[" + m_HeroName->toString() + "]";
                                            auto textSize = ImGui::CalcTextSize2(strName.c_str(), 0, ((float) screenHeight / 39.0f));
                                            draw->AddText(NULL, ((float) screenHeight / 39.0f), {RootPosVec2.x - (textSize.x / 2), RootPosVec2.y + 5}, IM_COL32(255, 255, 255, 255), strName.c_str());
                                        }
                                    }
                                }
                                if (Config.ESP.Player.Distance) {
                                    std::string strDistance = to_string(Distance) + " M";
                                    auto textSize = ImGui::CalcTextSize2(strDistance.c_str(), 0, ((float) screenHeight / 39.0f));
                                    draw->AddText(NULL, ((float) screenHeight / 39.0f), {RootPosVec2.x - (textSize.x / 2), RootPosVec2.y + 5}, IM_COL32(255, 255, 255, 255), strDistance.c_str());
                                }
                              
                                if (Config.ESP.Player.Alert && isOutsideScreen(ImVec2(RootPosVec2.x, RootPosVec2.y), ImVec2(screenWidth, screenHeight))) {
                                    ImVec2 hintDotRenderPos = pushToScreenBorder(ImVec2(RootPosVec2.x, RootPosVec2.y), ImVec2(screenWidth, screenHeight), - 50);
                                    ImVec2 hintTextRenderPos = pushToScreenBorder(ImVec2(RootPosVec2.x, RootPosVec2.y), ImVec2(screenWidth, screenHeight), - 50);
                                    draw->AddCircleFilled(hintDotRenderPos, 25, IM_COL32(255, 0, 0, 110));
                                    DrawCircleHealth(hintDotRenderPos, CurHP, MaxHP, 25);
                                    std::string strDistance = to_string(Distance) + " M";
                                    auto textSize = ImGui::CalcTextSize2(strDistance.c_str(), 0, ((float) screenHeight / 45.0f));
                                    draw->AddText(NULL, ((float) screenHeight / 45.0f), {hintTextRenderPos.x - (textSize.x / 2), hintTextRenderPos.y - 7}, IM_COL32(255, 255, 255, 255), strDistance.c_str());
                                    if (m_HeroName) {
                                        std::string strName = m_HeroName->toString();
                                        auto textSize = ImGui::CalcTextSize2(strName.c_str(), 0, ((float) screenHeight / 39.0f));
                                        draw->AddText(NULL, ((float) screenHeight / 39.0f), {hintTextRenderPos.x - (textSize.x / 2), hintTextRenderPos.y + 30}, IM_COL32(255, 255, 255, 255), strName.c_str());
                                        }
                            }
          
             
							}}}}
                                
                            
                       
         

                    monoList<void **> *m_ShowMonsters = *(monoList<void **> **) ((uintptr_t)BattleManager_Instance + BattleManager_m_ShowMonsters);
                    if (m_ShowMonsters) {
                        for (int i = 0; i < m_ShowMonsters->getSize(); i++) {
                            auto Pawn = m_ShowMonsters->getItems()[i];
                            if (!Pawn) continue;
                            auto m_ID = *(int *) ((uintptr_t)Pawn + EntityBase_m_ID);
                            if (MonsterToString(m_ID) == "") continue;
                            auto m_bSameCampType = *(bool *) ((uintptr_t)Pawn + EntityBase_m_bSameCampType);
                            if (m_bSameCampType) continue;
                            auto m_bDeath = *(bool *) ((uintptr_t)Pawn + EntityBase_m_bDeath);
                            if (m_bDeath) continue;
                            auto CurHP = *(int *) ((uintptr_t)Pawn + EntityBase_m_Hp);
                            auto MaxHP = *(int *) ((uintptr_t)Pawn + EntityBase_m_HpMax);
                            auto _Position = *(Vector3 *) ((uintptr_t)Pawn + ShowEntity__Position);
                            auto RootPosW2S = WorldToScreen(_Position);
                            auto RootPosVec2 = Vector2(screenWidth - RootPosW2S.x, RootPosW2S.y);
                            if (RootPosW2S.z > 0) {
                                RootPosVec2 = Vector2(RootPosW2S.x, screenHeight - RootPosW2S.y);
                            }
                            auto HeadPosVec2 = Vector2(RootPosVec2.x, RootPosVec2.y - (screenHeight / 6.35));
                            if (Config.ESP.Monster.Box) {
                                float boxHeight = abs(HeadPosVec2.y - RootPosVec2.y);
                                float boxWidth = boxHeight * 0.75f;
                                ImVec2 vStart = {HeadPosVec2.x - (boxWidth / 2), HeadPosVec2.y};
                                ImVec2 vEnd = {vStart.x + boxWidth, vStart.y + boxHeight};
                                draw->AddRect(vStart, vEnd, IM_COL32(45, 180, 45, 255), 0, 240, 1.7f);
                            }
                            if (Config.ESP.Monster.Health) {
                                float boxHeight = abs(HeadPosVec2.y - RootPosVec2.y);
                                float boxWidth = boxHeight * 0.75f;
                                float PercentHP = ((float)CurHP * boxHeight) / (float)MaxHP;
                                draw->AddRectFilled(ImVec2(RootPosVec2.x + (boxWidth / 2) + 5, RootPosVec2.y), ImVec2(RootPosVec2.x + (boxWidth / 2) + 15, RootPosVec2.y - PercentHP), IM_COL32(45, 180, 45, 255));
                                draw->AddRect(ImVec2(RootPosVec2.x + (boxWidth / 2) + 5, RootPosVec2.y), ImVec2(RootPosVec2.x + (boxWidth / 2) + 15, HeadPosVec2.y), IM_COL32(0, 0, 0, 255), 0, 240, 0.5);
                            }
                            if (Config.ESP.Monster.Name) {
                                std::string strName = MonsterToString(m_ID);
                                auto textSize = ImGui::CalcTextSize2(strName.c_str(), 0, ((float) screenHeight / 39.0f));
                                draw->AddText(NULL, ((float) screenHeight / 39.0f), {RootPosVec2.x - (textSize.x / 2), RootPosVec2.y + 25}, IM_COL32(255, 255, 255, 255), strName.c_str());
                            }
                            if (Config.ESP.Monster.Alert) {
                                if (m_ID == 2002 && CurHP < MaxHP) {
                                    std::string strAlert = "[ALERT] Lord is under attack!";
                                    auto textSize = ImGui::CalcTextSize2(strAlert.c_str(), 0, ((float) screenHeight / 31.0f));
                                    draw->AddText(NULL, ((float) screenHeight / 31.0f), {(float)(screenWidth / 2) - (textSize.x / 2), (float)(screenHeight - screenHeight) + (float)(screenHeight / 8.7f)}, IM_COL32(255, 255, 255, 255), strAlert.c_str());
                                }
                                if (m_ID == 2003 && CurHP < MaxHP) {
                                    std::string strAlert = "[ALERT] Turtle is under attack!";
                                    auto textSize = ImGui::CalcTextSize2(strAlert.c_str(), 0, ((float) screenHeight / 31.0f));
                                    draw->AddText(NULL, ((float) screenHeight / 31.0f), {(float)(screenWidth / 2) - (textSize.x / 2), (float)(screenHeight - screenHeight) + (float)(screenHeight / 8.7f)}, IM_COL32(255, 255, 255, 255), strAlert.c_str());
                               // }
                            }
                        }
                    }

                }
            }
        }
    }
}
