#pragma once
#include "catobj.h"

// COrderGewichtsklassenInput-Dialogfeld

class COrderGewichtsklassenInput : public CDialog
{
	DECLARE_DYNAMIC(COrderGewichtsklassenInput)

public:
	COrderGewichtsklassenInput(CLieferzone* pZone, int iKlasse = -1, CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~COrderGewichtsklassenInput();

// Dialogfelddaten
	enum { IDD = IDD_ORDER_GEWICHTSKLASSEN_INPUT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung

	DECLARE_MESSAGE_MAP()

private:
	CLieferzone* m_pZone;
public:
	int m_iEditKlasse;
	BOOL CheckKlasse(int klasse);
	afx_msg void OnBnClickedOk();
	CString m_strKlasse;
	virtual BOOL OnInitDialog();
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
	int m_iZuschlag;
	int m_iKlasse;
};
