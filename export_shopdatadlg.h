#ifndef AFX_EXPORT_SHOPDATADLG_H__E59F89C2_19FB_11D3_BE5F_81E55BF5E571__INCLUDED_
#define AFX_EXPORT_SHOPDATADLG_H__E59F89C2_19FB_11D3_BE5F_81E55BF5E571__INCLUDED_

// export_shopdatadlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld export_shopdatadlg 

class export_shopdatadlg : public CDialog
{
// Konstruktion
public:
	export_shopdatadlg(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(export_shopdatadlg)
	enum { IDD = IDD_EXPORT_SHOPDATA };
	COleDateTime	m_anfang;
	int		m_ccc;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(export_shopdatadlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(export_shopdatadlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_EXPORT_SHOPDATADLG_H__E59F89C2_19FB_11D3_BE5F_81E55BF5E571__INCLUDED_
