#ifndef AFX_FILEIMPORT_H__5ABF2581_C9AC_11D2_BE5F_A165F14F706E__INCLUDED_
#define AFX_FILEIMPORT_H__5ABF2581_C9AC_11D2_BE5F_A165F14F706E__INCLUDED_

// FileImport.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld FileImport 
class CIstoolDoc;

class FileImport : public CDialog
{
// Konstruktion
public:
	FileImport(CIstoolDoc *doc, CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(FileImport)
	enum { IDD = IDD_FILE_IMPORT };
	CString	m_impfile;
	CString	m_trenner;
	//}}AFX_DATA

	CIstoolDoc *mydoc;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(FileImport)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(FileImport)
	afx_msg void OnVorlAusw();
	afx_msg void OnKatneu();
	afx_msg void OnKatakt();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_FILEIMPORT_H__5ABF2581_C9AC_11D2_BE5F_A165F14F706E__INCLUDED_
