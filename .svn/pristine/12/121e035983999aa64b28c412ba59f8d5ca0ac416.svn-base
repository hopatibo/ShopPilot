#if !defined(AFX_FLATHEADERFILEDSDLG_H__57437790_AB26_4944_A9B0_0FBC3DFE9A14__INCLUDED_)
#define AFX_FLATHEADERFILEDSDLG_H__57437790_AB26_4944_A9B0_0FBC3DFE9A14__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FlatHeaderFiledsDlg.h : Header-Datei
//


/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFlatHeaderFiledsDlg 

#include "FlatHeaderCtrl.h"

class CFlatHeaderFiledsDlg : public CDialog
{
// Konstruktion
public:
	CFlatHeaderFiledsDlg(CCatAttribNameList *c, CWnd* pParent = NULL);   // Standardkonstruktor
	~CFlatHeaderFiledsDlg();
// Dialogfelddaten
	//{{AFX_DATA(CFlatHeaderFiledsDlg)
	enum { IDD = IDD_FLATHEADERFIELDS };
	CCheckListBox	m_checklist;
	//}}AFX_DATA

   CArray<HDITEMEX, HDITEMEX>* mp_arrayHdrItemEx;

   CCatAttribNameList *cols;
   CFlatHeaderCtrl* hdr;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CFlatHeaderFiledsDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CFlatHeaderFiledsDlg)
	virtual BOOL OnInitDialog();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_FLATHEADERFILEDSDLG_H__57437790_AB26_4944_A9B0_0FBC3DFE9A14__INCLUDED_
