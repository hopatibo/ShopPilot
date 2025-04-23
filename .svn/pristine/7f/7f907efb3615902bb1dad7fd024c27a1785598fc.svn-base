#pragma once
#include "afxwin.h"
#include "afxcmn.h"

class CAutoGenImage;
class CAutoGenImageList;
class CIstoolDoc;
class CWebBrowser;
// CAutoScaleImage_EditDlg-Dialogfeld

class CAutoGenImage_EditDlg : public CDialog
{
	DECLARE_DYNAMIC(CAutoGenImage_EditDlg)

public:
	CAutoGenImage_EditDlg(CAutoGenImage* pData, CAutoGenImageList *pAutoGenImagesWork, CIstoolDoc *pDoc, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CAutoGenImage_EditDlg();

	void enableEditFields();

// Dialogfelddaten
	enum { IDD = IDD_DLG_AUTO_SCALE_IMAGES };

protected:
	CIstoolDoc *m_pdoc;
	CAutoGenImage *m_pData;
	CAutoGenImageList *m_pListAutoGenImagesWork;
	//CIstoolDoc *m_pDoc;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_comboSrcs;
	UINT m_nWidth;
	UINT m_nHeight;
	int  m_nBgColor;
	virtual BOOL OnInitDialog();
protected:
	CWebBrowser* wb2;
	void showPreview();
	virtual void OnOK();
	void changeScaleType(int nTo);
public:
	afx_msg void OnCbnSelchangeComboSrc();
	BOOL m_bOverwriteAll;
	afx_msg void OnBnClickedBtnSearchDir();
	CSliderCtrl m_ctrlBrandingTransparency;
	afx_msg void OnBnClickedBtnSearchBrandingFile();
	CString m_strBrandingFile;
	BOOL m_bBrandingEnabled;
	afx_msg void OnBnClickedChkBranding();
	CString m_strFilePrefix;
	CString m_strFilePostfix;
	int m_nBrandingTransparency;
	afx_msg void OnNMReleasedcaptureSliderBrandingTransparency(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnEnChangeEditBrandingTransparency();
	CString m_strImageDir;
	afx_msg void OnBnClickedBtnPreview();
	CComboBox m_ctrlBrandingPosition;
	CString m_strPreviewSrc;
	CString m_strPreviewFile;
	afx_msg void OnBnClickedBtnSearchPreview();
	CComboBox m_ctrlFileTypeOut;
	BOOL m_bAskForMissingFiles;
	afx_msg void OnCbnSelchangeComboScaletype();
	CComboBox m_ctrlScaleType;
	afx_msg void OnBnClickedBtnChooseBgColor();
};
