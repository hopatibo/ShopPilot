#if !defined(AFX_LIZENZINFODLG2_H__C9C8AFA3_6902_11D3_BE60_CCE68314E547__INCLUDED_)
#define AFX_LIZENZINFODLG2_H__C9C8AFA3_6902_11D3_BE60_CCE68314E547__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LizenzInfoDlg2.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CLizenzInfoDlg2 

class CLizenzInfoDlg2 : public CDialog
{
// Konstruktion
public:
	CLizenzInfoDlg2(CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CLizenzInfoDlg2)
	enum { IDD = IDD_NOLICENS2 };
		// HINWEIS: Der Klassen-Assistent fügt hier Datenelemente ein
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CLizenzInfoDlg2)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CLizenzInfoDlg2)
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_LIZENZINFODLG2_H__C9C8AFA3_6902_11D3_BE60_CCE68314E547__INCLUDED_
