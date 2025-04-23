#pragma once


class CIstoolDoc;
class CItem;


// CESD_Funct_dlg-Dialogfeld
class CESD_Funct_dlg : public CDialog
{
	DECLARE_DYNCREATE(CESD_Funct_dlg)

public:
	CESD_Funct_dlg(CWnd* pParent = NULL);   // Standardkonstruktor
	virtual ~CESD_Funct_dlg();

// Dialogfelddaten
	enum { IDD = IDD_ESDFUNCTIONS};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV-Unterstützung
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
public:
	CItem *pitem;
    CIstoolDoc *pdoc;
	afx_msg void OnBnClickedActivate();
};
