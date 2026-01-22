#include "raylib.h"
#include "C:\rlImGui\rlImGui.h"
#include "C:\imgui\imgui.h"
#include "../include/display.h" 
#include "../include/tokenizer.h"
#include "../include/mintermsgenerator.h"
#include "../include/minimizer.h"
#include "../include/animation.h"
#include <string>
#include <vector>

using namespace std;

// UI Colors
const ImVec4 BG_COLOR = ImVec4(0.96f, 0.97f, 0.98f, 1.0f);       // #f5f7fa
const ImVec4 PANEL_COLOR = ImVec4(0.89f, 0.91f, 0.94f, 1.0f);    // #e2e8f0
const ImVec4 ACCENT_COLOR = ImVec4(0.44f, 0.67f, 0.82f, 1.0f);   // #6fabd0 
const ImVec4 TEXT_COLOR = ImVec4(0.12f, 0.16f, 0.23f, 1.0f);     // #000000ff
const ImVec4 BORDER_COLOR = ImVec4(0.80f, 0.84f, 0.88f, 1.0f);   // #cbd5e1
const ImVec4 FRAME_BG =  ImVec4(1.0f, 1.0f, 1.0f, 1.0f);         // #ffffff
const ImVec4 ON_HOVER = ImVec4(0.50f, 0.72f, 0.88f, 1.0f);       // #80b8e0
const ImVec4 ON_ACTIVE = ImVec4(0.35f, 0.58f, 0.75f, 1.0f);      // #5994BF

