#if !defined(AFX_USERSHEET_H__B1EDD3E7_B4B9_42D7_AB0A_F246990C5D5A__INCLUDED_)
#define AFX_USERSHEET_H__B1EDD3E7_B4B9_42D7_AB0A_F246990C5D5A__INCLUDED_

#include "UserPageMain.h"	// Hinzugefügt von der Klassenansicht
#include "UserPageExt.h"	// Hinzugefügt von der Klassenansicht
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UserSheet.h : Header-Datei
//
#define PS_MODE_EDIT		0
#define PS_MODE_NEW			1
#define PS_MODE_DUPLICATE	2
/////////////////////////////////////////////////////////////////////////////
// CUserSheet

class CSPAdminView;
class CAdmUser;

class CUserSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CUserSheet)

// Konstruktion
public:
	CUserSheet(LPCTSTR pszCaption, int mode, CAdmUser* pUser, CWnd* pParentWnd, UINT iSelectPage = 0);

// Attribute
public:

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CUserSheet)
	public:
	virtual int DoModal();
	//}}AFX_VIRTUAL

// Implementierung
public:
	bool IsModified();
	void SetModified(bool bModified = true);
	bool m_bModified;
	CAdmUser*		m_pUser;
	CAdmUser*		GetUser();
	int				m_iMode;
	CSPAdminView*	m_pView;
	CUserPageExt	m_PageExt;
	CUserPageMain	m_PageMain;
	virtual			~CUserSheet();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CUserSheet)
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_USERSHEET_H__B1EDD3E7_B4B9_42D7_AB0A_F246990C5D5A__INCLUDED_
