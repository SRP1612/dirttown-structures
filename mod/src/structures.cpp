// structures.cpp - Structures: bridges, retaining walls and culverts for the Dirt Town Mod Loader 4.0.
//
// Skeleton only: binds to the loader, logs, and toggles a small status window with the "show status" key.
// The plan is in dev/PLAN.md. Keys and settings: mod_configs\structures.ini (the [[setting]] rows of mod.toml).
// Written without a build or game to test on: the calls copy those of survey_design.cpp (Survey and Design).
#include <windows.h>
#include "modloader.h"
#include "imgui.h"

static const char* const MOD = "structures";
static const char* const kModVersion = "0.0.1";             // as mod.toml
static const MLApi* ml = nullptr;
static bool g_show = true;

static void OnFrame(uintptr_t site) {
    if (!site) return;
    if (ml->KeyPressed(MOD, "show status")) g_show = !g_show;
    if (!g_show) return;
    MLImGui g;                                                  // the game's ImGui context and allocator (sdk/modloader.h:71-86)
    if (!ml->ImGui(&g)) return;
    static bool allocSet = false;
    if (!allocSet) { ImGui::SetAllocatorFunctions((ImGuiMemAllocFunc)g.alloc, (ImGuiMemFreeFunc)g.free, g.user); allocSet = true; }
    ImGui::SetCurrentContext((ImGuiContext*)g.context);
    ImGui::SetNextWindowPos(ImVec2(16, 16), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("##structures_status", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                     ImGuiWindowFlags_NoNav | ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("STRUCTURES %s", kModVersion);
        ImGui::TextDisabled("skeleton: no structures yet");
    }
    ImGui::End();
}

BOOL WINAPI DllMain(HINSTANCE hi, DWORD why, LPVOID) {
    if (why != DLL_PROCESS_ATTACH) return TRUE;
    DisableThreadLibraryCalls(hi);
    if (!(ml = MLBind())) return TRUE;
    const bool f = ml->Subscribe(MOD, ML_FRAME, (void*)&OnFrame);
    char k[24] = "";
    ml->KeyName(MOD, "show status", k, sizeof k);
    ml->Log(MOD, "structures %s on game build %s: frame %d, status key %s", kModVersion,
            ml->version >= 3 && ml->game_id && *ml->game_id ? ml->game_id : "(unknown)", f, k);
    return TRUE;
}
