#include "Output.h"
#include "Input.h"
#include "CellPosition.h"
#include "UI_Info.h"

int main()
{
    int x, y; // Dummy coordinates for GetPointClicked

    // 1. Test Constructor Output() & CreateWind()
    // Output() initializes the main GUI window, grid, status bar, and Design Mode toolbar
    Output* pOut = new Output();

    // Direct test of CreateWind (opens and immediately closes a small secondary window)
    window* pTestWind = pOut->CreateWind(300, 150, 50, 50);
    delete pTestWind;

    // 2. Test CreateInput()
    Input* pIn = pOut->CreateInput();

    // 3. Test PrintMessage() & ClearStatusBar()
    pOut->PrintMessage("Step 1: Window & Design Toolbar initialized. Click anywhere to test ClearStatusBar...");
    pIn->GetPointClicked(x, y);

    pOut->ClearStatusBar();
    pIn->GetPointClicked(x, y);

    // 4. Test ClearGridArea() & DrawCell() (Empty Cells vs. Card Cells)
    pOut->PrintMessage("Step 2: Testing ClearGridArea & DrawCell (empty and with card numbers). Click to continue...");
    pOut->ClearGridArea();

    CellPosition cell1(8, 0);   // Bottom-left cell (Cell 1)
    CellPosition cell2(8, 3);   // Bottom row
    CellPosition cell3(5, 5);   // Middle cell
    CellPosition cell4(1, 9);   // Near top-right

    pOut->DrawCell(cell1);          // Default cardNum = -1 (regular empty cell)
    pOut->DrawCell(cell2, 5);       // Cell containing Card #5
    pOut->DrawCell(cell3, 12);      // Cell containing Card #12
    pOut->DrawCell(cell4, 99);      // Cell containing Card #99
    pIn->GetPointClicked(x, y);

    // 5. Test DrawElevator()
    pOut->PrintMessage("Step 3: Testing DrawElevator on multiple cells. Click to continue...");
    CellPosition elevCell1(7, 2);
    CellPosition elevCell2(3, 6);

    pOut->DrawElevator(elevCell1);
    pOut->DrawElevator(elevCell2);
    pIn->GetPointClicked(x, y);

    // 6. Test DrawPlayer() (Single cell and multiple players sharing the same cell)
    pOut->PrintMessage("Step 4: Testing DrawPlayer (4 players across cells). Click to continue...");
    pOut->DrawPlayer(cell1, 0, RED);      // Player 0 on bottom-left
    pOut->DrawPlayer(cell1, 1, BLUE);     // Player 1 sharing bottom-left with Player 0
    pOut->DrawPlayer(cell3, 2, GREEN);    // Player 2 on middle cell
    pOut->DrawPlayer(cell4, 3, ORANGE);   // Player 3 near top-right
    pIn->GetPointClicked(x, y);

    // 7. Test CreatePlayModeToolBar() & PrintPlayersInfo()
    pOut->PrintMessage("Step 5: Switching to Play Mode Toolbar & printing players info. Click to exit...");
    pOut->CreatePlayModeToolBar();
    pOut->PrintPlayersInfo("P0(100, 0) | P1(100, 0) | P2(100, 0) | P3(100, 0)");
    pIn->GetPointClicked(x, y);

    // 8. Test CreateDesignModeToolBar() again before exit
    pOut->CreateDesignModeToolBar();
    pOut->PrintMessage("Step 6: Switched back to Design Mode Toolbar. Click to close and test ~Output()...");
    pIn->GetPointClicked(x, y);

    // 9. Test Destructor ~Output()
    delete pIn;
    delete pOut;

    return 0;
}