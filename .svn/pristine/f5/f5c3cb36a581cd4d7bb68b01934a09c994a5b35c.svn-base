//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=

#include "stdafx.h"
#include "tagmenu.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif
#include "../resource.h"

CTagMenu::CTagMenu(CString tags[], UINT tagCount)
{
	VERIFY(CreatePopupMenu());
	ASSERT(GetMenuItemCount()==0);

	for (UINT i=0; i < tagCount; ++i)
	{
		VERIFY(AppendMenu(MF_ENABLED, IDM_TAGMENU_BASE+i, tags[i]));
	}

}


CTagMenu::~CTagMenu()
{
}

