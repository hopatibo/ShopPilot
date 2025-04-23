#if !defined(AFX_ORDERLZDLG_H__BEA2AD84_7DFC_4B36_8949_D7A3B10A7279__INCLUDED_)
#define AFX_ORDERLZDLG_H__BEA2AD84_7DFC_4B36_8949_D7A3B10A7279__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OrderLZDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COrderLZDlg 

class COrderLZDlg : public CDialog
{
// Konstruktion
public:
	COrderLZDlg(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(COrderLZDlg)
	enum { IDD = IDD_ORDER_LZ_DLG };
	CString	m_anzeige;
	CString	m_bezeichnung;
	COleCurrency	m_kabsolut;
	COleCurrency	m_zkabsolut;
	BOOL m_freeshipping;
	BOOL m_disable_freeshipping;
	//}}AFX_DATA
	CComboBox m_steuereigenschaft;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COrderLZDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnInitDialog();
	//}}AFX_VIRTUAL

	afx_msg void onCbnSelchangeSteuer();

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COrderLZDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ORDERLZDLG_H__BEA2AD84_7DFC_4B36_8949_D7A3B10A7279__INCLUDED_
