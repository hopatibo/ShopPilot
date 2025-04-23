#pragma once
#include "afxcmn.h"

#include "modulutil.h"
#include "resize.h"
// CModulverwaltung-Dialogfeld
class CIstoolDoc;
class CModulverwaltung : public CResizeDialog
{
	//DECLARE_DYNAMIC(CModulverwaltung)

public:
	int index;
	CModulInfoList m_infoList;
	BOOL ModuleInstall(CString filename, BOOL bInstall = TRUE);
	

	CModulverwaltung(CIstoolDoc* pdoc, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CModulverwaltung();

// Dialogfelddaten
	enum { IDD = IDD_MODULVERWALTUNG };

private:
	CIstoolDoc* m_pdoc;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	int CopyDirRecursive(CString source, CString dest, CString root, BOOL bCopyAll, BOOL* bAskOverwrite, int* overwritemode, CMapStringToString* mapping);
	CListCtrl m_list;
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedModuleAdd();
	afx_msg void OnBnClickedModuleDel();
	afx_msg void OnLvnItemchangedListModule(NMHDR *pNMHDR, LRESULT *pResult);
	CRichEditCtrl m_infoBox;
	void PrintModules(void);
	BOOL IsInstallationAllowed(CModulInfo* pInfo);
protected:
	virtual void OnCancel();
	virtual void OnOK();
public:
	afx_msg void OnClose();
};
