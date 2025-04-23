#pragma once
#include "afxcmn.h"
#include "afxwin.h"

class CAutoGenImages_ExternalImages_Sheet;
class CWebBrowser;
// CAutoGenImages_ExternalImages_Page2-Dialogfeld

class CAutoGenImages_ExternalImages_Page2 : public CPropertyPage
{
	DECLARE_DYNAMIC(CAutoGenImages_ExternalImages_Page2)

public:
	CAutoGenImages_ExternalImages_Page2();
	virtual ~CAutoGenImages_ExternalImages_Page2();

// Dialogfelddaten
	enum { IDD = IDD_AUTOGENIMAGES_EXTERNALIMAGES_PAGE2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	
	DECLARE_MESSAGE_MAP()

	void showPreview();
	void changeScaleType(int nTo);
public:
	CAutoGenImages_ExternalImages_Sheet* m_pSheet;
	CWebBrowser* wb2;

	UINT m_nWidth;
	UINT m_nHeight;
	BOOL m_bBranding;
	int  m_nBgColor;
	CString m_strBrandingFile;
	int m_nBrandingTransparency;
	CString m_strBrandingPosition;
	CString m_strOutputFormat;
	CString m_strPreviewImageSrc;
	CString m_strPreviewImage;
	afx_msg void OnBnClickedBtnSearchBrandingFile();
	afx_msg void OnBnClickedBtnSearchPreview();
	afx_msg void OnBnClickedBtnPreview();
	afx_msg void OnBnClickedChkBranding();
	virtual BOOL OnInitDialog();
	CSliderCtrl m_ctrlBrandingTransparency;
	CComboBox m_ctrlBrandingPosition;
	CComboBox m_ctrlFileTypeOut;
	afx_msg void OnNMReleasedcaptureSliderBrandingTransparency(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL OnSetActive();
	virtual LRESULT OnWizardNext();
	afx_msg void OnCbnSelchangeComboScaletype();
	CComboBox m_ctrlScaleType;
	afx_msg void OnBnClickedBtnChooseBgColor();

	BOOL CheckUserInput();
};
