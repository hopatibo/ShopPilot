#pragma once
#include "afxcmn.h"

#include "filesflatlistctrl.h"

// CFilesMissingDlg-Dialogfeld

class CFilesMissingDlg : public CDialog
{
	DECLARE_DYNAMIC(CFilesMissingDlg)

public:
	CFilesMissingDlg(CStringList* missingfiles, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CFilesMissingDlg();

// Dialogfelddaten
	enum { IDD = IDD_MISSINGFILES };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()

private:
	CStringList* m_missingfiles;
	CImageList m_ImgList, m_ImgListEx;

public:
	CFilesFlatListCtrl m_list;
	virtual BOOL OnInitDialog();
};
