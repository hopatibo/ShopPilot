#if !defined(AFX_SEITEFORMULARPG1_H__370A7D7A_1372_4A57_908E_74C8C79E321E__INCLUDED_)
#define AFX_SEITEFORMULARPG1_H__370A7D7A_1372_4A57_908E_74C8C79E321E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "resource.h"
#include "afxwin.h"
//




typedef struct _actiontype_s {
		int nr;
		CString text;
		CString shortxt;
	} actiontype_s;

#define MAX_ACTIONTYPES 5
#define AT_NONE_OR_STDORDER 0
#define AT_SILENTORDER 1
#define AT_MESSAGE 2
#define AT_MODIFY_CUSTOMER 3
#define AT_CREATE_CUSTOMER 4
/*
für SOAC
  AT_OFFER => 100,
  AT_CANCELLED => 200
*/

static actiontype_s actiontypes[MAX_ACTIONTYPES] = {
	{AT_NONE_OR_STDORDER    ,"Keine Aktion", "Auftrag "	},
	{AT_SILENTORDER         ,"Bestellung", "Autoauftrag"},
	{AT_MESSAGE				,"Nachricht"," Nachricht"},
	{AT_MODIFY_CUSTOMER		,"Kundendaten Änderung","Kundendaten"},
	{AT_CREATE_CUSTOMER		,"Neuer Kunde","NeuerKunde"}
}; 


/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSeiteFormularPg1 

class CSeiteFormularPg1 : public CPropertyPage
{
	DECLARE_DYNCREATE(CSeiteFormularPg1)

// Konstruktion
public:
	CSeiteFormularPg1();
	~CSeiteFormularPg1();
	CString m_VorlagenVerz;
	CPage* page;
	BOOL m_new_form;
	int	m_min_page_nr;
	int m_max_page_nr;

// Dialogfelddaten
	//{{AFX_DATA(CSeiteFormularPg1)
	enum { IDD = IDD_SEITE_FORMULAR_PG1 };
	int 	m_iidnr;
	CString	m_name;
	CString	m_template;
	CString	m_udc;
	CString m_description;
	//}}AFX_DATA

	CString m_old_idnr;
	CString m_idnr;

// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSeiteFormularPg1)
	public:
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSeiteFormularPg1)
	afx_msg void OnEdit1();
	afx_msg void OnVorlAusw1();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeUDC();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnSetActive();
	afx_msg void OnEnChangeIdnr();
};


/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSeiteFormularPg2 

class CSeiteFormularPg2 : public CPropertyPage
{
	DECLARE_DYNCREATE(CSeiteFormularPg2)

// Konstruktion
public:
	CSeiteFormularPg2(int CaptionID=0);
	~CSeiteFormularPg2();
	CString m_VorlagenVerz;

// Dialogfelddaten
	//{{AFX_DATA(CSeiteFormularPg2)
	enum { IDD = IDD_SEITE_FORMULAR_PG2 };
	CString m_mailhaendler;
	CString m_mailkunde;
	CComboBox m_nextpage;
	CString m_betreff;
	//}}AFX_DATA

	CString m_nextid;

// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSeiteFormularPg2)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSeiteFormularPg2)
	afx_msg void OnEdit1();
	afx_msg void OnVorlAusw1();
	afx_msg void OnEdit2();
	afx_msg void OnVorlAusw2();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CString m_actiontempl;
	CComboBox m_actiontype_ctrl;
	int m_actiontype_nr;
	afx_msg void OnCbnSelchangeActiontype();
	afx_msg void OnBnClickedEdit5();
	afx_msg void OnBnClickedVorlAusw3();
	virtual BOOL OnSetActive();
};


/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSeiteFormularPg3 

class CSeiteFormularPg3 : public CPropertyPage
{
	DECLARE_DYNCREATE(CSeiteFormularPg3)

// Konstruktion
public:
	CSeiteFormularPg3(int CaptionID=0);
	~CSeiteFormularPg3();
	CString m_VorlagenVerz;

// Dialogfelddaten
	//{{AFX_DATA(CSeiteFormularPg3)
	enum { IDD = IDD_SEITE_FORMULAR_PG3 };
	CString m_mailhaendler;
	CString m_mailkunde;
	CComboBox m_nextpage;
	CString m_betreff;
	//}}AFX_DATA

	CString m_nextid;

// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSeiteFormularPg3)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSeiteFormularPg3)
	afx_msg void OnEdit1();
	afx_msg void OnVorlAusw1();
	afx_msg void OnEdit2();
	afx_msg void OnVorlAusw2();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CString m_actiontempl;
	CComboBox m_actiontype_ctrl;
	int m_actiontype_nr;
	afx_msg void OnCbnSelchangeActiontype();
	afx_msg void OnBnClickedEdit5();
	afx_msg void OnBnClickedVorlAusw3();
	virtual BOOL OnSetActive();
};


#endif // AFX_SEITEFORMULARPG1_H__370A7D7A_1372_4A57_908E_74C8C79E321E__INCLUDED_
