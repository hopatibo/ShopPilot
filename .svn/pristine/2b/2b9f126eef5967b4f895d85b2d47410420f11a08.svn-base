#if !defined(AFX_USERPAGEEXT_H__8EA8025A_DC12_4B38_B174_C3130349ACDC__INCLUDED_)
#define AFX_USERPAGEEXT_H__8EA8025A_DC12_4B38_B174_C3130349ACDC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UserPageExt.h : Header-Datei
//
class CUserSheet;
/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CUserPageExt 

class CUserPageExt : public CPropertyPage
{
	DECLARE_DYNCREATE(CUserPageExt)

// Konstruktion
public:
	CToolTipCtrl m_tooltips;
	void SetGroups();
	void GetGroups();
	CUserSheet* m_pSheet;
	CUserPageExt();
	~CUserPageExt();
	int groups;
// Dialogfelddaten
	//{{AFX_DATA(CUserPageExt)
	enum { IDD = IDD_PAGEEXT };
	BOOL m_b_ad;
	BOOL m_b_cm;
	BOOL m_b_om;
	BOOL m_b_gm; 
	BOOL m_b_op;
	//}}AFX_DATA


// Überschreibungen
	// Der Klassen-Assistent generiert virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CUserPageExt)
	public:
	virtual BOOL OnSetActive();
	virtual BOOL OnKillActive();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:
	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CUserPageExt)
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnClickSomething();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnstd();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_USERPAGEEXT_H__8EA8025A_DC12_4B38_B174_C3130349ACDC__INCLUDED_
