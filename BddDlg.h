#if !defined(AFX_BDDDLG_H__A97E4681_A4F9_11D4_8DC1_004854639876__INCLUDED_)
#define AFX_BDDDLG_H__A97E4681_A4F9_11D4_8DC1_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BddDlg.h : Header-Datei
//


#include "vpelistctrl.h"
#include "CatAttrib.h"

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CBddDlg 

class CIstoolDoc;
class CDBDefines;

class CBddDlg : public CDialog
{
// Konstruktion
public:
	CBddDlg(CIstoolDoc* pd, CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CBddDlg)
	enum { IDD = IDD_BDD_DLG };
	CComboBox	m_datatype;
	CListBox	m_namenliste;
	CString	m_name;
	BOOL	m_use_in_subitem;
	//}}AFX_DATA

	CString Value;
	CIstoolDoc *pdoc;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CBddDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CBddDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnNamenhinzu();
	afx_msg void OnNamenLoeschen();
	virtual void OnOK();
	afx_msg void OnAlleloeschen();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnselect();
	void extra_attrib_change_typ (CCatAttribName *a_change, POSITION p_change);
	void extra_attrib_new(CCatAttribName *an, bool silent=false);
	CDBDefines* m_pDBDefines; 
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_BDDDLG_H__A97E4681_A4F9_11D4_8DC1_004854639876__INCLUDED_
