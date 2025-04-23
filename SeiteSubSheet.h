#if !defined(AFX_SEITESUBSHEET_H__89EB2FEC_EE8E_4E9C_94F4_58757AE80AD0__INCLUDED_)
#define AFX_SEITESUBSHEET_H__89EB2FEC_EE8E_4E9C_94F4_58757AE80AD0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SeiteSubSheet.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// CSeiteFormularSheet
#include "PageDlgSub.h"
#include "PageBDDDlgSub.h"
#include "resize.h"

class CPageDlgSub;
class CPageBDDDlg;
class CIstoolDoc;

class CSeiteSubSheet : public CResizePropertySheet
{
	DECLARE_DYNAMIC(CSeiteSubSheet)

// Konstruktion
public:
	CSeiteSubSheet(CPage* p, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attribute 
public:
	CPageDlgSub* m_page1;
	CPageBDDDlgSub* m_page2;
	CString m_VorlagenVerz;
	CIstoolDoc *m_pdoc;

	void SetSheet(int i);
// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSeiteFormularSheet)
	public:
	virtual int DoModal();
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~CSeiteSubSheet();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CSeiteFormularSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL DestroyWindow();
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_SEITEFORMULARSHEET_H__89EB2FEC_EE8E_4E9C_94F4_58757AE80AD0__INCLUDED_
