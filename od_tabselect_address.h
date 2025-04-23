#ifndef AFX_OD_tabselect_address_H__26154582_1051_11D3_BE5F_CD750B158E51__INCLUDED_
#define AFX_OD_tabselect_address_H__26154582_1051_11D3_BE5F_CD750B158E51__INCLUDED_

// od_tabselect_address.h : Header-Datei
//

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld od_tabselect_address 

class CTables;
class CColumns;
class zuordnung;
class CDynamicBulkset;
class CIstoolDoc;

class od_tabselect_address : public CDialog
{
// Construction
public:
	od_tabselect_address(CIstoolDoc *doc, CWnd* pParent = NULL);
	CDBDef m_Database;
	CTables*  m_pTableset;
	CColumns* m_pColumnset;	
	int m_izu;
	CIstoolDoc* mydoc;
	CBitmap  zuord,loesch;

	BOOL FetchTableInfo();
	CStringList* FetchColumnInfo(LPCSTR lpszName, BOOLEAN refresh);

	BOOL IsColumnName(CString Name, CString Table);


	void AddColumns(CDynamicBulkset* rs);
	CString FillData(CDynamicBulkset* rs, int nFields);
	CString out;
	void ReadDatabase(CString file);
	
	// Dialog Data
	//{{AFX_DATA(od_tabselect_address)
	enum { IDD = IDD_OD_TABSELECT_ADDRESS };
	CListBox	m_zuansicht1;
	CListCtrl	m_list;
	int			m_radio;
	CString	m_db_name;
	CString	m_addressrec;
	CStringList m_addressreccols;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(od_tabselect_address)
	public:
	virtual int DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(od_tabselect_address)
	virtual BOOL OnInitDialog();
	afx_msg void OnToaddressRec();
	afx_msg void OnToaddressRec2();
	afx_msg void OnZuoaddressRec();
	afx_msg void OnStart();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedConvert();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio fügt zusätzliche Deklarationen unmittelbar vor der vorhergehenden Zeile ein.

#endif // AFX_OD_tabselect_address_H__26154582_1051_11D3_BE5F_CD750B158E51__INCLUDED_