int main() {
    int screenWidth = 1280;
    int screenHeight = 800;
    SetTargetFPS(60);
    InitWindow(screenWidth, screenHeight, "Logic++");
    SetWindowState(FLAG_WINDOW_MAXIMIZED | FLAG_WINDOW_RESIZABLE);
    SetTargetFPS(60);

    PlayAnimation();

    rlImGuiBeginInitImGui();
    
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear(); 
    io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeuib.ttf", 24.0f);
    
    // Theme Setup
    ImGuiStyle& style = ImGui::GetStyle();
    style.Colors[ImGuiCol_WindowBg] = BG_COLOR;
    style.Colors[ImGuiCol_ChildBg] = PANEL_COLOR;
    style.Colors[ImGuiCol_PopupBg] = PANEL_COLOR;
    style.Colors[ImGuiCol_Border] = BORDER_COLOR;
    style.Colors[ImGuiCol_FrameBg] = FRAME_BG; 
    style.Colors[ImGuiCol_FrameBgHovered] = BORDER_COLOR;
    style.Colors[ImGuiCol_FrameBgActive] = ACCENT_COLOR;
    style.Colors[ImGuiCol_TitleBg] = PANEL_COLOR;
    style.Colors[ImGuiCol_TitleBgActive] = PANEL_COLOR;
    style.Colors[ImGuiCol_Button] = ACCENT_COLOR;
    style.Colors[ImGuiCol_Text] = TEXT_COLOR;
    style.Colors[ImGuiCol_Header] = BORDER_COLOR;
    style.Colors[ImGuiCol_HeaderHovered] = BORDER_COLOR;
    style.Colors[ImGuiCol_HeaderActive] = BORDER_COLOR;
    style.Colors[ImGuiCol_Separator] = BORDER_COLOR;
    
    style.ChildRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.ItemSpacing = ImVec2(12, 10);    // used when imgui::spacing() is called
    style.WindowPadding = ImVec2(24, 8);    
    style.ScaleAllSizes(1.0f); 
    rlImGuiEndInitImGui();

    Texture2D gates[2] = {LoadTexture("assets/and.png"), LoadTexture("assets/or.png")};
    for(auto& t : gates) SetTextureFilter(t, TEXTURE_FILTER_BILINEAR);

    char input[500] = "x(y' + z) + (x + y)'"; // C-style array to store the input expression
    vector<int> minterms;       // vector to store minterms of the expression
    string minimized_expression; // string to store the minimized expression
    vector<char> tokens;        // vector to store the expression in tokenized form
    int nOriginal = 0, nMinimized = 0;    // no. of gates in original and minimized expressions

    // main application loop
    while (!WindowShouldClose()) {
        // these lines initialize the raylib frame
        BeginDrawing();
        ClearBackground(GetColor(0xf5f7faFF)); // #f5f7fa
        // this line initializes the imgui frame
        rlImGuiBegin();
        // this block of code creates the main window
        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize({(float)GetScreenWidth(), (float)GetScreenHeight()});
        ImGui::Begin("Main", 0, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus);
        
        // Header
        ImGui::BeginGroup();
        ImGui::SetWindowFontScale(3.2f);     // 3.2f font size for the heading
        ImGui::TextColored(ImVec4(0.1f, 0.1f, 0.2f, 1), "Logic++"); // black text 
        ImGui::EndGroup();
        ImGui::Spacing();

        // Input Panel
        ImGui::BeginChild("InputPanel", {0, 130}, true, ImGuiWindowFlags_NoScrollbar);
        {
            ImGui::SetWindowFontScale(1.5f);
            ImGui::Text("Boolean Expression");
            ImGui::SetWindowFontScale(1.2f);

            ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 230);
            
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {12, 10});
            bool enter = ImGui::InputText("##expr", input, 500, ImGuiInputTextFlags_EnterReturnsTrue);
            ImGui::PopStyleVar();

            ImGui::SameLine();
            if(ImGui::Button("Evaluate", {110, 48}) || enter) { 
                try {
                    string s = input;
                    if(!s.empty()) {
                        tokens = tokenizer(s);
                        vector<char> postfix = infix_to_postfix(tokens);
                        minterms = get_minterms(postfix);
                        minimized_expression = minimize(minterms);
                        nOriginal = count_gates(s);
                        nMinimized = count_gates(minimized_expression);
                    }
                } catch(...) {
                    minimized_expression = "Invalid";
                }
            }
            ImGui::SameLine();
            if(ImGui::Button("Random", {110, 48})) {
                 string randExpr = get_random_expression();
                 randExpr.copy(input, 500);       // convert the c++ string to c style string
                 input[randExpr.length()] = '\0'; // add the null character at the end
            }
        }
        ImGui::EndChild();
        ImGui::Spacing();

        // Split View
        ImGui::BeginChild("Split", {0, 0}, false);
        ImGui::Columns(2, "cols", false);
        ImGui::SetColumnWidth(0, GetScreenWidth() * 0.4f);

    
        // Left: Circuit
        ImGui::SetWindowFontScale(2.0f);
        ImGui::Text("Circuit Diagram");
        ImGui::SetWindowFontScale(1.5f);
        ImGui::Spacing();

        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        ImGui::BeginChild("CircPanel", {0, 0}, true);
        if(!minimized_expression.empty() && minimized_expression != "Invalid") {
            auto Tokens = tokenizer(minimized_expression);
            DrawCircuit(Tokens, gates[1], gates[0]);
        }
        ImGui::EndChild();
        ImGui::PopStyleColor();

        ImGui::NextColumn();

        // Right: Analysis
        ImGui::SetWindowFontScale(2.0f);
        ImGui::Text("Analysis");
        ImGui::SetWindowFontScale(1.5f);
        ImGui::Spacing();
        
        // 1. Minimized Expression and Gate Statistics (Top)
        ImGui::BeginChild("ResPanel", {0, 180}, true, ImGuiWindowFlags_NoScrollbar);
        ImGui::SetWindowFontScale(1.5f);
        ImGui::TextDisabled("Minimized Expression");
        ImGui::SetWindowFontScale(2.0f);
        
        char buffer[500] = "";
        strncpy(buffer, minimized_expression.c_str(), 500);
        
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {12, 10});
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
        ImGui::InputText("##minimized", buffer, 500, ImGuiInputTextFlags_ReadOnly);
        ImGui::PopStyleVar();

        ImGui::SetWindowFontScale(1.5f);
        DrawGateStatistics(nOriginal, nMinimized);
        ImGui::EndChild();
        ImGui::Spacing();

        // 2. Truth Table (Bottom - fills remaining space)
        ImGui::BeginChild("AnaPanel", {0, 0}, true); 
        ImGui::SetWindowFontScale(1.5f);
        ImGui::TextDisabled("Truth Table");
        DrawTruthTable(minterms);
        ImGui::EndChild();
        
        ImGui::EndChild();
        
        ImGui::End(); 
        rlImGuiEnd();
        EndDrawing();
    }

    for(Texture2D& t : gates) UnloadTexture(t);
    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
