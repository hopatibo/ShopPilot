#if !defined(AFX_KUNDENSHEET_H__797AC624_EA9C_11D3_8D42_004854639876__INCLUDED_)
#define AFX_KUNDENSHEET_H__797AC624_EA9C_11D3_8D42_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// KundenSheet.h : Header-Datei
//
#include "PropertySheetExt.h"
#include "KundenPage1.h"
#include "KundenPage2.h"
#include "KundenPage3.h"

/////////////////////////////////////////////////////////////////////////////
// CKundenSheet
class CUserData;
class CIstoolDoc;
class CKundenSheet : public CPropertySheetExt
{
	DECLARE_DYNAMIC(CKundenSheet)

// Konstruktion
public:
	CKundenSheet(CUserData *user,CIstoolDoc *d, CWnd* pWndParent = NULL);

	CUserData *user;
	CIstoolDoc *m_pdoc;

	CKundenPage1 m_Page1;
	CKundenPage2 m_Page2;
	CKundenPage3 m_Page3;
	CKundenPage4 m_Page4;

// Attribute
public:
	void SetTitle(CString tit);
	BOOL saveData();
	void setData(BOOL update = FALSE);

	/*void SetAllModified(BOOL bModified = true);*/
	BOOL IsModified();

	void SaveSheet();

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CKundenSheet)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
public:
	void SetUser(CUserData* pUser);
	virtual ~CKundenSheet();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CKundenSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_KUNDENSHEET_H__797AC624_EA9C_11D3_8D42_004854639876__INCLUDED_
