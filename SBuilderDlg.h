#if !defined(AFX_SBuildERDLG_H__95EF19C9_6768_4310_B2E8_0FAEBEDC434A__INCLUDED_)
#define AFX_SBuildERDLG_H__95EF19C9_6768_4310_B2E8_0FAEBEDC434A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SBuilderDlg.h : Header-Datei
//

class CIstoolDoc;

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CSBuilderDlg 

class CSBuilderDlg : public CDialog
{
// Konstruktion
public:
	CSBuilderDlg(CIstoolDoc *mydoc, CWnd* pParent = NULL);   // Standardkonstruktor

	BOOL SetupStatDir();
	BOOL CheckVerzeichnis(); 
	int DoCmd();
	void StartSB();

	// Dialogfelddaten
	//{{AFX_DATA(CSBuilderDlg)
	enum { IDD = IDD_SBULDER };
	BOOL	m_autosbuild;
	CString	m_verzeichnis;
	long	m_seiten_nr;
	BOOL	m_linkliste;
	CString	m_index_folder;
	BOOL	m_autoindex2;
	//}}AFX_DATA

	CShop *shop;

	CIstoolDoc *pdoc;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CSBuilderDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

 	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CSBuilderDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnAutoindex2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_SBuildERDLG_H__95EF19C9_6768_4310_B2E8_0FAEBEDC434A__INCLUDED_
