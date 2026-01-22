#include "../include/display.h"
#include "C:\imgui\imgui.h"
#include "../include/utils.h"
#include <cstdio>
#include <raylib.h>
#include <string>
#include <vector>

using namespace std;

// THE CELL DRAWER 
void TableCell(int value, bool highlight, float rowHeight) {
    ImGui::TableNextColumn();
    
    // Convert int to string for display
    char buf[16]; snprintf(buf, 16, "%d", value);
    ImVec2 textSize = ImGui::CalcTextSize(buf);
    
    // Vertical Center
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + (rowHeight - textSize.y) * 0.5f - ImGui::GetStyle().CellPadding.y);
    
    // Horizontal Center
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (ImGui::GetColumnWidth() - textSize.x) * 0.5f);

    if(highlight) {
        const ImVec4 HIGHLIGHTED = ImVec4(0.1f, 0.2f, 0.1f, 1.0f); 
        ImGui::TextColored(HIGHLIGHTED, "%s", buf); 
    } else {
        ImGui::TextDisabled("%s", buf);
    }
}

// THE ROW MANAGER (Calls TableCell)
void DrawRow(int rowIndex, int x, int y, int z, const vector<int>& minterms, float rowHeight) {
    ImGui::TableNextRow(0, rowHeight);
    
    // Check if this row is a minterm
    bool isMinterm = false;
    for(int m : minterms) {
        if(m == rowIndex) {
            isMinterm = true;
            break;
        }
    }

    // Highlight row background
    if(isMinterm) {
        ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, 0xFFACEE86); // green highlight
    }

    // Draw the 4 cells for each of the rows 
    TableCell(x, isMinterm, rowHeight);
    TableCell(y, isMinterm, rowHeight);
    TableCell(z, isMinterm, rowHeight);
    TableCell(isMinterm ? 1 : 0, isMinterm, rowHeight);
}

// Draw the truth table using above helpers
void DrawTruthTable(const vector<int>& minterms) {
    ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.85f, 0.88f, 0.92f, 1.0f)); 
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.2f, 0.2f, 0.3f, 1.0f)); 

    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 10.0f);
    ImGui::BeginChild("TT_Container", {0, 0}, true, ImGuiWindowFlags_NoScrollbar);
    
    float availHeight = ImGui::GetContentRegionAvail().y;
    float rowHeight = (availHeight - 4.0f) / 9.0f;
    if (rowHeight < ImGui::GetTextLineHeightWithSpacing()) rowHeight = ImGui::GetTextLineHeightWithSpacing();

    if (ImGui::BeginTable("TT", 4, ImGuiTableFlags_RowBg)) {
        ImGui::TableSetupColumn("X", ImGuiTableColumnFlags_WidthStretch); 
        ImGui::TableSetupColumn("Y", ImGuiTableColumnFlags_WidthStretch); 
        ImGui::TableSetupColumn("Z", ImGuiTableColumnFlags_WidthStretch); 
        ImGui::TableSetupColumn("F", ImGuiTableColumnFlags_WidthStretch); 
        
        // Headers
        ImGui::TableNextRow(ImGuiTableRowFlags_Headers, rowHeight);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f)); 
        ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, 0xFF333333);
        
        const char* headers[] = {"X", "Y", "Z", "F"};
        for(int i=0; i<4; i++) {
            ImGui::TableSetColumnIndex(i);
            ImVec2 textSize = ImGui::CalcTextSize(headers[i]);
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + (rowHeight - textSize.y) * 0.5f - ImGui::GetStyle().CellPadding.y);
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (ImGui::GetColumnWidth() - textSize.x) * 0.5f);
            ImGui::Text("%s", headers[i]);
        }
        ImGui::PopStyleColor(1);

        // Data Rows
        DrawRow(0, 0, 0, 0, minterms, rowHeight);
        DrawRow(1, 0, 0, 1, minterms, rowHeight);
        DrawRow(2, 0, 1, 0, minterms, rowHeight);
        DrawRow(3, 0, 1, 1, minterms, rowHeight);
        DrawRow(4, 1, 0, 0, minterms, rowHeight);
        DrawRow(5, 1, 0, 1, minterms, rowHeight);
        DrawRow(6, 1, 1, 0, minterms, rowHeight);
        DrawRow(7, 1, 1, 1, minterms, rowHeight);

        ImGui::EndTable();
    }
    ImGui::EndChild();
    ImGui::PopStyleVar(1);
    ImGui::PopStyleColor(2); 
}


// this function takes the tokenized expression and returns a vector containing the 
// terms that are to be ORed in the original expression. It tells how many inputs we need 
// for the final OR gate in the circuit diagram
vector<string> getLayer1Gates(vector<char> tokens){
    vector<string> terms;
    string term = "";
    for(char c:tokens){
        switch(c){
            case '+':
            terms.push_back(term);
            term = ""; break;
            case '*':
            break;
            case '!':
            term += '\''; break;
            default:
            term += c;
        }
    }
    terms.push_back(term);
    return terms;
}

