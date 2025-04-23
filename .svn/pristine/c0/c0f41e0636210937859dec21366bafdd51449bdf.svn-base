#pragma once

class CIstoolDoc;
class CPage;
// CDlgSubcatTemplatesFromDir-Dialogfeld

class CDlgSubcatTemplatesFromDir : public CDialog
{
	DECLARE_DYNAMIC(CDlgSubcatTemplatesFromDir)

public:
	CDlgSubcatTemplatesFromDir(CIstoolDoc* pDoc, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CDlgSubcatTemplatesFromDir();

protected:
	CIstoolDoc* m_pDoc;

public:
	void setFromDir(CString dir, int &nOk, int &nErrors, CStringList* pErrors);
protected:
	int setTemplate(CPage* pPage, CString dir, int nTemplateID /*1 o. 2*/, CString &errOut);
	bool xdtemplate();

// Dialogfelddaten
	enum { IDD = IDD_SUBCAT_TEMPLATES_FROM_DIR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnSearchDir();
	afx_msg void OnBnClickedBtnSetTemplates();
	afx_msg void OnBnClickedOk();
	BOOL m_detailtempl;
};
