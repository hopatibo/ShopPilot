// OptionSheet.h : Header-Datei
//
// Diese Klasse definiert ein benutzerdefiniertes modales Eigenschaftsblatt 
// COptionSheet.
 
#ifndef __OptionSHEET_H__
#define __OptionSHEET_H__

#include "OptionPage1.h"

class CIstoolDoc;

/////////////////////////////////////////////////////////////////////////////
// COptionSheet

class COptionSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(COptionSheet)

// Konstruktion
public:
	COptionSheet(CIstoolDoc *d, CWnd* pWndParent = NULL);

// Attribute
public:
	COptionPage1 m_Page1;
	COptionPage2 m_Page2;
	COptionPage3 m_Page3;
	COptionPage4 m_Page4;
	COptionPage5 m_Page5;
	CString m_VorlagenVerz;
	CIstoolDoc *m_pdoc;

// Operationen
public:

// Überschreibungen
	// Vom Klassen-Assistenten generierte Überschreibungen virtueller Funktionen
	//{{AFX_VIRTUAL(COptionSheet)
	public:
	virtual int DoModal();
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

// Implementierung
public:
	virtual ~COptionSheet();

// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(COptionSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein oder entfernt sie.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

#endif	// __OptionSHEET_H__
