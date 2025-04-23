#pragma once
#include "afxcmn.h"

#include "mylists.h"
class CIstoolDoc;
// COptionPageAutoScaleImages-Dialogfeld

class CAutoGenImage_ManageDlg : public CDialog
{
	DECLARE_DYNAMIC(CAutoGenImage_ManageDlg)

public:
	CAutoGenImage_ManageDlg();   // Standardkonstruktor
	virtual ~CAutoGenImage_ManageDlg();

	CIstoolDoc* m_pdoc;
	CAutoGenImageList m_listAutoGenImagesWork;

// Dialogfelddaten
	enum { IDD = IDD_OPTION_PAGE_AUTOSCALE_IMAGES };

protected:
	int index;
	void rebuildList();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_list;
	BOOL m_bForceOverwriteAllOnClose;
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	static  void Setup(CIstoolDoc* pdoc);
	afx_msg void OnBnClickedBtnEdit();
	afx_msg void OnLvnItemchangedListSettings(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListSettings(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnExportDimgs();
	BOOL m_bSyncOnReplication;
	afx_msg void OnBnClickedBtnScaleExternalImages();
	afx_msg void OnBnClickedBtnForceAutoscale();
};
