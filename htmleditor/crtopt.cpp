//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=

//Sets initial values for options and retlurns flags based on them

#include "stdafx.h"
#include "crtopt.h"
#include <triedit.h>


CCEditOptions::CCEditOptions()
{
	m_filterDTCs = TRUE;
	m_filterASP = TRUE;
	m_filterRetainFormatting = TRUE;

	m_fShowAllTags = FALSE;

	m_fShowBorders = TRUE;
	m_fOverwriteMode = FALSE;

	m_fActivateDTCs = FALSE;
	m_fActivateAXCtls = FALSE;
	m_fActivateJavaApplets = FALSE;
}


CCEditOptions::~CCEditOptions()
{

}


DWORD
CCEditOptions::GetFilterFlags()
{
	DWORD flags = 0;

	if (m_filterDTCs == FALSE &&
		m_filterASP == FALSE &&
		m_filterRetainFormatting == FALSE)
	{
		return dwFilterNone;
	}

	if (m_filterDTCs == TRUE)
		flags |= dwFilterDTCs;

	if (m_filterASP == TRUE)
		flags |= dwFilterServerSideScripts;

	if (m_filterRetainFormatting == TRUE)
		flags |= dwPreserveSourceCode;

	return flags;
}
