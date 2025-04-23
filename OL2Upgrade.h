#pragma once
#include "afxwin.h"


// COL2Upgrade-Dialogfeld

class COL2Upgrade : public CDialog
{
	DECLARE_DYNAMIC(COL2Upgrade)

public:
	COL2Upgrade(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~COL2Upgrade();

// Dialogfelddaten
	enum { IDD = IDD_OL2UPGRADE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();

	CListBox m_collist;
	CListBox m_collist_missing;

#define MAXCOLNAMES 20
	static CString orders_colnames[MAXCOLNAMES];
	static BOOL orders_colfound[MAXCOLNAMES];
	static CString oitems_colnames[MAXCOLNAMES];
	static BOOL oitems_colfound[MAXCOLNAMES];
	static CString usr_colnames[MAXCOLNAMES];
	static BOOL usr_colfound[MAXCOLNAMES];

	void UpdateLists();

	afx_msg void OnBnClickedAnlegen();
};
