#pragma once
#include "afxwin.h"
#include "afxcmn.h"

class CAutoScaleImage;
class CAutoScaleImageList;
class CIstoolDoc;
class CWebBrowser;
// CAutoScaleImage_EditDlg-Dialogfeld

class CAutoScaleImage_EditDlg : public CDialog
{
	DECLARE_DYNAMIC(CAutoScaleImage_EditDlg)

public:
	CAutoScaleImage_EditDlg(CAutoScaleImage* pData, CAutoScaleImageList *pAutoScaleImagesWork, CIstoolDoc *pDoc, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CAutoScaleImage_EditDlg();

	void enableEditFields();

// Dialogfelddaten
	enum { IDD = IDD_DLG_AUTO_SCALE_IMAGES };

protected:
	CIstoolDoc *m_pdoc;
	CAutoScaleImage *m_pData;
	CAutoScaleImageList *m_pListAutoScaleImagesWork;
	//CIstoolDoc *m_pDoc;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_comboSrcs;
	UINT m_nWidth;
	UINT m_nHeight;
	virtual BOOL OnInitDialog();
protected:
	CWebBrowser* wb2;
	void showPreview();
	virtual void OnOK();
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
};
