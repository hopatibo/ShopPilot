#pragma once
#include "afxcmn.h"

#include "multieditlistctrl.h"
class CIstoolDoc;

class CAListEditSheet;

// CAListEditPage_simple-Dialogfeld
class CAListEditPage_simple : public CPropertyPage
{
	DECLARE_DYNAMIC(CAListEditPage_simple)

public:
	CAListEditPage_simple(CAListEditSheet *pSheet);
	virtual ~CAListEditPage_simple();

// Dialogfelddaten
	enum { IDD = IDD_ALISTPG_SIMPLE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
	CMultiEditListCtrl m_ctrlListData;
	CListCtrl m_ctrlListItems;
	CAListEditSheet *m_pSheet;
public:
	afx_msg void OnBnClickedBtnAddList();
	afx_msg void OnBnClickedBtnDelList();
	afx_msg void OnBnClickedBtnAddData();
	afx_msg void OnBnClickedBtnDelData();
	virtual BOOL OnInitDialog();
	afx_msg void OnLvnItemchangedAlists(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnItemchangingAlists(NMHDR *pNMHDR, LRESULT *pResult);
	BOOL SaveCurrentList();
	virtual BOOL OnKillActive();
	virtual BOOL OnSetActive();
	BOOL EnableDataBtns(void);
	afx_msg void OnLvnItemchangedAlistdata(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownAlists(NMHDR *pNMHDR, LRESULT *pResult);
};
