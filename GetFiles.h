#ifndef AFX_GETFILES_H__F4088703_44B3_11D2_AF41_444553540000__INCLUDED_
#define AFX_GETFILES_H__F4088703_44B3_11D2_AF41_444553540000__INCLUDED_

// GetFiles.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CGetFiles 

class CGetFiles : public CDialog
{
// Konstruktion
public:
	CGetFiles(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CGetFiles)
	enum { IDD = IDD_COPYFILES1 };
		// HINWEIS: Der Klassen-Assistent fügt hier Datenelemente ein
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CGetFiles)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CGetFiles)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_GETFILES_H__F4088703_44B3_11D2_AF41_444553540000__INCLUDED_
