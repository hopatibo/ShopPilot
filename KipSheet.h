#if !defined(AFX_KipSHEET_H__797AC624_EA9C_11D3_8D42_004854639876__INCLUDED_)
#define AFX_KipSHEET_H__797AC624_EA9C_11D3_8D42_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// KipSheet.h : Header-Datei
//
#include "PropertySheetExt.h"
#include "KipPage1.h"

/////////////////////////////////////////////////////////////////////////////
// CKipSheet
class CKip;
class CIstoolDoc;
class CKipSheet : public CPropertySheetExt
{
	DECLARE_DYNAMIC(CKipSheet)

// Konstruktion
public:
	CKipSheet(CKip *ko,CIstoolDoc *d, CWnd* pWndParent = NULL);

	CKip		*kip;
	CIstoolDoc	*m_pdoc;

	CKipPage1 m_Page1;

// Attribute
public:
	void SetTitle(CString tit);
	BOOL saveData();
	void setData(BOOL update = FALSE);
	CKip* getItem();
	/*void SetAllModified(BOOL bModified = true);*/
	BOOL IsModified();

	void SaveSheet();

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CKipSheet)
	public:
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
public:
	void SetKip(CKip* pKip);
	virtual ~CKipSheet();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CKipSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_KipSHEET_H__797AC624_EA9C_11D3_8D42_004854639876__INCLUDED_
