//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=

/////////////////////////////////////////////////////////////////////////////
// Menu for setting colors

#ifndef	_COLORMENU
#define _COLORMENU
class CColorMenu : public CMenu
{
// Construction
public:
	CColorMenu(UINT idStart);

// Attributes
public:
	static int BASED_CODE indexMap[17];
	static COLORREF GetColor(CColorMenu* pMenu, UINT id);
	UINT m_idCurent;

// Operations
public:

// Implementation
public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMIS);

private:

	const UINT m_idStart;
	const UINT m_idEnd;

};
#endif //_COLORMENU

/////////////////////////////////////////////////////////////////////////////
