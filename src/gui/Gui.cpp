#include "Gui.hpp"
#include "imgui.h"
#include "../core/Config.hpp"
#include "../core/Process.hpp"
#include "../core/Threads.hpp"
#include <windows.h>
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

// External config
extern Config g_Config;
extern const char* CONFIG_FILE;

namespace Gui {

    // GUI State
    static bool g_ShowAddAppPopup = false;
    static bool g_ShowThreadSelectPopup = false;
    static std::map<std::string, DWORD> g_CurrentGuiProcesses; 

    // Thread Selection State
    static std::string g_SelectedExeForThreads;
    static std::vector<uint32_t> g_CurrentThreadList;
    static std::vector<uint32_t> g_SelectedThreadIds; 

    void RefreshGuiProcesses() {
        g_CurrentGuiProcesses = Core::Process::GetGuiProcesses();
    }

    void DrawAddAppPopup() {
        if (g_ShowAddAppPopup) {
            ImGui::OpenPopup("Add Application");
            g_ShowAddAppPopup = false;
            RefreshGuiProcesses();
        }

        if (ImGui::BeginPopupModal("Add Application", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
            static int selected_idx = -1;
            std::vector<std::string> exes;
            for (auto& pair : g_CurrentGuiProcesses) exes.push_back(pair.first);

            if (ImGui::BeginListBox("Running Apps", ImVec2(300, 200))) {
                for (int i = 0; i < (int)exes.size(); i++) {
                    if (ImGui::Selectable(exes[i].c_str(), selected_idx == i)) {
                        selected_idx = i;
                    }
                }
                ImGui::EndListBox();
            }

            if (ImGui::Button("Add", ImVec2(120, 0))) {
                if (selected_idx >= 0 && selected_idx < (int)exes.size()) {
                    std::string target = exes[selected_idx];
                    bool exists = false;
                    for(auto& e : g_Config.whitelist_exe) if(e == target) exists = true;
                    if(!exists) {
                        g_Config.whitelist_exe.push_back(target);
                        g_Config.Save(CONFIG_FILE);
                    }
                }
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
    }

    void DrawThreadSelectPopup() {
        if (g_ShowThreadSelectPopup) {
            ImGui::OpenPopup("Select Application Threads");
            g_ShowThreadSelectPopup = false;
            RefreshGuiProcesses();
        }
        
        if (ImGui::BeginPopupModal("Select Application Threads", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
            static int selected_idx = -1;
            std::vector<std::string> exes;
            for (auto& pair : g_CurrentGuiProcesses) exes.push_back(pair.first);

            ImGui::Text("Choose an application to map threads:");
            if (ImGui::BeginListBox("##AppList", ImVec2(300, 200))) {
                for (int i = 0; i < (int)exes.size(); i++) {
                    if (ImGui::Selectable(exes[i].c_str(), selected_idx == i)) {
                        selected_idx = i;
                    }
                }
                ImGui::EndListBox();
            }

            if (ImGui::Button("Select", ImVec2(120, 0))) {
                 if (selected_idx >= 0 && selected_idx < (int)exes.size()) {
                    g_SelectedExeForThreads = exes[selected_idx];
                    DWORD pid = g_CurrentGuiProcesses[g_SelectedExeForThreads];
                    g_CurrentThreadList = Core::Process::GetThreads(pid);
                    
                    if (g_Config.thread_targets.count(g_SelectedExeForThreads)) {
                        auto& t = g_Config.thread_targets[g_SelectedExeForThreads];
                        g_SelectedThreadIds.assign(t.begin(), t.end());
                    } else {
                        g_SelectedThreadIds.clear();
                    }

                    ImGui::CloseCurrentPopup();
                    ImGui::OpenPopup("Thread List");
                 }
            }
            ImGui::SameLine();
            if (ImGui::Button("Close", ImVec2(120, 0))) {
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        if (ImGui::BeginPopupModal("Thread List", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::Text("Threads for %s", g_SelectedExeForThreads.c_str());
            
            if (ImGui::BeginListBox("##Threads", ImVec2(350, 300))) {
                for (uint32_t tid : g_CurrentThreadList) {
                    char buf[128];
                    std::string desc = Core::Threads::GetThreadDescription((DWORD)tid);
                    if(desc.empty()) 
                        sprintf(buf, "%lu", (unsigned long)tid);
                    else
                        sprintf(buf, "%lu (%s)", (unsigned long)tid, desc.c_str());
                    
                    bool is_selected = false;
                    for(auto s : g_SelectedThreadIds) if(s == tid) is_selected = true;

                    if (ImGui::Selectable(buf, is_selected)) {
                        if (is_selected) {
                            g_SelectedThreadIds.erase(std::remove(g_SelectedThreadIds.begin(), g_SelectedThreadIds.end(), tid), g_SelectedThreadIds.end());
                        } else {
                            g_SelectedThreadIds.push_back(tid);
                        }
                    }
                }
                ImGui::EndListBox();
            }

            if (ImGui::Button("Save Threads", ImVec2(120, 0))) {
                std::vector<uint32_t> saved_ids;
                for(auto t : g_SelectedThreadIds) saved_ids.push_back(t);
                g_Config.thread_targets[g_SelectedExeForThreads] = saved_ids;
                g_Config.Save(CONFIG_FILE);
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Back/Cancel")) {
                 ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
    }

    void Init() {}

    void Render() {
        ImGuiIO& io = ImGui::GetIO();
        
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::Begin("Main", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

        ImGui::Columns(3, "MainCols", false);
        
        // --- Left: Settings ---
        ImGui::Text("Freeze Settings");
        ImGui::Separator();
        
        if (ImGui::Checkbox("Toggle Mode", &g_Config.toggle_mode)) g_Config.Save(CONFIG_FILE);
        if (ImGui::Checkbox("Timeout (Hold)", &g_Config.timeout_enabled)) g_Config.Save(CONFIG_FILE);
        
        ImGui::Text("Timeout Seconds");
        float timeout = (float)g_Config.timeout_seconds;
        ImGui::PushItemWidth(60);
        if (ImGui::InputFloat("##Timeout", &timeout, 0.0f, 0.0f, "%.1f")) {
            if(timeout > 0) {
                 g_Config.timeout_seconds = (double)timeout;
                 g_Config.Save(CONFIG_FILE);
            }
        }
        ImGui::PopItemWidth();

        ImGui::Dummy(ImVec2(0, 20)); // Spacer
        ImGui::TextDisabled("Hotkey: NUMPAD 3");
        ImGui::NextColumn();

        // --- Mid: Advanced ---
        ImGui::Text("Advanced");
        ImGui::Separator();
        
        if (ImGui::Checkbox("Thread Mode", &g_Config.thread_mode)) g_Config.Save(CONFIG_FILE);
        
        ImGui::TextColored(ImVec4(1, 0.6f, 0, 1), "Default: Suspend Process");
        ImGui::TextWrapped("Thread mode is experimental and suspends only SELECTED threads (or none if default).");
        
        ImGui::Dummy(ImVec2(0, 10)); // Spacer
        ImGui::TextDisabled("Typical Threads:\n Main Loop\n Physics\n Network");

        if (ImGui::Button("Select Threads", ImVec2(-1, 30))) {
            g_ShowThreadSelectPopup = true;
        }
        ImGui::NextColumn();

        // --- Right: Whitelist ---
        ImGui::Text("Whitelist");
        ImGui::Separator();

        ImGui::BeginListBox("##Whitelist", ImVec2(-1, 280)); // Use available vertical space
        for (const auto& exe : g_Config.whitelist_exe) {
            ImGui::Selectable(exe.c_str());
        }
        ImGui::EndListBox();

        if (ImGui::Button("Add Running App", ImVec2(-1, 30))) {
            g_ShowAddAppPopup = true;
        }
        
        ImGui::NextColumn();
        ImGui::End();

        // Draw Popups
        DrawAddAppPopup();
        DrawThreadSelectPopup();
    }

    void Cleanup() {}
}
