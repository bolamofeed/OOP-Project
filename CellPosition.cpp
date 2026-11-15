#include "CellPosition.h"
#include "UI_Info.h"

CellPosition::CellPosition () 
{
	vCell = -1; 
	hCell = -1; 
}

CellPosition::CellPosition (int v, int h)
{ 
	vCell = -1; 
	hCell = -1; 

	SetVCell(v);
	SetHCell(h);
}

CellPosition::CellPosition (int cellNum)
{
	(*this) = GetCellPositionFromNum(cellNum);
}

//TODO:DONE
bool CellPosition::SetVCell(int v) 
{
	if (v >= 0 && v <= 8) {
		vCell = v;
		return true;
	}
	return false;
}

//TODO:DONE
bool CellPosition::SetHCell(int h) 
{
	if (h >= 0 && h <= 8) {
		hCell = h;
		return true;
	}
	return false;
}

int CellPosition::VCell() const 
{
	return vCell;
}

int CellPosition::HCell() const 
{
	return hCell;
}

//TODO:DONE
bool CellPosition::IsValidCell() const 
{
	if(vCell>=0&&vCell<=8&&hCell>=0&&hCell<=10)
	return true;
	return false;
}

int CellPosition::GetCellNum() const
{
	return GetCellNumFromPosition(*this);
}

//TODO:DONE
int CellPosition::GetCellNumFromPosition(const CellPosition & cellPosition)
{
	int x=0;
	x = (8 - cellPosition.VCell()) * 11 + cellPosition.HCell() + 1;
	return x;
}

//TODO:DONE
CellPosition CellPosition::GetCellPositionFromNum(int cellNum)
{
	CellPosition cellPos(0, 0);
	cellPos.SetVCell(8 - (cellNum / 11));
	cellPos.SetHCell((cellNum % 11) - 1);
	return cellPos;
}

//TODO
void CellPosition::AddCellNum (int addedNum)
{
	
}
