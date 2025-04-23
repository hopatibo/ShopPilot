#ifndef AFX_EDITLIST_H__3FEF38E1_A0B6_11D2_BE5F_F946BB8E0A59__INCLUDED_
#define AFX_EDITLIST_H__3FEF38E1_A0B6_11D2_BE5F_F946BB8E0A59__INCLUDED_

// EditList.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CEditList 
class CIstoolDoc;

class CEditList : public CDialog
{
// Konstruktion
public:
	CEditList(CIstoolDoc *doc, CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CEditList)
	enum { IDD = IDD_EDITLIST };
	CComboBox	m_listcombo;
	CString	m_listenwerte;
	//}}AFX_DATA

	CIstoolDoc *mydoc;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CEditList)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CEditList)
	afx_msg void OnListDelete();
	afx_msg void OnEditchangeListcombo();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnBeenden();
	afx_msg void OnSelendokListcombo();
	afx_msg void OnKillfocusListcombo();
	afx_msg void OnSelchangeListcombo();
	afx_msg void OnKillfocusListenwerte();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_EDITLIST_H__3FEF38E1_A0B6_11D2_BE5F_F946BB8E0A59__INCLUDED_
