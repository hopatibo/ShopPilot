//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// colorlis.cpp : implementation file
//

#include "stdafx.h"
//#include "CEdit.h"
#include "colorlis.h"
#include "../resource.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CColorMenu

int BASED_CODE CColorMenu::indexMap[17] = {
	0, 		//black
	1, 		//dark red
	2, 		//dark green
	3, 		//light brown
	4, 		//dark blue
	5, 		//purple
	6, 		//dark cyan
	12, 	//gray
	7, 		//light gray
	13, 	//red
	14, 	//green
	15, 	//yellow
	16, 	//blue
	17, 	//magenta
	18, 	//cyan
	19, 	//white
	0};		//automatic

	CColorMenu::CColorMenu(UINT idStart) :
		m_idStart(idStart), m_idCurent(idStart), m_idEnd(idStart+16)
{
	VERIFY(CreatePopupMenu());
	ASSERT(GetMenuItemCount()==0);

	for (int i=0; i<=16; i++)
		VERIFY(AppendMenu(MF_OWNERDRAW, m_idStart+i, (LPCTSTR)(ID_COLOR0+i)));

}

COLORREF CColorMenu::GetColor(CColorMenu* pMenu, UINT id)
{
	ASSERT(id >= pMenu->m_idStart);
	ASSERT(id <= pMenu->m_idEnd);
	if (id == pMenu->m_idEnd) // autocolor
		return ::GetSysColor(COLOR_WINDOWTEXT);
	else
	{
		CPalette* pPal = CPalette::FromHandle( (HPALETTE) GetStockObject(DEFAULT_PALETTE));
		ASSERT(pPal != NULL);
		PALETTEENTRY pe;
		if (pPal->GetPaletteEntries(indexMap[id-pMenu->m_idStart], 1, &pe) == 0)
			return ::GetSysColor(COLOR_WINDOWTEXT);
		else
			return RGB(pe.peRed,pe.peGreen,pe.peBlue);
	}
}

void CColorMenu::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
	ASSERT(lpDIS->CtlType == ODT_MENU);
	UINT id = (UINT)(WORD)lpDIS->itemID;
	ASSERT(id >= m_idStart);
	ASSERT(id <= m_idEnd);
	CDC dc;
	dc.Attach(lpDIS->hDC);

	CRect rc(lpDIS->rcItem);
	ASSERT(rc.Width() < 500);

	if (lpDIS->itemState & ODS_FOCUS)
		dc.DrawFocusRect(&rc);

	COLORREF cr = (lpDIS->itemState & ODS_SELECTED) ? 
		::GetSysColor(COLOR_HIGHLIGHT) :
		dc.GetBkColor();

	CBrush brushFill(cr);
	cr = dc.GetTextColor();

	if (lpDIS->itemState & ODS_SELECTED)
		dc.SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));

	int nBkMode = dc.SetBkMode(TRANSPARENT);
	dc.FillRect(&rc, &brushFill);

	rc.left += 30;
	CString strColor;
	strColor.LoadString((UINT) lpDIS->itemData);
	dc.TextOut(rc.left,rc.top,strColor,strColor.GetLength());
	rc.left -= 25;
	rc.top += 2;
	rc.bottom -= 2;
	rc.right = rc.left + 20;
	CBrush brush(GetColor(this, id));
	CBrush* pOldBrush = dc.SelectObject(&brush);
	dc.Rectangle(rc);
	if (lpDIS->itemID == m_idCurent)
	{
		CBrush brushFrame(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		dc.FrameRect(&rc, &brushFrame);
	}

	dc.SelectObject(pOldBrush);
	dc.SetTextColor(cr);
	dc.SetBkMode(nBkMode);
	
	dc.Detach();
}

void CColorMenu::MeasureItem(LPMEASUREITEMSTRUCT lpMIS)
{
	ASSERT(lpMIS->CtlType == ODT_MENU);
	UINT id = (UINT)(WORD)lpMIS->itemID;
	ASSERT(id >= m_idStart);
	ASSERT(id <= m_idEnd);
	CDisplayIC dc;
	CString strColor;
	strColor.LoadString(lpMIS->itemData);
	CSize sizeText = dc.GetTextExtent(strColor,strColor.GetLength());
	ASSERT(sizeText.cx < 500);
	lpMIS->itemWidth = sizeText.cx + 20;
	lpMIS->itemHeight = sizeText.cy;
}
