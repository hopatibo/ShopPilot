#pragma once
#include "catobj.h"
#include "afxcmn.h"

// COrderGewichtsklassen-Dialogfeld

class COrderGewichtsklassen : public CDialog
{
	DECLARE_DYNAMIC(COrderGewichtsklassen)

public:
	COrderGewichtsklassen(CLieferzone* pZone, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~COrderGewichtsklassen();

	//CGewichtsklassen *m_pKlassen;
	CLieferzone* m_pZone;

// Dialogfelddaten
	enum { IDD = IDD_ORDER_GEWICHTSKLASSEN };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	DECLARE_MESSAGE_MAP()
	virtual void OnOK();
private:
	BOOL xshipping_exists;
public:
	int index;
//	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
	virtual BOOL OnInitDialog();
	BOOL CheckKlassen(void);
	afx_msg void OnBnClickedButtonAbbruch();
	CListCtrl m_ctrlList;
	afx_msg void OnBnClickedButtonNeu();
	afx_msg void OnBnClickedButtonBearbeiten();
	afx_msg void OnBnClickedButtonLoeschen();
	afx_msg void OnLvnItemchangedListKlassen(NMHDR *pNMHDR, LRESULT *pResult);
	void UpdateList(void);

};
