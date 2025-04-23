#pragma once

#include "modulverwaltung.h"
// CModulinstallation-Dialogfeld
#include "resize.h"
class CModulinstallation : public CResizeDialog
{
	//DECLARE_DYNAMIC(CModulinstallation)

public:
	CModulInfoList m_infoList;
	CModulInfo* m_pselInfo;
	int index;
	CModulinstallation(CIstoolDoc* pdoc, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CModulinstallation();

// Dialogfelddaten
	enum { IDD = IDD_MODULINSTALLATION };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_list;
	virtual BOOL OnInitDialog();
	afx_msg void OnLvnItemchangedListModule(NMHDR *pNMHDR, LRESULT *pResult);
	CRichEditCtrl m_infoBox;
	void PrintModules(void);
	CIstoolDoc* m_pdoc;
	afx_msg void OnClose();
protected:
	virtual void OnOK();
	virtual void OnCancel();
};
