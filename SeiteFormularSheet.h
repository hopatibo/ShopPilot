#if !defined(AFX_SEITEFORMULARSHEET_H__89EB2FEC_EE8E_4E9C_94F4_58757AE80AD0__INCLUDED_)
#define AFX_SEITEFORMULARSHEET_H__89EB2FEC_EE8E_4E9C_94F4_58757AE80AD0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SeiteFormularSheet.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// CSeiteFormularSheet
#include "SeiteFormularPg1.h"
#include "SeiteFormularCaptcha.h"
class CPage;
class CFormObj;
class CIstoolDoc;

class CSeiteFormularSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CSeiteFormularSheet)

// Konstruktion
public:
	CSeiteFormularSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CSeiteFormularSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attribute 
public:
	CSeiteFormularPg1* m_fpage1;
	CSeiteFormularPg2* m_fpage2;
	CSeiteFormularPg3* m_fpage3;
	CSeiteFormularCaptcha* m_fpageCaptcha;
	CString m_VorlagenVerz;
	CIstoolDoc *m_pdoc;

	BOOL m_new_form;

	CPage *form_page;
	CFormObj *positive_form; // Formularverarbeitung ok
	CFormObj *negative_form; // Fehler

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
	virtual ~CSeiteFormularSheet();

	// Generierte Nachrichtenzuordnungsfunktionen
protected:
	//{{AFX_MSG(CSeiteFormularSheet)
		// HINWEIS - Der Klassen-Assistent fügt hier Member-Funktionen ein und entfernt diese.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_SEITEFORMULARSHEET_H__89EB2FEC_EE8E_4E9C_94F4_58757AE80AD0__INCLUDED_
