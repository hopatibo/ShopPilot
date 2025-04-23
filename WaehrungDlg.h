#ifndef AFX_WAEHRUNGDLG_H__A4989CC3_9989_11D2_BE5F_9D3AA2952451__INCLUDED_
#define AFX_WAEHRUNGDLG_H__A4989CC3_9989_11D2_BE5F_9D3AA2952451__INCLUDED_
#include "afxcmn.h"
#include "afxwin.h"

// WaehrungDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CWaehrungDlg 
class CShop;
class CWaehrung;
class CWaehrungXMLFactors;
//class CHTMLView;
#include <afxhtml.h>

class CWaehrungDlg : public CDialog
{
// Konstruktion
public:
	CWaehrungDlg(CString strHaupt, CWaehrung *p_w, CWaehrungXMLFactors* pEZBfactors = NULL, CWnd* pParent = NULL);   // Standardkonstruktor

	//CShop  *p_shop; 
	CWaehrung *m_pWaehrung;
	CHtmlEditCtrl * m_pBrowser;
	CString m_formatDescriptions[24];
	CString m_formatStrings[24];
	CWaehrungXMLFactors* m_pEZBfactors;
// Dialogfelddaten
	//{{AFX_DATA(CWaehrungDlg)
	enum { IDD = IDD_WAEHRUNG };
	CComboBox	m_wformat;
	double	m_wufaktor;
	CString	m_wfreiformat;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CWaehrungDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CWaehrungDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnSelchangeWaehrungsformate();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_comboAlt;
	CString m_strHaupt;
	void PrintSample(void);
	void InitFormatstrings(void);
	afx_msg void OnCbnSelchangeAlt();
	afx_msg void OnBnClickedBtnLoadfactor();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_WAEHRUNGDLG_H__A4989CC3_9989_11D2_BE5F_9D3AA2952451__INCLUDED_
