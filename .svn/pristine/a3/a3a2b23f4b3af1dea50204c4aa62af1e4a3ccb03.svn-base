#pragma once

// CFileOverwriteBox-Dialogfeld

class CFileOverwriteBox : public CDialog
{
	DECLARE_DYNAMIC(CFileOverwriteBox)

public:
	CFileOverwriteBox(CString strtitle, CString strmsg, CString strfile, int* pmode, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CFileOverwriteBox();

// Dialogfelddaten
	enum { IDD = IDD_FILEOVERWRITE_BOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	virtual INT_PTR DoModal();
	afx_msg void OnBnClickedYes();
	afx_msg void OnBnClickedNo();
	afx_msg void OnBnClickedYesall();
	afx_msg void OnBnClickedNoall();
	CString msg;
	CString file;
	CString title;
	int* mode;
	virtual BOOL OnInitDialog();
};
