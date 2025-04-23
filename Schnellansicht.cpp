// Schnellansicht.cpp: Implementierung der Klasse CSchnellansicht.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"

#include <process.h>
#include <io.h>
#include <direct.h>

#include "istool.h"
#include "IstoolDoc.h"
#include "HTMLView.h"
#include "Schnellansicht.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CSchnellansicht::CSchnellansicht(CIstoolDoc *dp)
{
	m_pdoc = dp; 
}

CSchnellansicht::~CSchnellansicht()
{}

void CSchnellansicht::Seite(CString id)
{
	CString url = m_pdoc->m_shop.GetStartupString(FALSE,m_pdoc->m_shop.lv_logoff,atoi(m_pdoc->m_shop.lv_haendler),id,"");
	m_pdoc->m_pHTMLView->bFullRefresh = TRUE;
	CTime t = CTime::GetCurrentTime(); // Aktuelle Zeit anhängen damit Seite immer neu geladen wird
	url += ",,,," + t.Format("%H%M%S"); // mindestens 4 Kommas
	m_pdoc->m_pHTMLView->navigate(url);
	m_pdoc->m_pHTMLView->bFullRefresh = FALSE;
}

void CSchnellansicht::Produkt(CString id)
{
	CString url = m_pdoc->m_shop.GetStartupString(FALSE,m_pdoc->m_shop.lv_logoff,atoi(m_pdoc->m_shop.lv_haendler),"",id);
	m_pdoc->m_pHTMLView->bFullRefresh = TRUE;
	m_pdoc->m_pHTMLView->navigate(url);
	m_pdoc->m_pHTMLView->bFullRefresh = FALSE;
}

