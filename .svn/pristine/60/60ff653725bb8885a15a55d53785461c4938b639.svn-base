#pragma once
#include "afxwin.h"

class CAListEditSheet;
// CAListEditPage_adv-Dialogfeld

class CAListEditPage_adv : public CPropertyPage
{
	DECLARE_DYNAMIC(CAListEditPage_adv)
// Konstruktion
public:
	CAListEditPage_adv(CAListEditSheet *pSheet);   // Standardkonstruktor
	virtual ~CAListEditPage_adv();

// Dialogfelddaten
	//{{AFX_DATA(CAListEditPage_adv)
	enum { IDD = IDD_EDITLIST };
	CComboBox	m_listcombo;
	CString	m_listenwerte;
	//}}AFX_DATA

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CAListEditPage_adv)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	CAListEditSheet	*m_pSheet;
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CAListEditPage_adv)
	afx_msg void OnListDelete();
	afx_msg void OnEditchangeListcombo();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelendokListcombo();
	afx_msg void OnKillfocusListcombo();
	afx_msg void OnSelchangeListcombo();
	afx_msg void OnKillfocusListenwerte();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnSetActive();
	BOOL RebuildCombobox(void);
};
