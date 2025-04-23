#ifndef TAGMENU_H_
#define TAGMENU_H_
//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=

/////////////////////////////////////////////////////////////////////////////
// CTagMenu window

class CTagMenu : public CMenu
{
// Construction
public:
	CTagMenu(CString tags[], UINT tagCount);
	~CTagMenu();

// Attributes
public:
	static COLORREF GetTag(UINT id);

// Operations
public:

// Implementation
public:

private:
};

/////////////////////////////////////////////////////////////////////////////
#endif