#if !defined(AFX_BddAdrDlg_H__A97E4681_A4F9_11D4_8DC1_004854639876__INCLUDED_)
#define AFX_BddAdrDlg_H__A97E4681_A4F9_11D4_8DC1_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BddAdrDlg.h : Header-Datei
//


#include "vpelistctrl.h"
#include "CatAttrib.h"

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CBddAdrDlg 

class CIstoolDoc;
class CDBDefines;

class CBddAdrDlg : public CDialog
{
// Konstruktion
public:
	CBddAdrDlg(CIstoolDoc* pd, CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CBddAdrDlg)
	enum { IDD = IDD_BDD_DLG };
	CComboBox	m_datatype;
	CListBox	m_namenliste;
	CString	m_name;
	//}}AFX_DATA

	CString Value;
	CIstoolDoc *pdoc;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CBddAdrDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CBddAdrDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnNamenhinzu();
	afx_msg void OnNamenLoeschen();
	virtual void OnOK();
	afx_msg void OnBnClickedBtnselect();

	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	void extra_attrib_change_typ (CCatAttribName *a_change, POSITION p_change);
	CDBDefines* m_pDBDefines; 
public:
	void extra_attrib_new(CCatAttribName *an, BOOLEAN silent);

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_BddAdrDlg_H__A97E4681_A4F9_11D4_8DC1_004854639876__INCLUDED_
