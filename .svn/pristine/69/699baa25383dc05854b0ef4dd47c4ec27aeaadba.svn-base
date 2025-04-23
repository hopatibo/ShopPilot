#if !defined(AFX_OPTIONTREE_H__362FC72E_6998_4CBF_8011_E908A5289F14__INCLUDED_)
#define AFX_OPTIONTREE_H__362FC72E_6998_4CBF_8011_E908A5289F14__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OptionTree.h : Header-Datei
//

#include "OptionPage1.h"
#include "EinstAnwend.h"
#include "FtpOption1.h"
#include "DbOptions.h"


#define OP_PROJEKT 0
#define OP_DATENBANK 1
#define OP_ERSTELLEN 2
#define OP_SONSTIGE 3
#define OP_DARSTELLUNG 4
#define OP_MAX 5

class CIstoolDoc;

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld COptionTree 

class COptionTree : public CDialog
{
// Konstruktion
public:
	COptionTree(CIstoolDoc *p,CWnd* pParent = NULL);   // Standardkonstruktor

// Dialogfelddaten
	//{{AFX_DATA(COptionTree)
	enum { IDD = IDD_OPTIONTREE };
	CTreeCtrl	m_tree;
	//}}AFX_DATA


	CIstoolDoc *m_pdoc;
	HTREEITEM treeitem[OP_MAX];
	int m_actualsheet; 

	CPropertySheet m_sheet;
	//Projekt
	COptionPage2 m_proj_option2;
	COptionPage3 m_proj_option3;
	COptionPage4 m_proj_option4;
	COptionPage5 m_proj_option5;
	COptionPage6 m_proj_option6;
	COptionPageBackups m_proj_optionen_backups;
	
	//Darstellung
	COptionPage1 m_proj_option1;
	COptionPage7 m_proj_option7;
	COptionPage8 m_proj_option8;
	COptionPage9 m_proj_option9;

	// Datenschutz
	COptionPage10 m_proj_option10;


	CEinstAnwend m_PgAnwend;
	CEinstSonst m_PgSonst;
	CEinstAliases m_PgAliases;
	CEinstGutschein m_PgGutschein;

	CDbOptions  m_dboptions;
	CDbOptions2  m_dboptions2;
	CDbOptions3  m_dboptions3;

	CFtpOption1 m_ftpoption1;
	CFtpOption2 m_ftpoption2;

// Überschreibungen
	// Vom Klassen-Assistenten generierte virtuelle Funktionsüberschreibungen
	//{{AFX_VIRTUAL(COptionTree)
	public:
	virtual int DoModal(int pg=0);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	//}}AFX_VIRTUAL


	void ProjektPages();
	void InitPages();
	void ShowSheet(int sheet,BOOL initial = FALSE);
	void RemoveAll();

	BOOL disable_selectchange;

// Implementierung
protected:

	// Generierte Nachrichtenzuordnungsfunktionen
	//{{AFX_MSG(COptionTree)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangedTree(NMHDR* pNMHDR, LRESULT* pResult);
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ fügt unmittelbar vor der vorhergehenden Zeile zusätzliche Deklarationen ein.

#endif // AFX_OPTIONTREE_H__362FC72E_6998_4CBF_8011_E908A5289F14__INCLUDED_
