#if !defined(AFX_KUNDENFILTERDLG_H__B875182E_D1E5_4B30_94C7_B26F14EAFD32__INCLUDED_)
#define AFX_KUNDENFILTERDLG_H__B875182E_D1E5_4B30_94C7_B26F14EAFD32__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// KundenFilterDlg.h : Header-Datei
//
class CKundenFilter;

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CKundenFilterDlg 

class CKundenFilterDlg : public CDialog
{
// Konstruktion
public:
	CKundenFilterDlg(CKundenFilter* f, CWnd* pParent = NULL);   // Standardkonstruktor
	void SetBox(CComboBox* c, CString list);
	void Select(CComboBox* c, int i);
	
	// Dialogfelddaten
	//{{AFX_DATA(CKundenFilterDlg)
	enum { IDD = IDD_KUNDENFILTER };
	CComboBox	m_verknuepf;
	CComboBox	m_op3;
	CComboBox	m_op2;
	CComboBox	m_op1;
	CComboBox	m_feld3;
	CComboBox	m_feld2;
	CComboBox	m_feld1;
	CString	m_filtername;
	CString	m_val1;
	CString	m_val2;
	CString	m_val3;
	//}}AFX_DATA

	CKundenFilter *pf;
// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CKundenFilterDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CKundenFilterDlg)
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_KUNDENFILTERDLG_H__B875182E_D1E5_4B30_94C7_B26F14EAFD32__INCLUDED_
