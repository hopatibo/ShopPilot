#ifndef AFX_od_tabselect_order_H__26154582_1051_11D3_BE5F_CD750B158E51__INCLUDED_
#define AFX_od_tabselect_order_H__26154582_1051_11D3_BE5F_CD750B158E51__INCLUDED_

// od_tabselect_order.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld od_tabselect_order 

class CTables;
class CColumns;
class zuordnung;
class CDynamicBulkset;
class CIstoolDoc;

class od_tabselect_order : public CDialog
{
// Construction
public:
	od_tabselect_order(CIstoolDoc *doc, CWnd* pParent = NULL);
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
	CString out;
	void ReadDatabase(CString file);
	int m_izu;
	
	// Dialog Data
	//{{AFX_DATA(od_tabselect_order)
	enum { IDD = IDD_OD_TABSELECT_ORDER };
	CListBox	m_zuansicht_order;
	CListBox	m_zuansicht_opos;
	CListCtrl	m_list;
	int			m_radio;
	CString	m_order;
	CStringList m_ordercols;
	CString	m_opos;
	CStringList m_oposcols;
	CString	m_db_name;
	BOOL	m_loeschen;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(od_tabselect_order)
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(od_tabselect_order)
	virtual BOOL OnInitDialog();
	afx_msg void OnToOrder();
	afx_msg void OnToOpos();
	afx_msg void OnToOrder2();
	afx_msg void OnToOpos2();
	afx_msg void OnZuoOrder();
	afx_msg void OnZuoOpos();
	afx_msg void OnStart();
	afx_msg void OnOk();
	afx_msg void OnKatneu();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedConvert();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_od_tabselect_order_H__26154582_1051_11D3_BE5F_CD750B158E51__INCLUDED_
