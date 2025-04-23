// PageSheet.h : Header-Datei
//
// Diese Klasse definiert ein benutzerdefiniertes modales Eigenschaftsblatt 
// CPageSheet.
// CPageSheet wurde angepasst, um ein 
// Vorschau-Fenster hinzuzufügen.
 
#ifndef __PAGESHEET_H__
#define __PAGESHEET_H__

#include "PageSPage1.h"
#include "PagePreviewWnd.h"
#include "Shop.h"

/////////////////////////////////////////////////////////////////////////////
// CPageSheet




class CPageSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CPageSheet)

// Konstruktion
public:
	CPageSheet(CShop *s, CWnd* pWndParent = NULL);

// Attribute
public:
	CPageP *PageP[CShop::M_LAST];
	CPagePreviewWnd m_wndPreview;
	CShop *shop;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte Überschreibungen virtueller Funktionen
	//{{AFX_VIRTUAL(CPageSheet)
	public:
	virtual int DoModal();
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
	//}}AFX_VIRTUAL

// Implementierung
public:
	void UpdatePreview();
	virtual ~CPageSheet();
	virtual BOOL OnInitDialog();

// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CPageSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein oder entfernt sie.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __PAGESHEET_H__
