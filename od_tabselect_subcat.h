#if !defined(AFX_OD_TABSELECT_SUBCAT_H__51204F03_6019_11D4_8D98_004854639876__INCLUDED_)
#define AFX_OD_TABSELECT_SUBCAT_H__51204F03_6019_11D4_8D98_004854639876__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// od_tabselect_subcat.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld od_tabselect_subcat 


class CTables;
class CColumns;
class zuordnung;
class CDynamicBulkset;
class CIstoolDoc;
class CSubCatalog;

class od_tabselect_subcat : public CDialog
{
// Konstruktion
public:
	od_tabselect_subcat(CWnd* pParent = NULL);   // Standardkonstruktor

	od_tabselect_subcat(CIstoolDoc *doc, CSubCatalog *subcat, CWnd* pParent = NULL);
	CDBDef m_Database;
	CTables*  m_pTableset;
	CColumns* m_pColumnset;	

	CIstoolDoc* mydoc;
	CSubCatalog* mysubcat;
	CBitmap  zuord,loesch;

	BOOL FetchTableInfo();
	CStringList* FetchColumnInfo(LPCSTR lpszName, BOOLEAN refresh);

	BOOL IsColumnName(CString Name, CString Table);

	void AddColumns(CDynamicBulkset* rs);
	CString FillData(CDynamicBulkset* rs, int nFields);
	CString out;
	void ReadDatabase(CString file);

	int m_izu;

	// Dialog Data
	//{{AFX_DATA(od_tabselect_user)
	enum { IDD = IDD_OD_TABSELECT_SUBCAT };
	int			m_radio;
	int			m_radio_pages;
	CListCtrl	m_list;
	CString		m_db_name;
	CString		m_subcattab;
	CStringList m_subcattabcols;
	CListBox	m_zuansicht1;
	CString		m_subcattab_pages;
	CStringList	m_subcattab_pagescols;
	CListBox	m_zuansicht_pages;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(od_tabselect_user)
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(od_tabselect_user)
	virtual BOOL OnInitDialog();
	afx_msg void OnOk(); 
	afx_msg void OnToUserRec();
	afx_msg void OnToUserRec2();
	afx_msg void OnZuoUserRec();
public:
	afx_msg void OnStart();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	afx_msg void OnBnClickedConvert();
	afx_msg void OnBnClickedTouserrec3();
	afx_msg void OnBnClickedTouserrec4();
	afx_msg void OnBnClickedZuoUserrec2();
};

#endif
