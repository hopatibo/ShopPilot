//=--------------------------------------------------------------------------=
//  (C) Copyright 1997-1998 Microsoft Corporation. All Rights Reserved.
//=--------------------------------------------------------------------------=
// Options for the application.

#ifndef _CRTOPTIONS_H_
#define _CRTOPTIONS_H_

class COptFilterPage;
class COptGlyphPage;
class COptMiscPage;
class COptUIActivationPage;

class CCEditOptions
{
friend COptFilterPage;
friend COptGlyphPage;
friend COptMiscPage;
friend COptUIActivationPage;

public:

	CCEditOptions();
	~CCEditOptions();

	DWORD	GetFilterFlags();

	BOOL	GetShowAllTags()			{return m_fShowAllTags;}

	BOOL	GetShowBorders()			{return m_fShowBorders;}
	BOOL	GetOverwriteMode()			{return m_fOverwriteMode;}

	BOOL	GetActivateDTCs()			{return m_fActivateDTCs;}
	BOOL	GetActivateAXCtls()			{return m_fActivateAXCtls;}
	BOOL	GetActivateJavaApplets()	{return m_fActivateJavaApplets;}

private:

	BOOL	m_filterDTCs;
	BOOL	m_filterASP;
	BOOL	m_filterRetainFormatting;

	BOOL	m_fShowAllTags;

	BOOL	m_fShowBorders;
	BOOL	m_fOverwriteMode;

	BOOL	m_fActivateDTCs;
	BOOL	m_fActivateAXCtls;
	BOOL	m_fActivateJavaApplets;
};


#endif