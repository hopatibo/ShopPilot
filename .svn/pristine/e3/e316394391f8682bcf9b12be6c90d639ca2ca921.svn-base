#if !defined(AFX_KUNDENPAGE2_H__797AC626_EA9C_11D3_8D42_004854639876__INCLUDED_)
#define AFX_KUNDENPAGE2_H__797AC626_EA9C_11D3_8D42_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// KundenPage2.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CKundenPage2 
#include "PropertyPageExt.h"

class CKundenSheet;

class CKundenPage2 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CKundenPage2)

// Konstruktion
public:
	CKundenPage2();
	~CKundenPage2();
	void EnableDialog(BOOL show);
	void ResizeCtrls(int width,int height);
	
// Dialogfelddaten
	//{{AFX_DATA(CKundenPage2)
	enum { IDD = IDD_KUNDENRABATT };
	float	m_preisfaktor;
	float	m_generalrabatt;
	//}}AFX_DATA

	CKundenSheet *m_ps;


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CKundenPage2)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CKundenPage2)
	afx_msg void OnChange();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_KUNDENPAGE2_H__797AC626_EA9C_11D3_8D42_004854639876__INCLUDED_
