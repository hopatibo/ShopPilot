#ifndef AFX_LIZENZDLG_H__AA43D741_6101_11D2_AF41_442B08C10000__INCLUDED_
#define AFX_LIZENZDLG_H__AA43D741_6101_11D2_AF41_442B08C10000__INCLUDED_

// LizenzDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CLizenzDlg 

class CLizenzDlg : public CDialog
{
// Konstruktion
public:
	CLizenzDlg(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CLizenzDlg)
	enum { IDD = IDD_LIZENZ };
	CString	m_lizenzschluessel;
	CString	m_domain;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CLizenzDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CLizenzDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_LIZENZDLG_H__AA43D741_6101_11D2_AF41_442B08C10000__INCLUDED_
