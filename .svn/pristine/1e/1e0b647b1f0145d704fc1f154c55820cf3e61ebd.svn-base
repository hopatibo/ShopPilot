#if !defined(AFX_BDDEXDLG_H__220CBC73_A820_11D4_8DC1_004854639876__INCLUDED_)
#define AFX_BDDEXDLG_H__220CBC73_A820_11D4_8DC1_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// BddExDlg.h : Header-Datei
//

#include "vpelistctrl.h"
#include "afxwin.h"
class CIstoolDoc;
class CDBDefines;



/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CBddExDlg 

class CBddExDlg : public CDialog
{
// Konstruktion
public:
	CBddExDlg(CIstoolDoc* pd, CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(CBddExDlg)
	enum { IDD = IDD_BDD_DLGEX };
	CComboBox	m_datatype;
	CListBox	m_namenliste;
	CString	m_name;

		// HINWEIS: Der Klassen-Assistent fügt hier Datenelemente ein
	//}}AFX_DATA

	CString Value;
	CIstoolDoc *pdoc;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(CBddExDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(CBddExDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnNamenhinzu();
	afx_msg void OnNamenhinzu2();
	afx_msg void OnNamenLoeschen();
	virtual void OnOK();
		// HINWEIS: Der Klassen-Assistent fügt hier Member-Funktionen ein
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_ersetzung;
	CArray <int,int> ers_index;
	CArray <CString,CString> ers_displaynames;
	CArray <CString,CString> ers_realnames;
	CArray <CCatAttribName::BDD_DTYPE,CCatAttribName::BDD_DTYPE> ers_datatype;
	void InsertNewName(CCatAttribName *an, CString dt);

	afx_msg void OnBnClickedBtnselect();
	void extra_attrib_change_typ (CCatAttribName *a_change, POSITION p_change);
	void extra_attrib_new(CCatAttribName *an);
	CDBDefines* m_pDBDefines; 

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_BDDEXDLG_H__220CBC73_A820_11D4_8DC1_004854639876__INCLUDED_
