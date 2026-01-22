#ifndef DISPLAY_H
#define DISPLAY_H

#include "raylib.h"
#include <vector>
#include <string>


// TRUTH TABLE GENERATOR
// This function draws the truth table of the minimized function using built-in 
// imgui table function
void DrawTruthTable(const std::vector<int>& minterms);

// CIRCUIT DIAGRAM GENERATOR
// This function draws the circuit using ImGui DrawList and dynamically figures out
// the number of gates and their positions based on the minimized expression
void DrawCircuit(std::vector<char> tokens, Texture2D tOR, Texture2D tAND);

// STATISTICS DISPLAY
// This function displays the number of gates in the original expression and in the 
// minimized expression and displays the % reduction in the cost
void DrawGateStatistics(int originalGates, int minimizedGates);

#endif 




