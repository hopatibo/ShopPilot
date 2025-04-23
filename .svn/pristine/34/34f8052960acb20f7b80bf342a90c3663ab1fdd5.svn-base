#if !defined(AFX_HAENDLEREIGENPg1_H__11540B34_1424_11D4_8D61_004854639876__INCLUDED_)
#define AFX_HAENDLEREIGENPg1_H__11540B34_1424_11D4_8D61_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HaendlerEigenPg1.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// PropertyPage CHaendlerEigenPg1 

class CHaendlerData;
class CHaendlerErw;
#include "PropertyPageExt.h"
#include "resource.h"
class CHaendlerProp;
//void AFXAPI DDX_EMAIL_ORDER(CDataExchange* pDX, int nIDC, CString &str);

class CHaendlerEigenPg1 : public CPropertyPageExt
{
// Konstruktion
public:
	BOOL CheckValues();
	CHaendlerEigenPg1();
	CHaendlerProp *m_pSheet;
	virtual void ResizeCtrls(int width,int height);
	void EnableDialog(BOOL show);

// Dialogfelddaten
	//{{AFX_DATA(CHaendlerEigenPg1)
	enum { IDD = IDD_HAENDLER_EIGEN1 };
	CComboBox	m_subcat;
	CString	m_email_order;
	CString	m_email_reply;
	CString	m_vorlage_haendler;
	CString	m_vorlage_kunde;
	CString	m_zusatz;
	CString	m_name;
	CString	m_logo;
	CString	m_url;
	UINT	m_ident;
	CString	m_msubj;
	CString	m_csubj;
	//}}AFX_DATA

	CString m_VorlagenVerz;
	CArray <int,int> m_subcatids;
	void Updatelistbox();

	CString	m_vorlage2_haendler;
	CString	m_email2_order;
	CString	m_email_formular;


	// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CHaendlerEigenPg1)
	public:
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CHaendlerEigenPg1)
	afx_msg void OnEditvorlage1();
	afx_msg void OnVorlAusw1();
	afx_msg void OnEditvorlage2();
	afx_msg void OnVorlAusw2();
	afx_msg void OnEditvorlage3();
	afx_msg void OnVorlAusw3();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnErweitert();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnCbnSelchangeSubcat();
	virtual BOOL OnSetActive();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_HAENDLEREIGENPg1_H__11540B34_1424_11D4_8D61_004854639876__INCLUDED_
