#pragma once
#include "afxcmn.h"

#include "mylists.h"
class CIstoolDoc;
// COptionPageAutoScaleImages-Dialogfeld

class COptionPageAutoScaleImages : public CDialog
{
	DECLARE_DYNAMIC(COptionPageAutoScaleImages)

public:
	COptionPageAutoScaleImages();   // Standardkonstruktor
	virtual ~COptionPageAutoScaleImages();

	CIstoolDoc* m_pdoc;
	CAutoScaleImageList m_listAutoScaleImagesWork;

// Dialogfelddaten
	enum { IDD = IDD_OPTION_PAGE_AUTOSCALE_IMAGES };

protected:
	int index;
	void rebuildList();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_list;
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnEdit();
	afx_msg void OnLvnItemchangedListSettings(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListSettings(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnExportDimgs();
};
