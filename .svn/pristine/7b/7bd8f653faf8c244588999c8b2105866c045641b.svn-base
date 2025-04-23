#if !defined(AFX_ITEMVARDLG_H__AFEAB7E6_B6B9_11D3_8CF2_004854639876__INCLUDED_)
#define AFX_ITEMVARDLG_H__AFEAB7E6_B6B9_11D3_8CF2_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ItemVarDlg.h : Header-Datei
//

#include "Vpelistctrl.h"
#include "resize.h"
/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CItemVarDlg 
void AFXAPI DDX_Preisangabe(CDataExchange* pDX, int nIDC, CString &str);

class CSubItem;

class CItemVarDlg : public CResizeDialog
{
// Konstruktion
public:
	CItemVarDlg(CSubItem* si, CWnd* pParent = NULL);   // Standardkonstruktor
	CSubItem* m_si; 
// Dialogfelddaten
	//{{AFX_DATA(CItemVarDlg)
	enum { IDD = IDD_ARTVARNEU };
	CVpeListCtrl	m_subitemattribs;
	//}}AFX_DATA


// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CItemVarDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CItemVarDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_ITEMVARDLG_H__AFEAB7E6_B6B9_11D3_8CF2_004854639876__INCLUDED_
