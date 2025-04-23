#pragma once
#include "afxwin.h"


// CSubCatSetDlg-Dialogfeld

class CSubCatalog;
class CSubCatalogList;

class CSubCatSetDlg : public CDialog
{
	DECLARE_DYNAMIC(CSubCatSetDlg)

public:
	CSubCatSetDlg(CArray <int,int> *subcatset, CSubCatalogList *subcatlist, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CSubCatSetDlg();
	CArray <int,int> *psubcatset;
	CSubCatalogList *psubcatlist;
	void InsertIntoArray(int val);
	CSubCatalog* Find(int id);
// Dialogfelddaten
	enum { IDD = IDD_SUBCATSET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CCheckListBox m_checklist;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedAuf();
	afx_msg void OnBnClickedAb();
	afx_msg void OnLbnSelchangeList();
};
