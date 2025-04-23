#if !defined(AFX_FILEPROPSDLG_H__B0C6BECA_A06B_4349_BA4F_FCC4A7197890__INCLUDED_)
#define AFX_FILEPROPSDLG_H__B0C6BECA_A06B_4349_BA4F_FCC4A7197890__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FilePropsDlg.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFilePropsDlg 
class CFileData;
class CFilePropsDlg : public CDialog
{
// Konstruktion
public:
	CString GetDayName(int iDayOfWeek);
	CFilePropsDlg(CFileData* pData, CWnd* pParent = NULL);   // Standardkonstruktor

	CFileData *m_pFileData;
// Dialogfelddaten
	//{{AFX_DATA(CFilePropsDlg)
	enum { IDD = IDD_FILEPROPSDLG };
		// HINWEIS: Der Klassen-Assistent fügt hier Datenelemente ein
	//}}AFX_DATA

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CFilePropsDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CFilePropsDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_FILEPROPSDLG_H__B0C6BECA_A06B_4349_BA4F_FCC4A7197890__INCLUDED_
