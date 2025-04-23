#ifndef AFX_OD_TABSELECT_H__26154582_1051_11D3_BE5F_CD750B158E51__INCLUDED_
#define AFX_OD_TABSELECT_H__26154582_1051_11D3_BE5F_CD750B158E51__INCLUDED_

// od_tabselect.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld od_tabselect 

#include "DBDef.h"

class CTables;
class CColumns;
class zuordnung;
class CDynamicBulkset;
class CIstoolDoc;


class od_tabselect : public CDialog
{
// Construction
public:
	od_tabselect(CIstoolDoc *doc, CWnd* pParent = NULL);
	CDBDef m_Database;
	CTables*  m_pTableset;
	CColumns* m_pColumnset;	

	CIstoolDoc* mydoc;
	
	CBitmap loesch;
	CBitmap zuord;

	BOOL FetchTableInfo();
	CStringList* FetchColumnInfo(LPCSTR lpszName, BOOLEAN refresh);

	BOOL IsColumnName(CString Name, CString Table);

	void AddColumns(CDynamicBulkset* rs);
	CString FillData(CDynamicBulkset* rs, int nFields);
	CString ItemFillData(CDynamicBulkset* rs, int nFields);
	CString out;
	void ReadDatabase(CString file);
	int m_izu;
	
	// Dialog Data
	//{{AFX_DATA(od_tabselect)
	enum { IDD = IDD_OD_TABSELECT };
	CListBox	m_zuansicht3;
	CListBox	m_zuansicht2;
	CListBox	m_zuansicht1;
	CListCtrl	m_list;
	int			m_radio;
	CString	m_art;
	CStringList	m_artcols;
	CString	m_kat;
	CStringList	m_katcols;
	CString	m_lis;
	CStringList	m_liscols;

	CString	m_db_name;
	BOOL	m_loeschen;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(od_tabselect)
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(od_tabselect)
	virtual BOOL OnInitDialog();
	afx_msg void OnToart();
	afx_msg void OnTokat();
	afx_msg void OnTolist();
	afx_msg void OnToart2();
	afx_msg void OnTokat2();
	afx_msg void OnTolist2();
	afx_msg void OnZuoArt();
	afx_msg void OnZuoKat();
	afx_msg void OnZuoLis();
	afx_msg void OnStart();
	afx_msg void OnOk();
	afx_msg void OnKatneu();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	BOOL m_variantenimport;
	afx_msg void OnBnClickedRadio();
	BOOL m_nverknpfloeschen;
	BOOL m_verknpfauto;
	afx_msg void OnBnClickedConvert();
	BOOL m_orderbyimport;
	BOOL m_addroot;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_OD_TABSELECT_H__26154582_1051_11D3_BE5F_CD750B158E51__INCLUDED_
