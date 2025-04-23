#if !defined(AFX_ZEITBEREICHDLG_H__306C35E7_7E5E_11D3_BE60_F4FC7FDA0146__INCLUDED_)
#define AFX_ZEITBEREICHDLG_H__306C35E7_7E5E_11D3_BE60_F4FC7FDA0146__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ZeitBereichDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CZeitBereichDlg 

class CZeitBereichDlg : public CDialog
{
// Konstruktion
public:
	CZeitBereichDlg(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CZeitBereichDlg)
	enum { IDD = IDD_ZEITBEREICH };
	CTime	m_von;
	CTime	m_bis;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CZeitBereichDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CZeitBereichDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ZEITBEREICHDLG_H__306C35E7_7E5E_11D3_BE60_F4FC7FDA0146__INCLUDED_
