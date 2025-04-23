#if !defined(AFX_KipPAGE1_H__69C491C0_EAB1_11D3_8D42_004854639876__INCLUDED_)
#define AFX_KipPAGE1_H__69C491C0_EAB1_11D3_8D42_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// KipPage1.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CKipPage1 
#include "PropertyPageExt.h"

class CKipSheet;

class CKipPage1 : public CPropertyPageExt
{
	DECLARE_DYNCREATE(CKipPage1)

// Konstruktion
public:
	CKipPage1();
	~CKipPage1();
	void ResizeCtrls(int width,int height);
	void EnableDialog(BOOL show);
// Dialogfelddaten
	//{{AFX_DATA(CKipPage1)
	enum { IDD = IDD_KIP_PAGE1 };
	CString	m_itemid;
	CString	m_userid;
	int		m_useritem_int;
	CString	m_preis;
	CString	m_stafp1;
	CString	m_stafp2;
	CString	m_stafp3;
	CString	m_stafp4;
	CString	m_stafm1;
	CString	m_stafm2;
	CString	m_stafm3;
	CString	m_stafm4;
	//}}AFX_DATA

	CKipSheet* m_ps;
// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CKipPage1)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CKipPage1)
		afx_msg void OnChange();
		afx_msg void OnSetfocusKundenNr();
	    afx_msg void OnSetfocusItemid();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_KipPAGE1_H__69C491C0_EAB1_11D3_8D42_004854639876__INCLUDED_