// this function takes a term and returns the number of variables in it
int countVars(string term){
    int varCount = 0;
    for (char c: term){
        if (!is_operator(c)){
            varCount++;
        }
    }
    return varCount;
}

void DrawWire(ImDrawList *drawList, float x1, float y1, float x2, float y2, ImU32 color){
    drawList->AddLine({x1, y1}, {x2, y1}, color, 2.0f);
    if(y1 != y2){
        drawList->AddLine({x2, y1}, {x2, y2}, color, 2.0f);
    }
}

void DrawGate(ImDrawList *drawList, Texture2D t, float x, float y){
    float w = 65.0, h = 55.0;
    drawList->AddImage((ImTextureID)(unsigned long long)t.id, {x, y-h/2}, {x+w,y+h/2}, {0,0}, {1,1}, 0xFFFFFFFF);
}



void DrawCircuit(vector<char> tokens, Texture2D tOR, Texture2D tAND) {
    vector<string> terms = getLayer1Gates(tokens); 

    ImDrawList  *drawList = ImGui::GetWindowDrawList();
    const ImVec2 cursorPos = ImGui::GetCursorScreenPos();
    const float availableWidth = ImGui::GetContentRegionAvail().x;
    const float availableHeight = ImGui::GetContentRegionAvail().y;
    ImU32 colorWire = 0xFFCCCCCC;
    ImU32 colorText = 0xFF000000; 
    ImU32 colorGateTint = 0xFFFFFFFF;

    float startX = cursorPos.x + 20;
    float andGateX = startX + 200;                      // draw first AND gates 200 pixels after the start
    float orGateX = andGateX + 200;                     // draw the OR gate 200 pixels farther from the AND
    float endX = cursorPos.x + availableWidth - 50;     // output line of the OR gate, showing F (function)
    float centerY = cursorPos.y + availableHeight / 2.0; // center of the circuit diagram
    bool needsOrGate = terms.size() > 1;                 // if there is more than one term then we need an OR gate

    // default spacing is 130.0f. If total height exceeds the available, then spacing is shrinked.
    float minSpacing = 40.0f; // minimum spacing is 40.0f
    float gateSpacing = 130.0f;
    
    // check if default spacing is suitable
    float requiredHeight = (terms.size() + 1) * 130.0f;
    if (requiredHeight > availableHeight) {
        // calculate new spacing to fit exactly in availableHeight with some extra top-bottom padding
        gateSpacing = availableHeight / (terms.size() + 2);
    }

    float totalGatesHeight = (terms.size() - 1) * gateSpacing;
    float startY = centerY - totalGatesHeight / 2.0;

    // main drawing loop
    for (int i = 0, length = terms.size(); i < length; i++){
        string term = terms[i];
        float currentY = startY + i * gateSpacing;
        int vars = countVars(term);
        // scale text size
        drawList->AddText(ImGui::GetFont(), ImGui::GetFontSize() * 1.5f, {startX, currentY - 10}, colorText, term.c_str());

        float targetX = needsOrGate ? orGateX : endX;
        float targetY = needsOrGate ? centerY : currentY;

        if(vars > 1){
            DrawWire(drawList, startX + 40, currentY, andGateX-1, currentY, colorWire);
            DrawGate(drawList, tAND, andGateX, currentY);
            DrawWire(drawList, andGateX + 62, currentY, targetX, targetY, colorWire);
        }
        else{
            DrawWire(drawList, startX + 40, currentY, targetX, targetY, colorWire);
        }
    }

    if(needsOrGate){
        DrawGate(drawList, tOR, orGateX, centerY);
        DrawWire(drawList, orGateX + 62, centerY, endX, centerY, colorWire);
    }
    drawList->AddText(ImGui::GetFont(), ImGui::GetFontSize() * 1.5f, {endX, centerY - 10}, colorText, "F");
   
}

void DrawGateStatistics(int originalGateCount, int minimizedGateCount) {
    if(originalGateCount > 0) {
        float reductionPercentage = 100.0 * (1.0 - (float)minimizedGateCount/originalGateCount);
        ImGui::TextColored({0.2f, 0.2f, 0.3f, 1}, "Original Gate Count: %d      Reduced Gate Count: %d", originalGateCount, minimizedGateCount);
        ImGui::SameLine();
        ImGui::TextColored({0.2f, 0.6f, 0.2f, 1}, "(Decrease in Cost: %.1f%%)", reductionPercentage);
    } else ImGui::Text("Gates: %d", minimizedGateCount);
}


