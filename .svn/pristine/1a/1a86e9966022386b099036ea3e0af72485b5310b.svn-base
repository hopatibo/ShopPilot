#ifndef AFX_PROJEKTEIGENSCHAFTEN_H__66DF13C2_DEDD_11D2_BE5F_AEF4D509C741__INCLUDED_
#define AFX_PROJEKTEIGENSCHAFTEN_H__66DF13C2_DEDD_11D2_BE5F_AEF4D509C741__INCLUDED_

// Projekteigenschaften.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CProjekteigenschaften 

class CIstoolDoc;

class CProjekteigenschaften : public CDialog
{
// Konstruktion
public:
	CProjekteigenschaften(CIstoolDoc *doc, CWnd* pParent = NULL);   // Standardkonstruktor
	CIstoolDoc *mydoc;
// Dialogfelddaten
	//{{AFX_DATA(CProjekteigenschaften)
	enum { IDD = IDD_PROJEIGENSCHAFT };
	int		m_artikel;
	int		m_dateien;
	int		m_listen;
	int		m_adressen;
	int		m_subcat_items;
	int		m_haendler;
	CString	m_pdatei;
	int		m_seiten;
	int		m_dateienext;
	int		m_schema;
	CString	m_lizenztyp;
	int		m_varianten;
	CString	m_datenbank;
	CString	m_datenbank_lokal;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CProjekteigenschaften)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CProjekteigenschaften)
	virtual BOOL OnInitDialog();
	afx_msg void OnDsnLoeschen();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	int m_kundenanz;
	int m_auftraganz;
	CString m_impdatenbank;
	afx_msg void OnEnChangeSeiten();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_PROJEKTEIGENSCHAFTEN_H__66DF13C2_DEDD_11D2_BE5F_AEF4D509C741__INCLUDED_
