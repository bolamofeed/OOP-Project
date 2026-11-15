#include <iostream>
#include <string>
#include "CellPosition.h"

using namespace std;

void PrintStatus(const string& label, const CellPosition& pos) {
    cout << label << " -> (" << pos.VCell() << ", " << pos.HCell() << ")"
        << " | Valid: " << pos.IsValidCell();
    if (pos.IsValidCell()) {
        cout << " | CellNum: " << pos.GetCellNum();
    }
    cout << endl;
}

int main() {
    cout << boolalpha;

    // 1. Default Constructor: initializes to (-1, -1) [invalid]
    cout << "=== 1. Default Constructor ===" << endl;
    CellPosition pDefault;
    PrintStatus("pDefault", pDefault);

    // 2. Parameterized Constructor (v, h): valid corners & invalid inputs
    cout << "\n=== 2. Constructor (int v, int h) ===" << endl;
    CellPosition pBottomLeft(8, 0);    // Should be C1
    CellPosition pBottomRight(8, 10);  // Should be C11
    CellPosition pTopLeft(0, 0);       // Should be C89
    CellPosition pTopRight(0, 10);     // Should be C99
    CellPosition pInvalidCoord(9, 11); // Out of bounds

    PrintStatus("Bottom-Left  (8, 0) ", pBottomLeft);
    PrintStatus("Bottom-Right (8, 10)", pBottomRight);
    PrintStatus("Top-Left     (0, 0) ", pTopLeft);
    PrintStatus("Top-Right    (0, 10)", pTopRight);
    PrintStatus("Invalid      (9, 11)", pInvalidCoord);

    // 3. Parameterized Constructor (cellNum): 1 to 99, row wraps, & out-of-range
    cout << "\n=== 3. Constructor (int cellNum) ===" << endl;
    CellPosition c1(1);
    CellPosition c11(11);   // End of bottom row
    CellPosition c12(12);   // Start of second row from bottom
    CellPosition c89(89);   // Start of top row
    CellPosition c99(99);   // End of top row
    CellPosition cZero(0);  // Invalid
    CellPosition cOver(100);// Invalid

    PrintStatus("CellNum 1  ", c1);
    PrintStatus("CellNum 11 ", c11);
    PrintStatus("CellNum 12 ", c12);
    PrintStatus("CellNum 89 ", c89);
    PrintStatus("CellNum 99 ", c99);
    PrintStatus("CellNum 0  ", cZero);
    PrintStatus("CellNum 100", cOver);

    // 4. Setters (SetVCell, SetHCell), Getters (VCell, HCell), & IsValidCell
    cout << "\n=== 4. Setters, Getters & Partial Validity ===" << endl;
    CellPosition pSet;
    cout << "SetVCell(4)   [valid]:   " << pSet.SetVCell(4) << endl;
    cout << "IsValidCell (only V set):" << pSet.IsValidCell() << endl;
    cout << "SetHCell(10)  [valid]:   " << pSet.SetHCell(10) << endl;
    cout << "IsValidCell (both set):  " << pSet.IsValidCell() << endl;

    // Boundary rejections (should return false and keep (4, 10) unchanged)
    cout << "SetVCell(-1)  [invalid]: " << pSet.SetVCell(-1) << endl;
    cout << "SetVCell(9)   [invalid]: " << pSet.SetVCell(9) << endl;
    cout << "SetHCell(-1)  [invalid]: " << pSet.SetHCell(-1) << endl;
    cout << "SetHCell(11)  [invalid]: " << pSet.SetHCell(11) << endl;
    PrintStatus("After invalid sets (should stay 4, 10)", pSet);

    // 5. Static Conversion Methods
    cout << "\n=== 5. Static Conversions ===" << endl;
    CellPosition mid(4, 5); // Expected C50
    int numFromStatic = CellPosition::GetCellNumFromPosition(mid);
    cout << "GetCellNumFromPosition(4, 5): " << numFromStatic
        << " (Matches instance GetCellNum: " << (numFromStatic == mid.GetCellNum()) << ")" << endl;

    CellPosition fromStaticNum = CellPosition::GetCellPositionFromNum(50);
    PrintStatus("GetCellPositionFromNum(50)  ", fromStaticNum);

    // 6. AddCellNum(int addedNum)
    cout << "\n=== 6. AddCellNum ===" << endl;
    CellPosition mover(1); // Start at C1 (8, 0)
    PrintStatus("Start at C1         ", mover);

    mover.AddCellNum(5);   // Move to C6 (8, 5)
    PrintStatus("AddCellNum(5) -> C6 ", mover);

    mover.AddCellNum(6);   // Wrap across row boundary to C12 (7, 0)
    PrintStatus("AddCellNum(6) -> C12", mover);

    mover.AddCellNum(87);  // Jump to C99 (0, 10)
    PrintStatus("AddCellNum(87)-> C99", mover);

    mover.AddCellNum(5);   // Past grid end (C99 + 5)
    PrintStatus("AddCellNum(5) > C99 ", mover);

    return 0;
}