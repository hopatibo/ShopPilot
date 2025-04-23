#if !defined(AFX_USERPAGEMAIN_H__89D823B4_C345_4CC0_8A28_0F3E82488269__INCLUDED_)
#define AFX_USERPAGEMAIN_H__89D823B4_C345_4CC0_8A28_0F3E82488269__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UserPageMain.h : Header-Datei
//
class CUserSheet;
/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CUserPageMain 

class CUserPageMain : public CPropertyPage
{
	DECLARE_DYNCREATE(CUserPageMain)

// Konstruktion
public:
	void SaveData();
	CString m_Gruppe;
	CUserSheet* m_pSheet;
	bool CheckInput();
	CUserPageMain();
	~CUserPageMain();

// Dialogfelddaten
	//{{AFX_DATA(CUserPageMain)
	enum { IDD = IDD_PAGEMAIN };
	CComboBox	m_GroupCtrl;
	CString	m_Email;
	CString	m_Name;
	CString	m_Pass;
	CString	m_PassValidate;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CUserPageMain)
	public:
	virtual BOOL OnApply();
	virtual BOOL OnKillActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CUserPageMain)
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditemail();
	afx_msg void OnChangeEditname();
	afx_msg void OnChangeEditpass();
	afx_msg void OnChangeEditpass2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_USERPAGEMAIN_H__89D823B4_C345_4CC0_8A28_0F3E82488269__INCLUDED_
